/**
 Copyright (c) 2015-present, Facebook, Inc.
 All rights reserved.

 This source code is licensed under the BSD-style license found in the
 LICENSE file in the root directory of this source tree.
 */

#include <dcbuild/Actions/InitAction.h>
#include <dcbuild/Options.h>
#include <dcbuild/Usage.h>
#include <dcbuild/MacOsIcon.h>

#include <libutil/FSUtil.h>
#include <libutil/Filesystem.h>

#include <plist/Array.h>
#include <plist/Boolean.h>
#include <plist/Data.h>
#include <plist/Date.h>
#include <plist/Dictionary.h>
#include <plist/Integer.h>
#include <plist/Real.h>
#include <plist/String.h>
#include <plist/Object.h>
#include <plist/Format/Format.h>
#include <plist/Format/Any.h>
#include <plist/Format/XML.h>

#include <process/DCContext.h>
#include <process/MemoryContext.h>
#include <process/Launcher.h>
#include <process/User.h>

#include <cerrno>
#include <fstream>
#include <iostream>
#include <regex>
#include <sstream>
#include <vector>

using process::MemoryContext;
using dcbuild::InitAction;
using dcbuild::Options;
using libutil::Filesystem;
using libutil::FSUtil;

static const char* rootDirs[] = {
    ".dcbuild",
    "Logs",
    "Headers",
    "Roots",
    "SourceCache",
    "Symbols",
};

[[maybe_unused]] static const char *urlRegex_g =
"https?:\\/\\/(www\\.)?[-a-zA-Z0-9@:%._\\+~#=]{2,256}\\.[a-z]{2,4}\b([-a-zA-Z0-9@:%_\\+.~#?&//=]*)";
[[maybe_unused]] static const char * sshRegex_g =
R"(/^[A-Za-z][A-Za-z0-9_]*\@[A-Za-z][A-Za-z0-9_\.]*\:(\/[A-Za-z][A-Za-z0-9_]*)*$/)";
//"/^[A-Za-z][A-Za-z0-9_]*\\@[A-Za-z][A-Za-z0-9_\\.]*\\:(\\/[A-Za-z][A-Za-z0-9_]*)*$/";

static constexpr char* dmgfile_name_g = (char*)"distribution_systemimage.sparsebundle";


static bool
createBuildRootDirectories(const std::string &buildroot, Filesystem *filesystem)
{
    for (auto &dir : rootDirs) {
        if (!filesystem->createDirectory(buildroot + "/" + dir, false)){
            return false;
        }
    }
    return true;
}

// TODO: replace hdiutil with own implmentation of creating sparse disk.
// pdb_distimage is the target dmg system image in the current PDBRoot.
// DistributionImage is a symlink to the above dmg's mountpoint.
static int createDistImage(process::Launcher *launcher,
                           const process::User *user,
                           const process::DCContext *ctx,
                           Filesystem *filesystem,
                           const std::string &osBuild, bool withDmg) 
{
    
    if (withDmg) { // create DMG
        std::string volname = "DistributionImage_" + osBuild + std::string("-") + std::to_string(time(nullptr)/3600);
//        char temp[PATH_MAX];
        std::string targetSystemImage;
//        std::stringstream argStream;
        
        targetSystemImage = ctx->getDcBuildRootConfigDirPath() + dmgfile_name_g;
        // check if there's an existing image.
        if (filesystem->exists(targetSystemImage)) {
          std::cout << "target image for " << osBuild << " already exists" << std::endl;
          return true;
        }

        // construct args
        std::vector<std::string> arguments = {
            "create",
            "-size", "10GB",
            "-fs", "HFSX",
            "-type", "SPARSEBUNDLE",
            "-quiet",
            "-uid", user->userID(),
            "-gid", user->groupID(),
            "-volname", volname,
            targetSystemImage,
//            "-debug",
        };

        ext::optional<std::string> executable = filesystem->findExecutable("hdiutil", ctx->executableSearchPaths());
        if (!executable) {
          // If hdiutil isn't available, fail.
          if (!executable)
            throw "error: could not find hdiutil in PATH\n";
        }
        // create dmg file
        MemoryContext hdiutil = process::MemoryContext(
            *executable,
            ctx->getDcBuildRootConfigDirPath(),
            arguments,
            ctx->environmentVariables());
        ext::optional<int> exitCode = launcher->launch(filesystem, &hdiutil, std::cout, std::cerr);

        if (!exitCode || *exitCode != 0) {
          throw "hdiutil Error.\n";
        }

        // create symlink
        return filesystem->writeSymbolicLink(
            std::string("/Volumes/").append(volname),
            ctx->getDestinationRootPath(), false);
    } else { // -nodmg
        std::string path = ctx->getDestinationRootPath();
        if (filesystem->exists(path)) {
          std::cout << "[Warning!]: DistributionImage directory already exists";
          return true;
        }
        return filesystem->createDirectory(path, true);
    }
}

