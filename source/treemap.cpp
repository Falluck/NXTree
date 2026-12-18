// treemap.cpp — Disposition squarified, couleurs par extension, rendu en texture cache
#include "treemap.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstring>

#include "extensions.h"
#include "titles.h"

static constexpr float kMinSide = 2.0f;   // rectangles plus petits : non dessinés (regroupés dans le parent)
static constexpr float kMinSplit = 4.0f;  // en dessous, un dossier n'est pas subdivisé
static constexpr float kInsetMin = 8.0f;  // au-dessus, un dossier a une marge de 1 px (contour visible)

static constexpr SDL_Color kDirColor{52, 52, 60, 255};    // fond d'un dossier (petits éléments regroupés)
static constexpr SDL_Color kBorder{18, 18, 22, 255};

// Effet coussin : hauteur initiale des bosses, atténuation par niveau, éclairage
static constexpr float kCushionH = 0.5f;
static constexpr float kCushionF = 0.75f;
static constexpr float kAmbient = 0.20f;  // lumière ambiante
static constexpr float kDiffuse = 0.95f;  // lumière diffuse
// Direction de la lumière (1, 2, 10) normalisée : éclairage venant du haut à gauche
static constexpr float kLx = -0.09759f, kLy = -0.19518f, kLz = 0.97590f;

static inline SDL_Rect toPixels(float x, float y, float w, float h, int ox, int oy) {
    int x0 = (int)(x + 0.5f), y0 = (int)(y + 0.5f);
    int x1 = (int)(x + w + 0.5f), y1 = (int)(y + h + 0.5f);
    return {ox + x0, oy + y0, x1 - x0, y1 - y0};
}

// =====================================================================
// Couleurs par extension
// =====================================================================
std::string fileExtension(const char* name) {
    const char* dot = strrchr(name, '.');
    if (!dot || dot == name || dot[1] == '\0') return "";
    std::string ext(dot + 1);
    if (ext.size() > 12) return ""; // pas une vraie extension
    for (char& c : ext) c = (char)tolower((unsigned char)c);
    return ext;
}

SDL_Color contentsColor() { return {215, 80, 150, 255}; }

SDL_Color extensionColor(const std::string& ext) {
    struct Entry { const char* ext; SDL_Color c; };
    static const Entry table[] = {
        // Jeux et contenus Switch
        {"nsp", {230, 95, 60, 255}},  {"nsz", {230, 95, 60, 255}},
        {"xci", {240, 130, 50, 255}}, {"xcz", {240, 130, 50, 255}},
        {"nca", {200, 70, 90, 255}},  {"ncz", {200, 70, 90, 255}},
        // Exécutables homebrew
        {"nro", {80, 160, 245, 255}}, {"nso", {80, 160, 245, 255}}, {"nacp", {80, 160, 245, 255}},
        {"kip", {110, 140, 240, 255}}, {"elf", {110, 140, 240, 255}},
        // Images
        {"jpg", {100, 200, 100, 255}}, {"jpeg", {100, 200, 100, 255}}, {"png", {100, 200, 100, 255}},
        {"bmp", {100, 200, 100, 255}}, {"gif", {100, 200, 100, 255}}, {"webp", {100, 200, 100, 255}},
        // Vidéos
        {"mp4", {50, 185, 175, 255}}, {"webm", {50, 185, 175, 255}}, {"mkv", {50, 185, 175, 255}},
        {"avi", {50, 185, 175, 255}}, {"mov", {50, 185, 175, 255}},
        // Audio
        {"mp3", {175, 120, 225, 255}}, {"ogg", {175, 120, 225, 255}}, {"wav", {175, 120, 225, 255}},
        {"flac", {175, 120, 225, 255}}, {"bfstm", {175, 120, 225, 255}},
        // Archives
        {"zip", {205, 175, 75, 255}}, {"7z", {205, 175, 75, 255}}, {"rar", {205, 175, 75, 255}},
        {"tar", {205, 175, 75, 255}}, {"gz", {205, 175, 75, 255}},
        // Données brutes, images disque
        {"bin", {125, 135, 205, 255}}, {"dat", {125, 135, 205, 255}}, {"img", {125, 135, 205, 255}},
        {"raw", {125, 135, 205, 255}},
        // Sauvegardes
        {"sav", {240, 205, 60, 255}},
        // Texte / configuration
        {"txt", {165, 165, 170, 255}}, {"ini", {165, 165, 170, 255}}, {"json", {165, 165, 170, 255}},
        {"log", {165, 165, 170, 255}}, {"xml", {165, 165, 170, 255}}, {"cfg", {165, 165, 170, 255}},
        {"md", {165, 165, 170, 255}},
    };
    if (ext.empty()) return {110, 110, 122, 255};
    for (const Entry& e : table)
        if (ext == e.ext) return e.c;

    // Extension inconnue : couleur stable dérivée d'un hachage (FNV-1a)
    static const SDL_Color palette[] = {
        {230, 120, 120, 255}, {120, 200, 230, 255}, {200, 220, 110, 255}, {230, 160, 210, 255},
        {150, 230, 170, 255}, {240, 180, 120, 255}, {160, 150, 240, 255}, {110, 210, 200, 255},
        {220, 200, 150, 255}, {190, 120, 170, 255}, {140, 180, 120, 255}, {120, 150, 190, 255},
    };
    uint32_t h = 2166136261u;
    for (char c : ext) h = (h ^ (uint8_t)c) * 16777619u;
    return palette[h % (sizeof(palette) / sizeof(palette[0]))];
}

