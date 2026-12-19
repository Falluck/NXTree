// i18n.h — Translations and per-language formats
#pragma once

#include <cstdint>
#include <string>

// Supported languages (columns of strings.inc, in the same order)
enum class Lang : int { En, Fr, Ru, De, Es, It, Nl, Pt, Ja, ZhHans, ZhHant, Ko, Count };

// Text identifiers (defined in strings.inc)
enum class Str : int {
#define X(id, en, fr, ru, de, es, it, nl, pt, ja, zhs, zht, ko) id,
#include "strings.inc"
#undef X
    Count
};

// Current language
void i18nSetLang(Lang lang);
Lang i18nLang();

// Console language (one of the supported languages, English otherwise)
Lang i18nDetectSystemLang();

// Name of a language in that language ("English", "Français", "日本語"…)
const char* langName(Lang lang);

// A character that only a font able to display this language contains
// (e.g. "Ж" for Russian, "한" for Korean); 0 for languages written in Latin script.
uint32_t langSampleGlyph(Lang lang);

// Translated text, and printf-style formatted version
const char* tr(Str id);
std::string trf(Str id, ...);

// Number formats of the current language
char decimalSeparator();             // '.' (English, CJK) or ','
const char* thousandsSeparator();    // ',', '.' or non-breaking space
bool spaceBeforePercent();           // "45,3 %" (French, German…) or "45.3%"
const char* sizeUnit(int power);     // 0 = bytes, 1 = KiB, 2 = MiB, 3 = GiB, 4 = TiB
