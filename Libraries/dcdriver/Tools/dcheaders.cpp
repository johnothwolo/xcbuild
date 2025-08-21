//
//  main.cpp
//  dcbuild
//
//  Created by John Othwolo on 10/8/21.
//  Copyright © 2021 Pure Darwin. All rights reserved.
//

#include <libutil/DefaultFilesystem.h>
#include <dcbuild/Driver.h>
#include <process/DefaultLauncher.h>
#include <process/DefaultUser.h>
#include <process/DCContext.h>

using libutil::DefaultFilesystem;


int main(int argc, const char * argv[]) {
  DefaultFilesystem filesystem = DefaultFilesystem();
  auto processContext = process::DCContext();
  auto processLauncher = process::DefaultLauncher();
  auto user = process::DefaultUser();
  return dcbuild::Driver::Run(&user, &processContext, &processLauncher, &filesystem);
}