// Un dossier « Nintendo/Contents », à la racine ou ailleurs (ex. emuMMC/SD00/Nintendo/Contents)
static bool isContentsDir(const Tree& tree, uint32_t node) {
    const Node& n = tree.nodes[node];
    if (!n.isDir || n.parent == kNoNode || strcmp(n.name, "Contents") != 0) return false;
    return strcmp(tree.nodes[n.parent].name, "Nintendo") == 0;
}

bool isUnderContents(const Tree& tree, uint32_t node) {
    for (uint32_t i = node; i != kNoNode && i != 0; i = tree.nodes[i].parent)
        if (isContentsDir(tree, i)) return true;
    return false;
}

// =====================================================================
// Disposition
// =====================================================================
void Treemap::init(SDL_Renderer* r, SDL_Rect area) {
    m_r = r;
    m_area = area;
    m_tex = SDL_CreateTexture(r, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STATIC, area.w, area.h);
}

void Treemap::destroy() {
    if (m_tex) SDL_DestroyTexture(m_tex);
    m_tex = nullptr;
    m_rects.clear();
    m_index.clear();
    std::vector<uint32_t>().swap(m_pixels);
}

void Treemap::setRoot(Tree& tree, uint32_t root) {
    m_root = root;
    m_rects.clear();
    m_index.clear();
    if (!tree.empty()) {
        LayoutCtx ctx{isUnderContents(tree, root), Cushion{}, kCushionH};
        layoutNode(tree, root, 0.0f, 0.0f, (float)m_area.w, (float)m_area.h, ctx);
    }
    render(tree);
    computeHighlight(tree);
}

void Treemap::setHighlight(const Tree& tree, const std::string& key, bool enabled) {
    if (key == m_hlKey && enabled == m_hlEnabled) return;
    m_hlKey = key;
    m_hlEnabled = enabled;
    computeHighlight(tree);
}

// Précalcule les rectangles à surligner : dessinés en un seul appel à chaque image
void Treemap::computeHighlight(const Tree& tree) {
    m_hl.clear();
    if (!m_hlEnabled) return;
    for (const Rect& r : m_rects) {
        const Node& n = tree.nodes[r.node];
        if (n.isDir || extensionKey(n.name, r.contents) != m_hlKey) continue;
        SDL_Rect px = toPixels(r.x, r.y, r.w, r.h, m_area.x, m_area.y);
        if (px.w > 0 && px.h > 0) m_hl.push_back(px);
    }
}

