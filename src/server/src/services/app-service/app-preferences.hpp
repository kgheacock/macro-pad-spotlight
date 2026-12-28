#pragma once
#include <string>
#include <vector>
#include <glaze/core/common.hpp>
#include <glaze/core/meta.hpp>
#include <QCoreApplication>
#include "command/preference-schema.hpp"


struct AppPreferences {
  std::vector<std::string> paths;
};

template <> struct PreferenceSchema<AppPreferences> {
  Q_DECLARE_TR_FUNCTIONS(AppPreferences)
public:
  PreferenceMeta paths{
      .title = tr("Application directories"),
      .description =
          tr("Directories applications are sourced from. System directories are always scanned and "
             "cannot be removed."),
      .kind = PreferenceMeta::Kind::Directories,
  };
};
