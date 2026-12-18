// i18n.h — Translations (English, French, Russian) and per-language formats
#pragma once

#include <string>

enum class Lang : int { En = 0, Fr = 1, Ru = 2, Count = 3 };

// Text identifiers (defined in strings.inc)
enum class Str : int {
#define X(id, en, fr, ru) id,
#include "strings.inc"
#undef X
    Count
};

// Current language
void i18nSetLang(Lang lang);
Lang i18nLang();

// Console language (French and Russian recognized, English otherwise)
Lang i18nDetectSystemLang();

// Name of a language in that language ("English", "Français", "Русский")
const char* langName(Lang lang);

// Translated text, and printf-style formatted version
const char* tr(Str id);
std::string trf(Str id, ...);

// Number formats of the current language
char decimalSeparator();             // '.' in English, ',' otherwise
const char* thousandsSeparator();    // ',' in English, non-breaking space otherwise
const char* sizeUnit(int power);     // 0 = bytes, 1 = KiB, 2 = MiB, 3 = GiB, 4 = TiB
