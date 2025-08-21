/**
 Copyright (c) 2015-present, Facebook, Inc.
 All rights reserved.

 This source code is licensed under the BSD-style license found in the
 LICENSE file in the root directory of this source tree.
 */

#include <dcbuild/Action.h>
#include <dcbuild/Actions/GroupAction.h>
#include <dcbuild/Options.h>
#include <dcbuild/Usage.h>

#include <libutil/Base.h>
#include <libutil/FSUtil.h>
#include <libutil/Filesystem.h>
#include <process/DCContext.h>
//#include <xcexecution/Context.h>

#include <unistd.h>
#include <vector>
#include <cerrno>
#include <iostream>
#include <regex>
#include <sys/stat.h>

using dcbuild::GroupAction;
using dcbuild::Options;
using libutil::Filesystem;
using libutil::FSUtil;

// Get every project in the database and invoke BuildAction for it
int
GroupAction::Run(process::User const *user,
                 process::DCContext const *processContext,
                 process::Launcher *processLauncher,
                 libutil::Filesystem *filesystem, Options const &options)
{
  return 0;
}
