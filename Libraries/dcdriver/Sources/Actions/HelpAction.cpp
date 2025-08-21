/**
 Copyright (c) 2016-present, Facebook, Inc.
 All rights reserved.

 This source code is licensed under the BSD-style license found in the
 LICENSE file in the root directory of this source tree.
 */

#include <libutil/FSUtil.h>
#include <dcbuild/Actions/HelpAction.h>
#include <dcbuild/Usage.h>
#include <process/DCContext.h>

#include <cstdio>

using dcbuild::HelpAction;
using dcbuild::Usage;
using libutil::FSUtil;

HelpAction::
HelpAction(){}

HelpAction::
~HelpAction(){}

int HelpAction::
Run(process::DCContext const *processContext)
{
    std::string path = processContext->executablePath();
    std::string text = Usage::Text(FSUtil::GetBaseName(path), Usage::Option::Help);
    fprintf(stdout, "%s", text.c_str());

    return 0;
}
