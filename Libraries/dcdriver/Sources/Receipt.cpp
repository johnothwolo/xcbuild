//
//  Receipt.cpp
//  darwibuild
//
//  Created by John Othwolo on 12/8/21.
//  Copyright © 2021 Pure Darwin. All rights reserved.
//

#include <dcbuild/Receipt.h>
#include <dcbuild/Options.h>

#include <dcbuild/Usage.h>
#include <libutil/FSUtil.h>
#include <process/DCContext.h>
#include <libutil/Filesystem.h>
#include <Xref/DBDatabase.h>
// #include <Xref/Plugin.h>
#include <fstream>
#include <sstream>

#include <any>
#include <cstdio>
#include <dirent.h>
#include <iostream>
#include <libutil/DefaultFilesystem.h>
#include <dcbuild/Project.h>
#include <unistd.h>

// using namespace plugin;
using dcbuild::Receipt;
using dcbuild::Usage;
using libutil::FSUtil;
using std::endl;

/* Create new receipt, or retrieve existing receipt */
Receipt
Receipt::GetReceipt(const process::DCContext *context,
                    libutil::Filesystem *filesystem,
                    dcbuild::Project *project)
{
    return Receipt{context, filesystem, project};
}

// private constructor
Receipt::Receipt(const process::DCContext *context,
                 libutil::Filesystem *filesystem,
                 dcbuild::Project *project)
: m_project(project)
{
  m_context = context;
  m_filesystem = filesystem;
    if (filesystem->exists(context->getDestinationReceiptsPath()+project->getProjectName()))
        m_onDisk = true;
}

bool
Receipt::exists() const
{
    return m_onDisk;
}


// creates receipt on disk
int
Receipt::create(const std::string &dstroot, bool overwrite)
{
//    DIR *rdir = opendir((context->PDBRoot+RECEIPTDIR).c_str());
//    dirent *dp = readdir(rdir);
//    std::unordered_map<std::string, bool> seen;
//
//    if (rdir == nullptr)
//      return errno;
//
////    while ((dp = readdir(rdir)) != nullptr)
////      seen[dp->d_name] = true;
////
////    rewinddir(rdir);
//
//    while ((dp = readdir(rdir)) != nullptr) {
//        std::string str;
//        auto rcpath = RECEIPTDIR+std::string(dp->d_name);
//        if (filesystem->type(rcpath) == libutil::Filesystem::Type::SymbolicLink) {
//            str = "%-20s -> %s", std::string(dp->d_name), filesystem->readSymbolicLink(rcpath);
//        } else if (!filesystem->exists(seen[(dp->d_name)])) {
//            str = "%-24s%s", "", "\$x";
//        }
//        std::cout << str << std::endl;
//    }
//
//    closedir(rdir);
//
  // double check receipts dir
  if(!m_filesystem->exists(m_context->getDestinationReceiptsPath()))
    m_filesystem->createDirectory(m_context->getDestinationReceiptsPath(), true);

  if (m_filesystem->exists(m_context->getDestinationReceiptsPath()+m_project->getProjectName()) && !overwrite){
    m_onDisk = true;
    return EEXIST;
  }
  // auto pdbRoot = m_context->getDcBuildRoot();
  // // get db path
  // auto dbpath = pdbRoot + "/.dcbuild/xref.db";
  // // verify db path
  // if(!m_filesystem->exists(dbpath)) {
  //   std::cerr << "xref.db not found";
  //   return EBADF;
  // }

  // // get build number
  // auto build = m_context->getOsBuild(m_filesystem);
  // // run plugin
  // auto db = xref::DBDatabase(dbpath);
  // auto plugin = (Plugin<std::any> *) plugin::GetPluginWithName("registerFiles");
  // plugin->run(db, build, {m_project->getProjectName(), dstroot});
  // // get plugin data
  // auto pluginData = ((plugin::Plugin<std::vector<std::string>>*)plugin)->getData();
  std::string shaFilename = "pluginData[0]";
  std::ofstream fstream(m_context->getDestinationReceiptsPath()+shaFilename, std::ios::out);

  if(!fstream.is_open())
    return -errno;

  // fstream << pluginData[1]; // write receiptData to file
  fstream << "Done"; // write receiptData to file
  fstream.close();

  return 0;
}

// checks the file checksums in the project receipt
int dcbuild::Receipt::audit() {
  // TODO: check the files in receipt and their checksums
  // you can index each object file in the object-file directory and then
  // compare its build time with the last modification time of its associated source file
  return 0;
}
