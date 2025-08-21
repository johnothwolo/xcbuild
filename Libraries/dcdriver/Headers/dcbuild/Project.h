//
// Created by John Othwolo on 3/20/22.
//

#ifndef XCBUILD_PROJECT_H
#define XCBUILD_PROJECT_H

#include <unordered_map>
#include <string>
#include <vector>

namespace plist   { class Dictionary; }
namespace plist   { class Array;      }
namespace process { class DCContext; }
namespace dcbuild { class Options;    }

namespace dcbuild {

class Project {
public:
  Project(const process::DCContext *context, dcbuild::Options const &options);

  [[nodiscard]] bool hasDependencies() const;
  [[nodiscard]] bool isAlias() const;

  [[nodiscard]] std::string getProjectName() const;
  [[nodiscard]] std::string getOriginalProjectName() const;
  [[nodiscard]] std::string getProjectNameAndVersion() const;
  [[nodiscard]] std::string getProjectTarget() const;
  [[nodiscard]] std::string getProjectVersion() const;
  plist::Array *getHeaderDependencies();
  plist::Array *getBuildDependencies();
  std::unordered_map<std::string, std::string> getEnvironmentVariables();
  std::unordered_map<std::string, std::string> getXcodeBuildSettings();
  plist::Dictionary *getProjectSourceSite();
  std::string getXcodeProductBundleType();

private:
  bool m_hasDependencies;
  bool m_isAlias;
  struct {
    plist::Dictionary *dictionary; // is not nullptr in alias
    std::string name;
  } m_projectOriginal;
  plist::Dictionary *m_projectDictionary;
  plist::Array *m_headerDependencies;
  plist::Array *m_buildDependencies;
  std::string m_projectName;
  std::string m_projectTarget;
  std::string m_projectVersion;
  std::unordered_map<std::string, std::string> m_environment;
};

} // namespace dcbuild
#endif // XCBUILD_PROJECT_H