void Treemap::place(const Tree& tree, uint32_t node, float x, float y, float w, float h, const LayoutCtx& ctx) {
    if (w < kMinSide || h < kMinSide) return; // trop petit : visible via le fond du parent
    LayoutCtx c = ctx;
    c.contents = ctx.contents || isContentsDir(tree, node);
    layoutNode(tree, node, x, y, w, h, c);
}

// Ajoute une « crête » parabolique entre a et b (une dimension)
static inline void addRidge(float a, float b, float h, float& s1, float& s2) {
    const float d = b - a;
    if (d <= 0.0f) return;
    s1 += 4.0f * h * (b + a) / d;
    s2 -= 4.0f * h / d;
}

void Treemap::layoutNode(const Tree& tree, uint32_t node, float x, float y, float w, float h, LayoutCtx ctx) {
    // Chaque rectangle ajoute sa bosse à la surface héritée
    addRidge(x, x + w, ctx.height, ctx.cushion.x1, ctx.cushion.x2);
    addRidge(y, y + h, ctx.height, ctx.cushion.y1, ctx.cushion.y2);

    m_index[node] = (uint32_t)m_rects.size();
    m_rects.push_back({x, y, w, h, ctx.cushion, node, (uint8_t)ctx.contents});

    const Node& n = tree.nodes[node];
    if (!n.isDir || n.childCount == 0 || n.size == 0) return;
    if (w < kMinSplit || h < kMinSplit) return;

    // Marge de 1 px pour faire apparaître le contour du dossier
    if (w >= kInsetMin && h >= kInsetMin) {
        x += 1; y += 1; w -= 2; h -= 2;
    }
    ctx.height *= kCushionF;
    std::vector<uint32_t> items;
    tree.liveChildren(node, items); // ignore les éléments supprimés, triés par taille décroissante
    squarify(tree, items, x, y, w, h, ctx);
}

void squarifyRects(const std::vector<double>& sizes, float x, float y, float w, float h,
                   std::vector<SDL_FRect>& out) {
    out.assign(sizes.size(), SDL_FRect{0, 0, 0, 0});
    double total = 0;
    for (double v : sizes) total += v;
    if (total <= 0 || w <= 0 || h <= 0) return;
    const double scale = (double)w * (double)h / total;

    size_t i = 0;
    const size_t end = sizes.size();
    while (i < end && sizes[i] > 0 && w >= 1.0f && h >= 1.0f) {
        const double side = std::min(w, h), side2 = side * side;
        const double maxArea = sizes[i] * scale;
        size_t j = i;
        double rowArea = 0.0, worstPrev = 1e300;
        while (j < end && sizes[j] > 0) {
            const double a = sizes[j] * scale, sum = rowArea + a;
            const double worst = std::max(side2 * maxArea / (sum * sum), (sum * sum) / (side2 * a));
            if (j > i && worst > worstPrev) break;
            worstPrev = worst;
            rowArea = sum;
            j++;
        }
        const float thick = (float)(rowArea / side);
        float pos = (w >= h) ? y : x;
        for (size_t k = i; k < j; k++) {
            const float len = (float)(sizes[k] * scale / thick);
            out[k] = (w >= h) ? SDL_FRect{x, pos, thick, len} : SDL_FRect{pos, y, len, thick};
            pos += len;
        }
        if (w >= h) { x += thick; w -= thick; }
        else { y += thick; h -= thick; }
        i = j;
    }
}

