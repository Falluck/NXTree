// config.h — NXTree.ini configuration file, stored next to the .nro
#pragma once

#include <string>

#include "i18n.h"

enum class LangSetting : int { Auto = 0, En = 1, Fr = 2, Ru = 3, Count = 4 };

struct Config {
    LangSetting language = LangSetting::Auto;
};

// Determines the file location (folder of the .nro from argv[0]), then reads it.
// If it does not exist, it is created with the default values.
void configInit(int argc, char** argv);
bool configSave();
Config& config();
const std::string& configPath();

// Effective language of a setting (Auto: console language, English by default).
Lang resolveLanguage(LangSetting setting);
