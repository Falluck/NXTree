// i18n.h — Traductions (anglais, français, russe) et formats propres à chaque langue
#pragma once

#include <string>

enum class Lang : int { En = 0, Fr = 1, Ru = 2, Count = 3 };

// Identifiants des textes (définis dans strings.inc)
enum class Str : int {
#define X(id, en, fr, ru) id,
#include "strings.inc"
#undef X
    Count
};

// Langue courante
void i18nSetLang(Lang lang);
Lang i18nLang();

// Langue de la console (français et russe reconnus, anglais sinon)
Lang i18nDetectSystemLang();

// Nom d'une langue dans cette langue (« English », « Français », « Русский »)
const char* langName(Lang lang);

// Texte traduit, et version formatée façon printf
const char* tr(Str id);
std::string trf(Str id, ...);

// Formats numériques de la langue courante
char decimalSeparator();             // '.' en anglais, ',' sinon
const char* thousandsSeparator();    // ',' en anglais, espace insécable sinon
const char* sizeUnit(int power);     // 0 = octets, 1 = Kio, 2 = Mio, 3 = Gio, 4 = Tio