plist::Object*
fetchInitPlistFile(const process::DCContext *ctx,
                   const Filesystem *filesystem,
                   const std::string &plistPath)
{
  // if the path is empty return
  if (plistPath.empty()){
    std::cerr << "Bad plist path\n";
    return nullptr;
  }
  // implement remote file support later on.
  if (std::regex_match (plistPath, std::regex(urlRegex_g))) {
    std::cerr << "remote url plists not supported yet\n";
    return nullptr;
  } else if (std::regex_match (plistPath, std::regex(sshRegex_g))) {
    std::cerr << "remote ssh plists not supported yet\n";
    return nullptr;
  }
  // TODO: most likely a local file but we shouldn't assume that.
  else {
    if(!filesystem->exists(plistPath)) {
      std::cerr << "plist doesn't exist at given path\n";
      return nullptr;
    }
    ctx->openPlist(filesystem, plistPath);
    return ctx->getPlistRootObject();
  }
}

static std::unique_ptr<std::vector<uint8_t>>
packPlist(plist::Object *object){
  plist::Format::XML out = plist::Format::XML::Create( plist::Format::Encoding::UTF8);
  auto serialize = plist::Format::XML::Serialize(object, out);
  if (serialize.first == nullptr) {
    fprintf(stderr, "error: %s\n", serialize.second.c_str());
    return nullptr;
  }
  /* Write. */
  return std::move(serialize.first);
}

static bool savePlistFile(
    const process::DCContext *ctx,
    libutil::Filesystem *filesystem,
    const std::string &plistDestPath,
    plist::Object *object){
  if (!ctx->Write(filesystem, *packPlist(object), plistDestPath)) {
    fprintf(stderr, "error: unable to write\n");
    return false;
  }
  return true;
}

static bool SetPlistFilePreference(const std::string &buildroot,
                                   const std::string &plFileName,
                                   const std::string &plChecksum){
  auto path = buildroot+"/.dcbuild/plist";
  std::ofstream file(path);
  file << plFileName;
  file.close();
  return true;
}

static bool SetBuildPreference(const std::string &buildroot,
                         const std::string &osBuild){
  auto path = buildroot+"/.dcbuild/build";
  std::ofstream file(path);
  file << osBuild;
  file.close();
  return true;
}

[[maybe_unused]]
static bool SetPlatformPreference(const std::string &buildroot,
                            const std::string &platform){
  return true;
}

[[maybe_unused]]
int createPDBDatabase(){
  return 0;
}

