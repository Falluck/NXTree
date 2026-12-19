// font.cpp — System fonts (pl service), per-character fallback + text texture cache
#include "font.h"

Font g_font;

// Font order for characters other than CJK: Standard covers Latin, Cyrillic and Japanese
static const int kLatinOrder[] = {
    PlSharedFontType_Standard, PlSharedFontType_NintendoExt, PlSharedFontType_ChineseSimplified,
    PlSharedFontType_ExtChineseSimplified, PlSharedFontType_ChineseTraditional, PlSharedFontType_KO,
};

// Ideograms, kana, hangul and full-width forms: the glyph shape depends on the language
static bool isCjk(uint32_t cp) {
    return (cp >= 0x1100 && cp <= 0x11FF) ||   // hangul jamo
           (cp >= 0x2E80 && cp <= 0x9FFF) ||   // CJK radicals, punctuation, kana, ideograms
           (cp >= 0xAC00 && cp <= 0xD7AF) ||   // hangul syllables
           (cp >= 0xF900 && cp <= 0xFAFF) ||   // compatibility ideograms
           (cp >= 0xFF00 && cp <= 0xFFEF) ||   // full-width forms
           cp >= 0x20000;                      // extension ideograms
}

// Decodes the UTF-8 character at s[i] and advances i (invalid bytes give U+FFFD)
static uint32_t nextCodepoint(const std::string& s, size_t& i) {
    const unsigned char c = (unsigned char)s[i];
    int len = c < 0x80 ? 1 : (c >> 5) == 0x6 ? 2 : (c >> 4) == 0xE ? 3 : (c >> 3) == 0x1E ? 4 : 0;
    if (len == 0 || i + len > s.size()) {
        i++;
        return 0xFFFD;
    }
    uint32_t cp = len == 1 ? c : len == 2 ? (c & 0x1F) : len == 3 ? (c & 0x0F) : (c & 0x07);
    for (int k = 1; k < len; k++) cp = (cp << 6) | ((unsigned char)s[i + k] & 0x3F);
    i += len;
    return cp;
}

