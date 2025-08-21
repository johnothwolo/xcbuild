/**
 Copyright (c) 2015-present, Facebook, Inc.
 All rights reserved.

 This source code is licensed under the BSD-style license found in the
 LICENSE file in the root directory of this source tree.
 */

#ifndef dcbuild_UsageAction_h
#define dcbuild_UsageAction_h

namespace libutil { class Filesystem; }
namespace process { class DCContext; }
namespace process { class Launcher; }
namespace process { class User; }

namespace dcbuild {

class Options;

class UsageAction {
private:
    UsageAction();
    ~UsageAction();

public:
    static int
    Run(process::DCContext const *processContext);
};

}

#endif // !dcbuild_UsageAction_h
