//
//  Driver.cpp
//  xcdarwinbuild
//
//  Created by John Othwolo on 10/20/21.
//  Copyright © 2021 Pure Darwin. All rights reserved.
//

#include <dcbuild/Action.h>
#include <dcbuild/Actions/BuildAction.h>
#include <dcbuild/Actions/CodesignAction.h>
#include <dcbuild/Actions/FetchAction.h>
#include <dcbuild/Actions/GroupAction.h>
#include <dcbuild/Actions/HelpAction.h>
#include <dcbuild/Actions/InitAction.h>
#include <dcbuild/Actions/InstallAction.h>
#include <dcbuild/Actions/LicenseAction.h>
#include <dcbuild/Actions/ListAction.h>
#include <dcbuild/Actions/UsageAction.h>
#include <dcbuild/Actions/VersionAction.h>
#include <dcbuild/Driver.h>
#include <dcbuild/Options.h>

#include <libutil/Filesystem.h>
#include <process/DCContext.h>

#include <string>

using dcbuild::Driver;
using dcbuild::Action;
using dcbuild::Options;
using libutil::Filesystem;

Driver::Driver() = default;
Driver::~Driver() = default;

int Driver::
Run(process::User const *user, process::DCContext const *processContext, process::Launcher *processLauncher, Filesystem *filesystem)
{
    Options options;
    auto &args = processContext->commandLineArguments();
    std::pair<bool, std::string> result = libutil::Options::Parse<Options>(&options, args);
    if (!result.first) {
        fprintf(stderr, "error: %s\n\n", result.second.c_str());
        UsageAction::Run(processContext);
        return 1;
    }

    Action::Type action = Action::Determine(options);
    
    switch (action) {
        case Action::Init:
            return InitAction::Run(user, processContext, processLauncher, filesystem, options);
        case Action::Version:
            return VersionAction::Run(user, processContext, filesystem, options);
        case Action::Usage:
            return UsageAction::Run(processContext);
        case Action::Help:
            return HelpAction::Run(processContext);
        case Action::License:
            return LicenseAction::Run();
        case Action::Fetch:
            return FetchAction::Run(user, processContext, processLauncher, filesystem, options);
        case Action::Install:
            return InstallAction::Run(user, processContext, processLauncher, filesystem, options);
        case Action::Group:
            return GroupAction::Run(user, processContext, processLauncher, filesystem, options);
        case Action::List:
            return ListAction::Run(user, processContext, processLauncher, filesystem, options);
        case Action::SetGlobalCodeSignIdentity:
            return CodesignAction::Run(user, processContext, processLauncher, filesystem, options);
        case Action::Build: /* FALLTHROUGH */
        default: // Build is the default action
            return BuildAction::Run(user, processContext, processLauncher, filesystem, options);
    }
}
