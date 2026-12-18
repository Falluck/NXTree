// config.h — Fichier de configuration NXTree.ini, placé à côté du .nro
#pragma once

#include <string>

#include "i18n.h"

enum class LangSetting : int { Auto = 0, En = 1, Fr = 2, Ru = 3, Count = 4 };

struct Config {
    LangSetting language = LangSetting::Auto;
};

// Détermine l'emplacement du fichier (dossier du .nro d'après argv[0]), puis le lit.
// S'il n'existe pas, il est créé avec les valeurs par défaut.
void configInit(int argc, char** argv);
bool configSave();
Config& config();
const std::string& configPath();

// Langue effective d'un réglage (Auto : langue de la console, anglais par défaut).
Lang resolveLanguage(LangSetting setting);