Result Font::init(SDL_Renderer* renderer) {
    m_renderer = renderer;

    Result rc = plInitialize(PlServiceType_User);
    if (R_FAILED(rc)) return rc;
    m_plOk = true;

    // Standard is required; the other fonts are optional (fallback for their scripts)
    for (int i = 0; i < kFontCount; i++) {
        Result r = plGetSharedFontByType(&m_fontData[i], (PlSharedFontType)i);
        m_fontOk[i] = R_SUCCEEDED(r);
        if (i == PlSharedFontType_Standard && R_FAILED(r)) return r;
    }
    setLanguage(Lang::En);

    if (TTF_Init() != 0) return MAKERESULT(Module_HomebrewAbi, 1);

    // Checks that a standard size opens correctly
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

TTF_Font* Font::get(int font, int size) {
    if (font < 0 || font >= kFontCount || !m_fontOk[font]) return nullptr;
    const int key = font * 1000 + size;
    auto it = m_fonts.find(key);
    if (it != m_fonts.end()) return it->second;

    // The font lives in shared memory: SDL_RWFromConstMem does not copy it.
    SDL_RWops* rw = SDL_RWFromConstMem(m_fontData[font].address, (int)m_fontData[font].size);
    if (!rw) return nullptr;
    TTF_Font* f = TTF_OpenFontRW(rw, 1, size); // 1 = SDL closes the RWops together with the font
    if (f) m_fonts[key] = f;
    else m_fontOk[font] = false; // unusable font: no longer tried
    return f;
}

void Font::setLanguage(Lang lang) {
    int first;
    switch (lang) {
        case Lang::ZhHans: first = PlSharedFontType_ChineseSimplified; break;
        case Lang::ZhHant: first = PlSharedFontType_ChineseTraditional; break;
        case Lang::Ko: first = PlSharedFontType_KO; break;
        default: first = PlSharedFontType_Standard; break; // Japanese shapes
    }
    std::vector<int> order{first};
    // Rest: Japanese, then simplified Chinese (and its extension), traditional, Korean, symbols
    static const int rest[] = {
        PlSharedFontType_Standard, PlSharedFontType_ChineseSimplified, PlSharedFontType_ExtChineseSimplified,
        PlSharedFontType_ChineseTraditional, PlSharedFontType_KO, PlSharedFontType_NintendoExt,
    };
    for (int f : rest)
        if (f != first) order.push_back(f);
    if (order != m_cjkOrder) {
        m_cjkOrder = order;
        clearCache(); // texts already rendered with the previous order
    }
}

int Font::fontFor(uint32_t cp, int size) {
    if (cp < 0x80) return PlSharedFontType_Standard; // ASCII: fast path
    auto provides = [&](int font) {
        TTF_Font* f = get(font, size);
        return f && TTF_GlyphIsProvided32(f, cp);
    };
    if (isCjk(cp)) {
        for (int font : m_cjkOrder)
            if (provides(font)) return font;
    } else {
        for (int font : kLatinOrder)
            if (provides(font)) return font;
    }
    return PlSharedFontType_Standard; // missing everywhere: Standard draws its "missing" box
}

// Splits the text into consecutive pieces drawn with the same font
void Font::splitRuns(const std::string& text, int size, std::vector<Run>& runs) {
    runs.clear();
    size_t i = 0;
    while (i < text.size()) {
        const size_t start = i;
        const int font = fontFor(nextCodepoint(text, i), size);
        if (runs.empty() || runs.back().font != font) runs.push_back({font, std::string()});
        runs.back().text.append(text, start, i - start);
    }
}

void Font::clearCache() {
    for (auto& kv : m_cache) SDL_DestroyTexture(kv.second.tex);
    m_cache.clear();
    m_lru.clear();
    m_ellipsized.clear();
}

SDL_Texture* Font::render(const std::string& text, int size, SDL_Color color, int& w, int& h) {
    // Cache key: size + color + text
    char prefix[32];
    snprintf(prefix, sizeof(prefix), "%d|%02x%02x%02x%02x|", size, color.r, color.g, color.b, color.a);
    std::string key = prefix + text;

    auto it = m_cache.find(key);
    if (it != m_cache.end()) {
        // Moves the entry to the front of the LRU list
        m_lru.splice(m_lru.begin(), m_lru, it->second.lruIt);
        w = it->second.w;
        h = it->second.h;
        return it->second.tex;
    }

    std::vector<Run> runs;
    splitRuns(text, size, runs);
    SDL_Surface* surf = nullptr;
    if (runs.size() == 1) {
        TTF_Font* f = get(runs[0].font, size);
        if (f) surf = TTF_RenderUTF8_Blended(f, text.c_str(), color);
    } else {
        // Several fonts: each piece is rendered, then placed on a common baseline
        std::vector<SDL_Surface*> parts(runs.size(), nullptr);
        int totalW = 0, maxAscent = 0, totalH = 0;
        for (size_t k = 0; k < runs.size(); k++) {
            TTF_Font* f = get(runs[k].font, size);
            if (!f) continue;
            parts[k] = TTF_RenderUTF8_Blended(f, runs[k].text.c_str(), color);
            if (!parts[k]) continue;
            totalW += parts[k]->w;
            if (TTF_FontAscent(f) > maxAscent) maxAscent = TTF_FontAscent(f);
        }
        for (size_t k = 0; k < runs.size(); k++) {
            if (!parts[k]) continue;
            const int top = maxAscent - TTF_FontAscent(get(runs[k].font, size));
            if (top + parts[k]->h > totalH) totalH = top + parts[k]->h;
        }
        if (totalW > 0 && totalH > 0)
            surf = SDL_CreateRGBSurfaceWithFormat(0, totalW, totalH, 32, SDL_PIXELFORMAT_ARGB8888);
        int x = 0;
        for (size_t k = 0; k < runs.size(); k++) {
            if (!parts[k]) continue;
            if (surf) {
                // The pieces do not overlap: a plain copy keeps their transparency
                SDL_SetSurfaceBlendMode(parts[k], SDL_BLENDMODE_NONE);
                SDL_Rect dst{x, maxAscent - TTF_FontAscent(get(runs[k].font, size)), parts[k]->w, parts[k]->h};
                SDL_BlitSurface(parts[k], nullptr, surf, &dst);
            }
            x += parts[k]->w;
            SDL_FreeSurface(parts[k]);
        }
    }
    if (!surf) return nullptr;
    SDL_Texture* tex = SDL_CreateTextureFromSurface(m_renderer, surf);
    w = surf->w;
    h = surf->h;
    SDL_FreeSurface(surf);
    if (!tex) return nullptr;

    // Evicts the least recently used entry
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
    std::vector<Run> runs;
    splitRuns(text, size, runs);
    int total = 0;
    for (const Run& run : runs) {
        TTF_Font* f = get(run.font, size);
        int w = 0, h = 0;
        if (f && TTF_SizeUTF8(f, run.text.c_str(), &w, &h) == 0) total += w;
    }
    return total;
}

bool Font::hasGlyph(uint32_t codepoint) {
    for (int font = 0; font < kFontCount; font++) {
        TTF_Font* f = get(font, 20);
        if (f && TTF_GlyphIsProvided32(f, codepoint)) return true;
    }
    return false;
}

int Font::lineHeight(int size) {
    TTF_Font* f = get(size);
    return f ? TTF_FontLineSkip(f) : size;
}

// Truncates the text (UTF-8 aware) and appends "…" to fit in maxW
std::string Font::ellipsize(const std::string& text, int size, int maxW) {
    // Cached result: measuring the text repeatedly is expensive every frame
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
        // Removes a complete UTF-8 character at the end of the string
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
