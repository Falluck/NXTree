// config.h — NXTree.ini configuration file, stored next to the .nro
#pragma once

#include <string>

#include "i18n.h"

// Auto, then one value per language in the order of Lang (setting = Lang + 1)
enum class LangSetting : int { Auto, En, Fr, Ru, De, Es, It, Nl, Pt, Ja, ZhHans, ZhHant, Ko, Count };
static_assert((int)LangSetting::Count == (int)Lang::Count + 1, "LangSetting must mirror Lang");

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
