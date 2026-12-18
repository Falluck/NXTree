// treemap.cpp — Disposition squarified, couleurs par extension, rendu en texture cache
#include "treemap.h"

#include <algorithm>
#include <cctype>
#include <cstring>

static constexpr float kMinSide = 2.0f;   // rectangles plus petits : non dessinés (regroupés dans le parent)
static constexpr float kMinSplit = 4.0f;  // en dessous, un dossier n'est pas subdivisé
static constexpr float kInsetMin = 8.0f;  // au-dessus, un dossier a une marge de 1 px (contour visible)

static constexpr SDL_Color kDirColor{52, 52, 60, 255};    // fond d'un dossier (petits éléments regroupés)
static constexpr SDL_Color kBorder{18, 18, 22, 255};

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

static bool isContentsDir(const Tree& tree, uint32_t node) {
    const Node& n = tree.nodes[node];
    if (!n.isDir || n.parent == kNoNode || strcmp(n.name, "Contents") != 0) return false;
    const Node& p = tree.nodes[n.parent];
    return p.parent == 0 && strcmp(p.name, "Nintendo") == 0;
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
    m_tex = SDL_CreateTexture(r, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_TARGET, area.w, area.h);
    // Si la texture cible n'est pas disponible, on dessinera directement à chaque image.
}

void Treemap::destroy() {
    if (m_tex) SDL_DestroyTexture(m_tex);
    m_tex = nullptr;
    m_rects.clear();
    m_index.clear();
}

void Treemap::setRoot(Tree& tree, uint32_t root) {
    m_root = root;
    m_rects.clear();
    m_index.clear();
    if (!tree.empty()) {
        layoutNode(tree, root, 0.0f, 0.0f, (float)m_area.w, (float)m_area.h, isUnderContents(tree, root));
    }
    render(tree);
}

void Treemap::place(const Tree& tree, uint32_t node, float x, float y, float w, float h, bool contents) {
    if (w < kMinSide || h < kMinSide) return; // trop petit : visible via le fond du parent
    layoutNode(tree, node, x, y, w, h, contents || isContentsDir(tree, node));
}

void Treemap::layoutNode(const Tree& tree, uint32_t node, float x, float y, float w, float h, bool contents) {
    m_index[node] = (uint32_t)m_rects.size();
    m_rects.push_back({x, y, w, h, node, (uint8_t)contents});

    const Node& n = tree.nodes[node];
    if (!n.isDir || n.childCount == 0 || n.size == 0) return;
    if (w < kMinSplit || h < kMinSplit) return;

    // Marge de 1 px pour faire apparaître le contour du dossier
    if (w >= kInsetMin && h >= kInsetMin) {
        x += 1; y += 1; w -= 2; h -= 2;
    }
    squarify(tree, node, x, y, w, h, contents);
}

// Algorithme squarified : les enfants (déjà triés par taille décroissante) sont placés
// par rangées le long du plus petit côté, tant que le pire rapport d'aspect s'améliore.
void Treemap::squarify(const Tree& tree, uint32_t parent, float x, float y, float w, float h, bool contents) {
    const Node& p = tree.nodes[parent];
    const double scale = (double)w * (double)h / (double)p.size; // pixels² par octet
    const uint32_t first = p.firstChild, end = p.firstChild + p.childCount;

    uint32_t i = first;
    while (i < end && tree.nodes[i].size > 0 && w >= 1.0f && h >= 1.0f) {
        const double side = std::min(w, h);
        const double side2 = side * side;
        const double maxArea = (double)tree.nodes[i].size * scale; // le plus grand de la rangée

        // Construit la rangée gloutonnement
        uint32_t j = i;
        double rowArea = 0.0, worstPrev = 1e300;
        while (j < end && tree.nodes[j].size > 0) {
            const double a = (double)tree.nodes[j].size * scale;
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
            for (uint32_t k = i; k < j; k++) {
                float ch = (float)((double)tree.nodes[k].size * scale / thick);
                place(tree, k, x, cy, thick, ch, contents);
                cy += ch;
            }
            x += thick;
            w -= thick;
        } else {
            float cx = x;
            for (uint32_t k = i; k < j; k++) {
                float cw = (float)((double)tree.nodes[k].size * scale / thick);
                place(tree, k, cx, y, cw, thick, contents);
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
static inline SDL_Rect toPixels(float x, float y, float w, float h, int ox, int oy) {
    int x0 = (int)(x + 0.5f), y0 = (int)(y + 0.5f);
    int x1 = (int)(x + w + 0.5f), y1 = (int)(y + h + 0.5f);
    return {ox + x0, oy + y0, x1 - x0, y1 - y0};
}

void Treemap::drawRects(const Tree& tree, int ox, int oy) {
    SDL_SetRenderDrawColor(m_r, kBorder.r, kBorder.g, kBorder.b, 255);
    SDL_Rect all{ox, oy, m_area.w, m_area.h};
    SDL_RenderFillRect(m_r, &all);

    for (const Rect& r : m_rects) {
        const Node& n = tree.nodes[r.node];
        SDL_Rect px = toPixels(r.x, r.y, r.w, r.h, ox, oy);
        if (px.w <= 0 || px.h <= 0) continue;

        if (n.isDir) {
            // Fond du dossier : les éléments trop petits pour être dessinés s'y fondent
            SDL_SetRenderDrawColor(m_r, kDirColor.r, kDirColor.g, kDirColor.b, 255);
            SDL_RenderFillRect(m_r, &px);
            continue;
        }

        SDL_Color c = r.contents ? contentsColor() : extensionColor(fileExtension(n.name));
        // Bordure fine : fond sombre puis intérieur réduit de 1 px à droite et en bas
        SDL_SetRenderDrawColor(m_r, kBorder.r, kBorder.g, kBorder.b, 255);
        SDL_RenderFillRect(m_r, &px);
        if (px.w > 2 && px.h > 2) {
            SDL_Rect in{px.x, px.y, px.w - 1, px.h - 1};
            SDL_SetRenderDrawColor(m_r, c.r, c.g, c.b, 255);
            SDL_RenderFillRect(m_r, &in);
        }
    }
}

void Treemap::render(const Tree& tree) {
    if (!m_tex) return;
    SDL_SetRenderTarget(m_r, m_tex);
    drawRects(tree, 0, 0);
    SDL_SetRenderTarget(m_r, nullptr);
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
    else drawRects(tree, m_area.x, m_area.y);

    // Surbrillance de la sélection : double contour blanc/noir pour rester visible sur toutes les couleurs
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