// Algorithme squarified : les enfants (déjà triés par taille décroissante) sont placés
// par rangées le long du plus petit côté, tant que le pire rapport d'aspect s'améliore.
void Treemap::squarify(const Tree& tree, const std::vector<uint32_t>& items, float x, float y, float w, float h,
                       const LayoutCtx& ctx) {
    double total = 0;
    for (uint32_t k : items) total += (double)tree.nodes[k].size;
    if (total <= 0) return;
    const double scale = (double)w * (double)h / total; // pixels² par octet
    auto area = [&](size_t k) { return (double)tree.nodes[items[k]].size * scale; };

    size_t i = 0;
    const size_t end = items.size();
    while (i < end && area(i) > 0 && w >= 1.0f && h >= 1.0f) {
        const double side = std::min(w, h);
        const double side2 = side * side;
        const double maxArea = area(i); // le plus grand de la rangée

        // Construit la rangée gloutonnement
        size_t j = i;
        double rowArea = 0.0, worstPrev = 1e300;
        while (j < end && area(j) > 0) {
            const double a = area(j);
            const double sum = rowArea + a;
            const double worst = std::max(side2 * maxArea / (sum * sum), (sum * sum) / (side2 * a));
            if (j > i && worst > worstPrev) break;
            worstPrev = worst;
            rowArea = sum;
            j++;
        }

        // Place la rangée [i, j) le long du plus petit côté
        const float thick = (float)(rowArea / side);
        if (w >= h) {
            float cy = y;
            for (size_t k = i; k < j; k++) {
                float ch = (float)(area(k) / thick);
                place(tree, items[k], x, cy, thick, ch, ctx);
                cy += ch;
            }
            x += thick;
            w -= thick;
        } else {
            float cx = x;
            for (size_t k = i; k < j; k++) {
                float cw = (float)(area(k) / thick);
                place(tree, items[k], cx, y, cw, thick, ctx);
                cx += cw;
            }
            y += thick;
            h -= thick;
        }
        i = j;
    }
}

// =====================================================================
// Rendu
// =====================================================================
static inline uint32_t argb(int r, int g, int b) {
    return 0xFF000000u | ((uint32_t)r << 16) | ((uint32_t)g << 8) | (uint32_t)b;
}

// Variation de luminosité stable selon le nom : distingue des fichiers voisins de même type
static SDL_Color varyByName(SDL_Color c, const char* name) {
    uint32_t h = 2166136261u;
    for (const char* p = name; *p; p++) h = (h ^ (uint8_t)*p) * 16777619u;
    const float f = 0.72f + (float)(h % 1000) / 1000.0f * 0.50f; // 0,72 à 1,22
    auto ch = [f](uint8_t v) { int x = (int)(v * f); return (uint8_t)(x > 255 ? 255 : x); };
    return {ch(c.r), ch(c.g), ch(c.b), 255};
}

// Calcule l'image complète (une fois par disposition) puis l'envoie dans la texture
void Treemap::render(const Tree& tree) {
    if (!m_tex) return;
    const int W = m_area.w, H = m_area.h;
    m_pixels.assign((size_t)W * H, argb(kBorder.r, kBorder.g, kBorder.b));
    const uint32_t dirPx = argb(kDirColor.r, kDirColor.g, kDirColor.b);

    for (const Rect& r : m_rects) {
        const Node& n = tree.nodes[r.node];
        SDL_Rect px = toPixels(r.x, r.y, r.w, r.h, 0, 0);
        const int x0 = std::max(px.x, 0), y0 = std::max(px.y, 0);
        const int x1 = std::min(px.x + px.w, W), y1 = std::min(px.y + px.h, H);
        if (x1 <= x0 || y1 <= y0) continue;

        if (n.isDir) {
            // Fond du dossier : les éléments trop petits pour être dessinés s'y fondent
            for (int y = y0; y < y1; y++) std::fill(&m_pixels[(size_t)y * W + x0], &m_pixels[(size_t)y * W + x1], dirPx);
            continue;
        }

        // Couleur de base : celle du jeu pour un contenu Nintendo identifié, sinon par extension
        const std::string ext = fileExtension(n.name);
        const bool nca = r.contents || ext == "nca" || ext == "ncz";
        int game = -1;
        if (nca && m_titles) {
            game = m_titles->gameForNca(n.name);
            // Sur FAT32, un .nca est un dossier contenant des morceaux « 00 », « 01 »…
            if (game < 0 && n.parent != kNoNode) game = m_titles->gameForNca(tree.nodes[n.parent].name);
        }
        SDL_Color c;
        if (game >= 0) {
            c = m_titles->games[game].color;
        } else {
            c = r.contents ? contentsColor() : extensionColor(ext);
            if (nca) c = varyByName(c, n.name);
        }

        // Ombrage coussin : normale de la surface en chaque pixel, éclairage diffus + ambiant
        const Cushion& cu = r.cushion;
        for (int y = y0; y < y1; y++) {
            const float ny = -(2.0f * cu.y2 * (y + 0.5f) + cu.y1);
            uint32_t* row = &m_pixels[(size_t)y * W];
            for (int x = x0; x < x1; x++) {
                const float nx = -(2.0f * cu.x2 * (x + 0.5f) + cu.x1);
                float cosa = (nx * kLx + ny * kLy + kLz) / sqrtf(nx * nx + ny * ny + 1.0f);
                float lum = kAmbient + kDiffuse * (cosa > 0.0f ? cosa : 0.0f);
                int cr = (int)(c.r * lum), cg = (int)(c.g * lum), cb = (int)(c.b * lum);
                row[x] = argb(cr > 255 ? 255 : cr, cg > 255 ? 255 : cg, cb > 255 ? 255 : cb);
            }
        }
    }
    SDL_UpdateTexture(m_tex, nullptr, m_pixels.data(), W * (int)sizeof(uint32_t));
}

