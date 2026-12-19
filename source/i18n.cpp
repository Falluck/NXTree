// i18n.cpp — Translation table and detection of the console language
#include "i18n.h"

#include <switch.h>

#include <cstdarg>
#include <cstdio>

static Lang g_lang = Lang::En;

// [identifier][language] table, generated from strings.inc
static const char* const kTable[][(int)Lang::Count] = {
#define X(id, en, fr, ru, de, es, it, nl, pt, ja, zhs, zht, ko) {en, fr, ru, de, es, it, nl, pt, ja, zhs, zht, ko},
#include "strings.inc"
#undef X
};
static_assert(sizeof(kTable) / sizeof(kTable[0]) == (size_t)Str::Count, "incomplete translation table");

void i18nSetLang(Lang lang) {
    if ((int)lang >= 0 && lang < Lang::Count) g_lang = lang;
}

Lang i18nLang() { return g_lang; }

static Lang fromSystemLanguage(SetLanguage lang) {
    switch (lang) {
        case SetLanguage_FR:
        case SetLanguage_FRCA: return Lang::Fr;
        case SetLanguage_RU: return Lang::Ru;
        case SetLanguage_DE: return Lang::De;
        case SetLanguage_ES:
        case SetLanguage_ES419: return Lang::Es;
        case SetLanguage_IT: return Lang::It;
        case SetLanguage_NL: return Lang::Nl;
        case SetLanguage_PT:
        case SetLanguage_PTBR: return Lang::Pt;
        case SetLanguage_JA: return Lang::Ja;
        case SetLanguage_ZHCN:
        case SetLanguage_ZHHANS: return Lang::ZhHans;
        case SetLanguage_ZHTW:
        case SetLanguage_ZHHANT: return Lang::ZhHant;
        case SetLanguage_KO: return Lang::Ko;
        default: return Lang::En;
    }
}

Lang i18nDetectSystemLang() {
    Lang result = Lang::En;
    if (R_SUCCEEDED(setInitialize())) {
        u64 code = 0;
        SetLanguage lang;
        if (R_SUCCEEDED(setGetSystemLanguage(&code)) && R_SUCCEEDED(setMakeLanguage(code, &lang)))
            result = fromSystemLanguage(lang);
        setExit();
    }
    return result;
}

const char* langName(Lang lang) {
    static const char* const names[(int)Lang::Count] = {
        "English", "Français", "Русский", "Deutsch", "Español", "Italiano",
        "Nederlands", "Português", "日本語", "简体中文", "繁體中文", "한국어",
    };
    return ((int)lang >= 0 && lang < Lang::Count) ? names[(int)lang] : names[0];
}

uint32_t langSampleGlyph(Lang lang) {
    switch (lang) {
        case Lang::Ru: return 0x0416;     // Ж
        case Lang::Ja: return 0x3042;     // あ
        case Lang::ZhHans: return 0x8FD9; // 这 (simplified)
        case Lang::ZhHant: return 0x9019; // 這 (traditional)
        case Lang::Ko: return 0xD55C;     // 한
        default: return 0;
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

static bool usesDecimalPoint() {
    switch (g_lang) {
        case Lang::En:
        case Lang::Ja:
        case Lang::ZhHans:
        case Lang::ZhHant:
        case Lang::Ko: return true;
        default: return false;
    }
}

char decimalSeparator() { return usesDecimalPoint() ? '.' : ','; }

const char* thousandsSeparator() {
    if (usesDecimalPoint()) return ",";
    if (g_lang == Lang::Fr || g_lang == Lang::Ru) return "\xC2\xA0"; // non-breaking space
    return ".";                                                       // German, Spanish, Italian…
}

bool spaceBeforePercent() {
    return g_lang == Lang::Fr || g_lang == Lang::Ru || g_lang == Lang::De || g_lang == Lang::Es;
}

const char* sizeUnit(int power) {
    static const char* const binary[5] = {"B", "KiB", "MiB", "GiB", "TiB"};
    static const char* const french[5] = {"o", "Kio", "Mio", "Gio", "Tio"};
    static const char* const russian[5] = {"Б", "КиБ", "МиБ", "ГиБ", "ТиБ"};
    if (power < 0) power = 0;
    if (power > 4) power = 4;
    if (g_lang == Lang::Fr) return french[power];
    if (g_lang == Lang::Ru) return russian[power];
    return binary[power];
}
