// font.h — Loads the Switch system fonts (pl service)
// and renders text with a texture cache.
//
// The console has one font per script: Standard (Latin, Cyrillic, Japanese),
// simplified Chinese (+ extension), traditional Chinese, Korean and Nintendo symbols.
// Each character is drawn with the first font that contains it.
#pragma once

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <switch.h>

#include <list>
#include <string>
#include <unordered_map>
#include <vector>

#include "i18n.h"

class Font {
public:
    // Initializes the pl service and retrieves the shared fonts.
    // Returns the Result code on failure (0 = success).
    Result init(SDL_Renderer* renderer);
    void exit();

    // Draws UTF-8 text. align: 0 = left, 1 = centered, 2 = right (x = reference edge).
    // maxW > 0: the text is truncated with "…" if it exceeds this width.
    // Returns the width actually drawn.
    int draw(const std::string& text, int x, int y, int size, SDL_Color color,
             int align = 0, int maxW = 0);

    // Measures the width of a text in pixels.
    int width(const std::string& text, int size);
    // True if one of the fonts contains the character (e.g. 0x0416 "Ж" for Cyrillic).
    bool hasGlyph(uint32_t codepoint);
    // Order of the fonts for CJK characters: the same ideogram is drawn differently
    // in Japanese, simplified and traditional Chinese. Clears the cache.
    void setLanguage(Lang lang);
    // Line height for a given size.
    int lineHeight(int size);

    // Clears the texture cache (call it if memory becomes critical).
    void clearCache();

private:
    static constexpr int kFontCount = PlSharedFontType_Total;

    // Piece of text drawn with a single font
    struct Run {
        int font;
        std::string text;
    };

    TTF_Font* get(int size) { return get(PlSharedFontType_Standard, size); }
    TTF_Font* get(int font, int size);
    int fontFor(uint32_t codepoint, int size);
    void splitRuns(const std::string& text, int size, std::vector<Run>& runs);
    SDL_Texture* render(const std::string& text, int size, SDL_Color color, int& w, int& h);
    std::string ellipsize(const std::string& text, int size, int maxW);
    std::string computeEllipsis(const std::string& text, int size, int maxW);

    struct CachedText {
        SDL_Texture* tex;
        int w, h;
        std::list<std::string>::iterator lruIt;
    };

    SDL_Renderer* m_renderer = nullptr;
    PlFontData m_fontData[kFontCount]{};
    bool m_fontOk[kFontCount]{};
    std::vector<int> m_cjkOrder; // font order for CJK characters (U+2E80 and above)
    bool m_plOk = false;
    std::unordered_map<int, TTF_Font*> m_fonts;          // one TTF instance per font and size
    std::unordered_map<std::string, CachedText> m_cache; // already rendered texts
    std::list<std::string> m_lru;                        // usage order (front = recent)
    std::unordered_map<std::string, std::string> m_ellipsized; // already computed truncated texts
    static constexpr size_t kMaxCache = 600;
};

extern Font g_font;