const Treemap::Rect* Treemap::rectOf(const Tree& tree, uint32_t node) const {
    // Remonte jusqu'au premier ancêtre qui a un rectangle (les tout petits éléments n'en ont pas)
    for (uint32_t i = node; i != kNoNode; i = tree.nodes[i].parent) {
        auto it = m_index.find(i);
        if (it != m_index.end()) return &m_rects[it->second];
        if (i == m_root) break;
    }
    return nullptr;
}

void Treemap::draw(const Tree& tree, uint32_t selected) {
    if (m_tex) SDL_RenderCopy(m_r, m_tex, nullptr, &m_area);

    // Fichiers de l'extension sélectionnée : voile blanc translucide
    if (!m_hl.empty()) {
        SDL_SetRenderDrawColor(m_r, 255, 255, 255, 150);
        SDL_RenderFillRects(m_r, m_hl.data(), (int)m_hl.size());
    }

    // Surbrillance de la sélection : double contour blanc/noir pour rester visible sur toutes les couleurs
    if (selected == kNoNode) return;
    const Rect* r = rectOf(tree, selected);
    if (!r) return;
    SDL_Rect px = toPixels(r->x, r->y, r->w, r->h, m_area.x, m_area.y);
    SDL_SetRenderDrawColor(m_r, 0, 0, 0, 255);
    SDL_Rect outer{px.x - 1, px.y - 1, px.w + 2, px.h + 2};
    SDL_RenderDrawRect(m_r, &outer);
    SDL_SetRenderDrawColor(m_r, 255, 255, 255, 255);
    SDL_RenderDrawRect(m_r, &px);
    if (px.w > 4 && px.h > 4) {
        SDL_Rect inner{px.x + 1, px.y + 1, px.w - 2, px.h - 2};
        SDL_RenderDrawRect(m_r, &inner);
        SDL_SetRenderDrawColor(m_r, 255, 255, 255, 50);
        SDL_RenderFillRect(m_r, &inner);
    }
}

uint32_t Treemap::hitTest(int sx, int sy) const {
    const float x = (float)(sx - m_area.x), y = (float)(sy - m_area.y);
    if (x < 0 || y < 0 || x >= m_area.w || y >= m_area.h) return kNoNode;
    // Les enfants suivent leurs parents : le dernier rectangle touché est le plus profond
    for (size_t i = m_rects.size(); i > 0; i--) {
        const Rect& r = m_rects[i - 1];
        if (x >= r.x && x < r.x + r.w && y >= r.y && y < r.y + r.h) return r.node;
    }
    return kNoNode;
}
