/**
Copyright (c) 2015-present, Facebook, Inc.
All rights reserved.

This source code is licensed under the BSD-style license found in the
                                                    LICENSE file in the root directory of this source tree.
                                                        */

#ifndef dcbuild_ListAction_h
#define dcbuild_ListAction_h

namespace libutil { class Filesystem; }
namespace process { class DCContext; }
namespace process { class Launcher; }
namespace process { class User; }

namespace dcbuild {

class Options;

class ListAction {
private:
  ListAction();
 ~ListAction();

public:
 static int
  Run(process::User const *user, process::DCContext const *processContext, process::Launcher *processLauncher, libutil::Filesystem *filesystem, Options const &options);
};

}

#endif // !dcbuild_ListAction_h
