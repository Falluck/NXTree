// font.cpp — Police système (service pl) + cache de textures de texte
#include "font.h"

Font g_font;

Result Font::init(SDL_Renderer* renderer) {
    m_renderer = renderer;

    Result rc = plInitialize(PlServiceType_User);
    if (R_FAILED(rc)) return rc;
    m_plOk = true;

    rc = plGetSharedFontByType(&m_fontData, PlSharedFontType_Standard);
    if (R_FAILED(rc)) return rc;

    if (TTF_Init() != 0) return MAKERESULT(Module_HomebrewAbi, 1);

    // Vérifie qu'une taille standard s'ouvre correctement
    if (!get(20)) return MAKERESULT(Module_HomebrewAbi, 2);
    return 0;
}

void Font::exit() {
    clearCache();
    for (auto& kv : m_fonts) TTF_CloseFont(kv.second);
    m_fonts.clear();
    if (TTF_WasInit()) TTF_Quit();
    if (m_plOk) plExit();
    m_plOk = false;
}

TTF_Font* Font::get(int size) {
    auto it = m_fonts.find(size);
    if (it != m_fonts.end()) return it->second;

    // La police est en mémoire partagée : SDL_RWFromConstMem ne la copie pas.
    SDL_RWops* rw = SDL_RWFromConstMem(m_fontData.address, (int)m_fontData.size);
    if (!rw) return nullptr;
    TTF_Font* f = TTF_OpenFontRW(rw, 1, size); // 1 = SDL ferme le RWops avec la police
    if (f) m_fonts[size] = f;
    return f;
}

void Font::clearCache() {
    for (auto& kv : m_cache) SDL_DestroyTexture(kv.second.tex);
    m_cache.clear();
    m_lru.clear();
    m_ellipsized.clear();
}

SDL_Texture* Font::render(const std::string& text, int size, SDL_Color color, int& w, int& h) {
    // Clé de cache : taille + couleur + texte
    char prefix[32];
    snprintf(prefix, sizeof(prefix), "%d|%02x%02x%02x%02x|", size, color.r, color.g, color.b, color.a);
    std::string key = prefix + text;

    auto it = m_cache.find(key);
    if (it != m_cache.end()) {
        // Remonte l'entrée en tête de la liste LRU
        m_lru.splice(m_lru.begin(), m_lru, it->second.lruIt);
        w = it->second.w;
        h = it->second.h;
        return it->second.tex;
    }

    TTF_Font* f = get(size);
    if (!f) return nullptr;
    SDL_Surface* surf = TTF_RenderUTF8_Blended(f, text.c_str(), color);
    if (!surf) return nullptr;
    SDL_Texture* tex = SDL_CreateTextureFromSurface(m_renderer, surf);
    w = surf->w;
    h = surf->h;
    SDL_FreeSurface(surf);
    if (!tex) return nullptr;

    // Éviction de l'entrée la moins récemment utilisée
    if (m_cache.size() >= kMaxCache) {
        const std::string& old = m_lru.back();
        auto oit = m_cache.find(old);
        if (oit != m_cache.end()) {
            SDL_DestroyTexture(oit->second.tex);
            m_cache.erase(oit);
        }
        m_lru.pop_back();
    }
    m_lru.push_front(key);
    m_cache[key] = CachedText{tex, w, h, m_lru.begin()};
    return tex;
}

int Font::width(const std::string& text, int size) {
    if (text.empty()) return 0;
    TTF_Font* f = get(size);
    int w = 0, h = 0;
    if (f) TTF_SizeUTF8(f, text.c_str(), &w, &h);
    return w;
}

bool Font::hasGlyph(uint16_t codepoint) {
    TTF_Font* f = get(20);
    return f && TTF_GlyphIsProvided(f, codepoint);
}

int Font::lineHeight(int size) {
    TTF_Font* f = get(size);
    return f ? TTF_FontLineSkip(f) : size;
}

// Tronque le texte (en respectant l'UTF-8) et ajoute « … » pour tenir dans maxW
std::string Font::ellipsize(const std::string& text, int size, int maxW) {
    // Résultat mis en cache : la mesure répétée du texte est coûteuse à chaque image
    std::string key = std::to_string(size) + "|" + std::to_string(maxW) + "|" + text;
    auto it = m_ellipsized.find(key);
    if (it != m_ellipsized.end()) return it->second;
    if (m_ellipsized.size() > 4000) m_ellipsized.clear();

    std::string result = computeEllipsis(text, size, maxW);
    m_ellipsized.emplace(std::move(key), result);
    return result;
}

std::string Font::computeEllipsis(const std::string& text, int size, int maxW) {
    if (width(text, size) <= maxW) return text;
    const std::string dots = "\xE2\x80\xA6"; // « … »
    std::string s = text;
    while (!s.empty()) {
        // Retire un caractère UTF-8 complet en fin de chaîne
        size_t n = s.size() - 1;
        while (n > 0 && ((unsigned char)s[n] & 0xC0) == 0x80) n--;
        s.erase(n);
        if (width(s + dots, size) <= maxW) return s + dots;
    }
    return dots;
}

int Font::draw(const std::string& text, int x, int y, int size, SDL_Color color, int align, int maxW) {
    if (text.empty()) return 0;
    const std::string& t = (maxW > 0) ? ellipsize(text, size, maxW) : text;
    int w = 0, h = 0;
    SDL_Texture* tex = render(t, size, color, w, h);
    if (!tex) return 0;
    if (align == 1) x -= w / 2;
    else if (align == 2) x -= w;
    SDL_Rect dst{x, y, w, h};
    SDL_RenderCopy(m_renderer, tex, nullptr, &dst);
    return w;
}