[[maybe_unused]]
int createPureDarwinSdk(process::User const *user,
                        process::DCContext const *ctx,
                        process::Launcher *launcher,
                        Filesystem *filesystem,
                        Options const &options)
{
  ext::optional<std::string> executable = filesystem->findExecutable("xcode-select", ctx->executableSearchPaths());
  if (!executable) {
    // If xcrun isn't available, fail.
    if (!executable)
      throw "error: could not find hdiutil in PATH\n";
  }

  std::stringstream devdir_stream;
  std::string devdir;
  std::string pd_devdir;
  const std::string macosx_platform = "/Platforms/MacOSX.platform";

  // get sdk path
  MemoryContext xcrun = process::MemoryContext(
      *executable,
      ctx->getDcBuildRootConfigDirPath(),
      {"--print-path"},
      ctx->environmentVariables());

  ext::optional<int> exitCode = launcher->launch(filesystem, &xcrun, devdir_stream);
  if (!exitCode || *exitCode != 0) {
    throw "xcrun Error.\n";
  }

  // get string from launcher stream
  devdir = devdir_stream.str();
  devdir.erase(std::remove(devdir.begin(), devdir.end(), '\n'), devdir.cend());

  // create our developer directory
  pd_devdir = ctx->getDcBuildRoot() + "/PureDarwinSdkTools/Developer";
  filesystem->createDirectory(pd_devdir, true);

  // create platforms directories
  filesystem->createDirectory(pd_devdir + macosx_platform, true);

  if (devdir.find("Xcode.app") != std::string::npos) {
    auto from = libutil::FSUtil::NormalizePath(devdir + macosx_platform);
    auto to = libutil::FSUtil::NormalizePath(pd_devdir + macosx_platform);
    // copy macosx platform
    filesystem->copyDirectory(from, to, true);
  } else if (devdir.find("CommandLineTools") != std::string::npos){
    std::string macosx_platdev = pd_devdir + macosx_platform + "/Developer";
    // create macosx platform directory
    filesystem->createDirectory(macosx_platdev, true);

    // copy sdk files from CommandLineTools
    filesystem->copyDirectory(devdir, macosx_platdev, true);

    // write icon file from base64
    std::ofstream icnsFile = std::ofstream (macosx_platdev + "/macOS.icns");
    icnsFile << MacosIcon::Decode();

    // FIXME: Create following files:
    // Info.plist
    // Entitlements.plist
    // version.plist
  }

  return 0;
}


int
InitAction::Run(process::User const *user,
                process::DCContext const *context,
                process::Launcher *processLauncher,
                Filesystem *filesystem, Options const &options)
{
    const auto& plistArg = options.init();
    const auto& path = context->executablePath();
    std::string osBuild;
    std::string arg;

    // get plist arg.
    arg = plistArg.value_or("help");
    if (arg == "help")
      std::cout << Usage::Text(FSUtil::GetBaseName(path), Usage::Option::InitHelp)
                << std::endl;

    // create directories if not created
    if(!createBuildRootDirectories(context->getDcBuildRoot(), filesystem)){
        if (errno == EEXIST)
            printf("Warning: dcbuild may already be initialized in this directory.\n");
        else {
          perror("Error: ");
          return errno;
        }
    }

    // get plist to extract build number
    auto root = fetchInitPlistFile(context, filesystem, *plistArg);
    if (root == nullptr)
      return 0;

    auto rootDict = plist::CastTo<plist::Dictionary>(root);

    osBuild = rootDict->value<plist::String>("build")->value();
//    std::cout << osBuild << std::endl;

    // create the dmg file or distribution directory
    if (!createDistImage(processLauncher, user, context, filesystem, osBuild, !options.noDmg()))
      return errno;

    // TODO: error checking
    SetBuildPreference(context->getDcBuildRoot(), osBuild);

    if (!savePlistFile(context, filesystem,context->getDcBuildRootConfigDirPath()+FSUtil::GetBaseName(*plistArg), root)){
      std::cerr << "failed to save plist file\n";
      return 0;
    }

    // TODO: error checking
    SetPlistFilePreference(context->getDcBuildRoot(),
                           context->getDcBuildRootConfigDirPath()+FSUtil::GetBaseName(*plistArg),
                           "");

    // TODO: add standalone command arg to setup sdk
    // Setup PureDarwin SDK from Xcode/CommandlineTools sdk
    // TODO: add flag to specify SDK path if user doesn't have xcode

    if (createPureDarwinSdk(user, context, processLauncher, filesystem, options)) {
      std::cerr << "failed to create PureDarwinSdk \n";
      return 0;
    }

    // we're almost done. create xref.db.
    // here are the tables:
    // projectfiles - file content for every project in the plist
    // distributionfiles - compiled executables, libraries, headers or resource files.
    // receipts - list of receipts and their project

    std::cout << "PDBROOT initialized\n";
    return 0;

//fail:
//    std::cout << Usage::Text(FSUtil::GetBaseName(path), Usage::Option::InitHelp)
//              << std::endl;
//out:
//    return 0;
}

InitAction:: InitAction() = default;
InitAction::~InitAction() = default;
