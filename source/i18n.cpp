// i18n.cpp — Table des traductions et détection de la langue de la console
#include "i18n.h"

#include <switch.h>

#include <cstdarg>
#include <cstdio>

static Lang g_lang = Lang::En;

// Table [identifiant][langue], générée depuis strings.inc
static const char* const kTable[][(int)Lang::Count] = {
#define X(id, en, fr, ru) {en, fr, ru},
#include "strings.inc"
#undef X
};
static_assert(sizeof(kTable) / sizeof(kTable[0]) == (size_t)Str::Count, "table de traductions incomplète");

void i18nSetLang(Lang lang) {
    if ((int)lang >= 0 && lang < Lang::Count) g_lang = lang;
}

Lang i18nLang() { return g_lang; }

Lang i18nDetectSystemLang() {
    Lang result = Lang::En;
    if (R_SUCCEEDED(setInitialize())) {
        u64 code = 0;
        SetLanguage lang;
        if (R_SUCCEEDED(setGetSystemLanguage(&code)) && R_SUCCEEDED(setMakeLanguage(code, &lang))) {
            if (lang == SetLanguage_FR || lang == SetLanguage_FRCA) result = Lang::Fr;
            else if (lang == SetLanguage_RU) result = Lang::Ru;
        }
        setExit();
    }
    return result;
}

const char* langName(Lang lang) {
    switch (lang) {
        case Lang::Fr: return "Français";
        case Lang::Ru: return "Русский";
        default: return "English";
    }
}

const char* tr(Str id) {
    return kTable[(int)id][(int)g_lang];
}

std::string trf(Str id, ...) {
    char buf[512];
    va_list args;
    va_start(args, id);
    vsnprintf(buf, sizeof(buf), tr(id), args);
    va_end(args);
    return buf;
}

char decimalSeparator() { return g_lang == Lang::En ? '.' : ','; }

const char* thousandsSeparator() { return g_lang == Lang::En ? "," : "\xC2\xA0"; }

const char* sizeUnit(int power) {
    static const char* const units[(int)Lang::Count][5] = {
        {"B", "KiB", "MiB", "GiB", "TiB"},
        {"o", "Kio", "Mio", "Gio", "Tio"},
        {"Б", "КиБ", "МиБ", "ГиБ", "ТиБ"},
    };
    if (power < 0) power = 0;
    if (power > 4) power = 4;
    return units[(int)g_lang][power];
}
