// font.h — Chargement de la police système de la Switch (service pl)
// et rendu de texte avec cache de textures.
#pragma once

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <switch.h>

#include <list>
#include <string>
#include <unordered_map>

class Font {
public:
    // Initialise le service pl et récupère la police partagée.
    // Retourne le code Result en cas d'échec (0 = succès).
    Result init(SDL_Renderer* renderer);
    void exit();

    // Dessine un texte UTF-8. align : 0 = gauche, 1 = centré, 2 = droite (x = bord de référence).
    // maxW > 0 : le texte est tronqué avec « … » s'il dépasse cette largeur.
    // Retourne la largeur effectivement dessinée.
    int draw(const std::string& text, int x, int y, int size, SDL_Color color,
             int align = 0, int maxW = 0);

    // Mesure la largeur d'un texte en pixels.
    int width(const std::string& text, int size);
    // Vrai si la police contient le caractère (ex. 0x0416 « Ж » pour le cyrillique).
    bool hasGlyph(uint16_t codepoint);
    // Hauteur de ligne pour une taille donnée.
    int lineHeight(int size);

    // Vide le cache de textures (à appeler si la mémoire devient critique).
    void clearCache();

private:
    TTF_Font* get(int size);
    SDL_Texture* render(const std::string& text, int size, SDL_Color color, int& w, int& h);
    std::string ellipsize(const std::string& text, int size, int maxW);
    std::string computeEllipsis(const std::string& text, int size, int maxW);

    struct CachedText {
        SDL_Texture* tex;
        int w, h;
        std::list<std::string>::iterator lruIt;
    };

    SDL_Renderer* m_renderer = nullptr;
    PlFontData m_fontData{};
    bool m_plOk = false;
    std::unordered_map<int, TTF_Font*> m_fonts;          // une instance TTF par taille
    std::unordered_map<std::string, CachedText> m_cache; // textes déjà rendus
    std::list<std::string> m_lru;                        // ordre d'utilisation (front = récent)
    std::unordered_map<std::string, std::string> m_ellipsized; // textes tronqués déjà calculés
    static constexpr size_t kMaxCache = 600;
};

extern Font g_font;
