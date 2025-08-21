//
//  Receipt.hpp
//  darwibuild
//
//  Created by John Othwolo on 12/8/21.
//  Copyright © 2021 Pure Darwin. All rights reserved.
//

#ifndef Receipt_hpp
#define Receipt_hpp

#include <string>

namespace libutil { class Filesystem; }
namespace process { class DCContext; }
namespace process { class Launcher; }
namespace process { class User; }

namespace dcbuild {

class Options;
class Project;

class Receipt {
private:
    Receipt(const process::DCContext *context,
          libutil::Filesystem *filesystem,
          dcbuild::Project *project);
public:
  static Receipt GetReceipt(const process::DCContext *context,
                            libutil::Filesystem *filesystem,
                            dcbuild::Project *project);

public:
    [[nodiscard]] bool exists() const;
    int create(const std::string &dstroot, bool overwrite = false);
    int audit();

public:
    static constexpr char* RECEIPTDIR = (char*)"/usr/local/dcbuild/receipts";

private:
    bool m_onDisk = false;
    const process::DCContext *m_context;
    libutil::Filesystem *m_filesystem;
    dcbuild::Project *m_project;
};

}

#endif /* Receipt_hpp */
