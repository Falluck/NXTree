// config.cpp — Lecture / écriture de NXTree.ini (format « clé=valeur », lignes « ; » ignorées)
#include "config.h"

#include <cctype>
#include <cstdio>
#include <cstring>
#include <strings.h>

static Config g_config;
static std::string g_path;

static constexpr const char* kDefaultDir = "sdmc:/switch/NXTree/";
static constexpr const char* kFileName = "NXTree.ini";

Config& config() { return g_config; }
const std::string& configPath() { return g_path; }

Lang resolveLanguage(LangSetting setting) {
    switch (setting) {
        case LangSetting::En: return Lang::En;
        case LangSetting::Fr: return Lang::Fr;
        case LangSetting::Ru: return Lang::Ru;
        default: return i18nDetectSystemLang();
    }
}

static const char* settingToString(LangSetting s) {
    switch (s) {
        case LangSetting::En: return "en";
        case LangSetting::Fr: return "fr";
        case LangSetting::Ru: return "ru";
        default: return "auto";
    }
}

static std::string trim(const std::string& s) {
    size_t a = 0, b = s.size();
    while (a < b && isspace((unsigned char)s[a])) a++;
    while (b > a && isspace((unsigned char)s[b - 1])) b--;
    return s.substr(a, b - a);
}

static bool load() {
    FILE* f = fopen(g_path.c_str(), "r");
    if (!f) return false;
    char line[256];
    while (fgets(line, sizeof(line), f)) {
        std::string l = trim(line);
        if (l.empty() || l[0] == ';' || l[0] == '#') continue;
        size_t eq = l.find('=');
        if (eq == std::string::npos) continue;
        std::string key = trim(l.substr(0, eq)), value = trim(l.substr(eq + 1));
        if (strcasecmp(key.c_str(), "language") == 0) {
            if (strcasecmp(value.c_str(), "en") == 0) g_config.language = LangSetting::En;
            else if (strcasecmp(value.c_str(), "fr") == 0) g_config.language = LangSetting::Fr;
            else if (strcasecmp(value.c_str(), "ru") == 0) g_config.language = LangSetting::Ru;
            else g_config.language = LangSetting::Auto; // « auto » ou valeur inconnue
        }
    }
    fclose(f);
    return true;
}

bool configSave() {
    FILE* f = fopen(g_path.c_str(), "w");
    if (!f) return false;
    fprintf(f, "; NXTree configuration\n");
    fprintf(f, "; language = auto | en | fr | ru\n");
    fprintf(f, ";   auto : console language (French / Russian), English otherwise\n");
    fprintf(f, "language=%s\n", settingToString(g_config.language));
    fclose(f);
    return true;
}

void configInit(int argc, char** argv) {
    // argv[0] = chemin du .nro fourni par l'Homebrew Menu (ex. « sdmc:/switch/NXTree/NXTree.nro »)
    std::string dir = kDefaultDir;
    if (argc > 0 && argv && argv[0] && strncmp(argv[0], "sdmc:/", 6) == 0) {
        std::string nro = argv[0];
        size_t slash = nro.find_last_of('/');
        if (slash != std::string::npos) dir = nro.substr(0, slash + 1);
    }
    g_path = dir + kFileName;
    if (!load()) configSave(); // premier lancement : crée le fichier avec language=auto
}
