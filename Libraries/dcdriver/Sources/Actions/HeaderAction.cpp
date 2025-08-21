/**
 Copyright (c) 2015-present, Facebook, Inc.
 All rights reserved.

 This source code is licensed under the BSD-style license found in the
 LICENSE file in the root directory of this source tree.
 */

#include <dcbuild/Actions/HeaderAction.h>
#include <dcbuild/Options.h>
#include <dcbuild/Usage.h>

#include <pbxproj/ISA.h>
#include <pbxproj/PBX/Project.h>
#include <pbxproj/PBX/BuildFile.h>
#include <pbxproj/PBX/HeadersBuildPhase.h>

#include <libutil/Base.h>
#include <libutil/FSUtil.h>
#include <libutil/Filesystem.h>
#include <process/DCContext.h>

#include <unistd.h>
#include <vector>
#include <cerrno>
#include <iostream>
#include <regex>
#include <sys/stat.h>

using dcbuild::HeaderAction;
using dcbuild::Options;
using libutil::Filesystem;
using libutil::FSUtil;
using namespace pbxproj;
using pbxproj::PBX::BuildFile;

struct XcodeProject {
    PBX::Project::shared_ptr pbx;
    BuildFile::vector headerFiles;
};

void 
GetPrivateHeaders(PBX::Project::shared_ptr const &project, BuildFile::vector &files)
{
    for (auto const &I : project->targets()) {
        for (auto const &J : I->buildPhases()) {
            switch (J->type()) {
            case PBX::BuildPhase::Type::Headers: {
                auto BP = static_cast<PBX::HeadersBuildPhase *>(J.get());
                if (BP) {
                    for (auto const &K : BP->files()) {
                        for (auto const &attrib : K->attributes()) {
                            if (attrib == "Private") {
                                files.push_back(K);
                            }
                        }
                    }
                }
            }
            break;
            default:
                break;
            }
        }
    }
}

// Get every xcode project in the database and extract private headers
int HeaderAction::Run(
    process::User const *user,
    process::DCContext const *processContext,
    process::Launcher *processLauncher,
    libutil::Filesystem *filesystem,
    Options const &options
) {
    std::vector<XcodeProject> projects;
    auto distDir = processContext->commandLineArguments()[2];

    // Iterate through the directories of each project and gather 
    // private headers from every `xcodeproj` project.
    filesystem->readDirectory(distDir, false, [&projects, filesystem](const std::string &projectDir) { 
        return filesystem->readDirectory(projectDir, false, [&projects, filesystem](const std::string &filename) {
            auto ext = FSUtil::GetFileExtension(filename);
            auto pbxfile = FSUtil::NormalizePath(filename + "/project.pbxproj");
            if (ext == "xcodeproj" && filesystem->exists(pbxfile)) {
                XcodeProject project;
                project.pbx = PBX::Project::Open(filesystem, pbxfile); // open pbx contained in xcodeproj
                if (!project.pbx){
                    fprintf(stderr, "Error opening project: (%s)\n", strerror(errno));
                    return false;
                }
                GetPrivateHeaders(project.pbx, project.headerFiles); // get the private header files
                projects.push_back(std::move(project)); // insert project data into vector
            }
            return true; 
        }); 
    });

    // projects[0].pbx->projectDirPath
}
