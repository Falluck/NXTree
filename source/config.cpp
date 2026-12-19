// config.cpp — Reads / writes NXTree.ini ("key=value" format, ";" lines ignored)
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

// Value written in NXTree.ini for each setting (same order as LangSetting)
static const char* const kCodes[(int)LangSetting::Count] = {
    "auto", "en", "fr", "ru", "de", "es", "it", "nl", "pt", "ja", "zh-hans", "zh-hant", "ko",
};

Lang resolveLanguage(LangSetting setting) {
    if (setting <= LangSetting::Auto || setting >= LangSetting::Count) return i18nDetectSystemLang();
    return (Lang)((int)setting - 1);
}

static LangSetting settingFromString(const char* value) {
    for (int i = 0; i < (int)LangSetting::Count; i++)
        if (strcasecmp(value, kCodes[i]) == 0) return (LangSetting)i;
    // Usual aliases
    if (strcasecmp(value, "zh") == 0 || strcasecmp(value, "zh-cn") == 0) return LangSetting::ZhHans;
    if (strcasecmp(value, "zh-tw") == 0) return LangSetting::ZhHant;
    if (strcasecmp(value, "pt-br") == 0) return LangSetting::Pt;
    return LangSetting::Auto; // "auto" or unknown value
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
            g_config.language = settingFromString(value.c_str());
        }
    }
    fclose(f);
    return true;
}

bool configSave() {
    FILE* f = fopen(g_path.c_str(), "w");
    if (!f) return false;
    fprintf(f, "; NXTree configuration\n");
    fprintf(f, "; language = auto | en | fr | ru | de | es | it | nl | pt | ja | zh-hans | zh-hant | ko\n");
    fprintf(f, ";   auto : console language if supported, English otherwise\n");
    fprintf(f, "language=%s\n", kCodes[(int)g_config.language]);
    fclose(f);
    return true;
}

void configInit(int argc, char** argv) {
    // argv[0] = path of the .nro provided by the Homebrew Menu (e.g. "sdmc:/switch/NXTree/NXTree.nro")
    std::string dir = kDefaultDir;
    if (argc > 0 && argv && argv[0] && strncmp(argv[0], "sdmc:/", 6) == 0) {
        std::string nro = argv[0];
        size_t slash = nro.find_last_of('/');
        if (slash != std::string::npos) dir = nro.substr(0, slash + 1);
    }
    g_path = dir + kFileName;
    if (!load()) configSave(); // first launch: creates the file with language=auto
}
