//
//  InitAction.h
//  xcdarwinbuild
//
//  Created by John Othwolo on 10/21/21.
//  Copyright © 2021 Pure Darwin. All rights reserved.
//

#ifndef dcbuild_InitAction_h
#define dcbuild_InitAction_h


namespace libutil { class Filesystem; }
namespace process { class DCContext; }
namespace process { class Launcher; }
namespace process { class User; }

namespace dcbuild {

class Options;

class InitAction {
private:
    InitAction();
   ~InitAction();

public:
    static int
    Run(process::User const *user,
      process::DCContext const *processContext,
      process::Launcher *processLauncher,
      libutil::Filesystem *filesystem, Options const &options);
};

}

#endif /* dcbuild_InitAction_h */
