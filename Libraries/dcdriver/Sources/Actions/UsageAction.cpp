/**
 Copyright (c) 2016-present, Facebook, Inc.
 All rights reserved.

 This source code is licensed under the BSD-style license found in the
 LICENSE file in the root directory of this source tree.
 */

#include <libutil/FSUtil.h>
#include <dcbuild/Actions/UsageAction.h>
#include <dcbuild/Usage.h>
#include <process/DCContext.h>

#include <cstdio>

using dcbuild::UsageAction;
using dcbuild::Usage;
using libutil::FSUtil;

UsageAction::
UsageAction(){}

UsageAction::
~UsageAction(){}

int UsageAction::
Run(process::DCContext const *processContext)
{
    std::string path = processContext->executablePath();
    std::string text = Usage::Text(FSUtil::GetBaseName(path), Usage::Option::Usage);
    fprintf(stdout, "%s", text.c_str());

    return 0;
}
