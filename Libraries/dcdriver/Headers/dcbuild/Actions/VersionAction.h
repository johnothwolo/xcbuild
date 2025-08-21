/**
 Copyright (c) 2015-present, Facebook, Inc.
 All rights reserved.

 This source code is licensed under the BSD-style license found in the
 LICENSE file in the root directory of this source tree.
 */

#ifndef dcbuild_VersionAction_h
#define dcbuild_VersionAction_h

namespace libutil { class Filesystem; }
namespace process { class DCContext; }
namespace process { class Launcher; }
namespace process { class User; }

namespace dcbuild {

class Options;

class VersionAction {
private:
    VersionAction();
   ~VersionAction();

public:
    static int
    Run(process::User const *user, process::DCContext const *processContext, libutil::Filesystem const *filesystem, Options const &options);
};

}

#endif // !dcbuild_VersionAction_h
