// treemap.h — "Squarified" treemap (Bruls, Huizing, van Wijk) and colors per extension
#pragma once

#include <SDL2/SDL.h>

#include <string>
#include <unordered_map>
#include <vector>

#include "tree.h"

class Titles;

// Extension of a file name in lowercase, without the dot ("" if none).
std::string fileExtension(const char* name);
// Color associated with an extension (fixed palette, then a color derived from a hash).
SDL_Color extensionColor(const std::string& ext);
// Color of the files located in a Nintendo/Contents folder (games installed on the SD card).
SDL_Color contentsColor();
// True if the node is a Nintendo/Contents folder (root or emuMMC) or one of its descendants.
bool isUnderContents(const Tree& tree, uint32_t node);

// Generic squarified layout: `sizes` sorted in decreasing order; `out` receives one
// rectangle per size (zero width if the item is too small to be placed).
void squarifyRects(const std::vector<double>& sizes, float x, float y, float w, float h,
                   std::vector<SDL_FRect>& out);

class Treemap {
public:
    // Installed games: allows .nca files to be colored per game (optional).
    void setTitles(const Titles* titles) { m_titles = titles; }

    // Display area on screen.
    void init(SDL_Renderer* r, SDL_Rect area);
    void destroy();

    // Computes the layout for the `root` subtree and draws it into the cached texture.
    void setRoot(Tree& tree, uint32_t root);
    uint32_t root() const { return m_root; }

    // Draws the texture then the highlight of the selected node (kNoNode: none).
    void draw(const Tree& tree, uint32_t selected);

    // Highlights all files of an extension (key from extensions.h); "" to disable.
    void setHighlight(const Tree& tree, const std::string& key, bool enabled);

    // Deepest node under the point (screen coordinates), or kNoNode.
    uint32_t hitTest(int x, int y) const;

    const SDL_Rect& area() const { return m_area; }

private:
    // Coefficients of the "cushion" surface (van Wijk & van de Wetering):
    // z(x, y) = x2·x² + x1·x + y2·y² + y1·y, accumulated at each nesting level.
    struct Cushion {
        float x1 = 0, x2 = 0, y1 = 0, y2 = 0;
    };

    struct Rect {
        float x, y, w, h;   // relative to the area
        Cushion cushion;
        uint32_t node;
        uint8_t contents;   // in /Nintendo/Contents
    };

    // Common parameters of the recursive layout
    struct LayoutCtx {
        bool contents;   // under /Nintendo/Contents
        Cushion cushion; // surface inherited from the parent
        float height;    // bump height at this level
    };

    void layoutNode(const Tree& tree, uint32_t node, float x, float y, float w, float h, LayoutCtx ctx);
    void squarify(const Tree& tree, const std::vector<uint32_t>& items, float x, float y, float w, float h,
                  const LayoutCtx& ctx);
    void place(const Tree& tree, uint32_t node, float x, float y, float w, float h, const LayoutCtx& ctx);
    void render(const Tree& tree);
    const Rect* rectOf(const Tree& tree, uint32_t node) const;

    void computeHighlight(const Tree& tree);

    std::string m_hlKey;
    bool m_hlEnabled = false;
    std::vector<SDL_Rect> m_hl;     // screen rectangles of the highlighted files

    std::vector<uint32_t> m_pixels; // treemap image (ARGB8888), uploaded to m_tex

    const Titles* m_titles = nullptr;
    SDL_Renderer* m_r = nullptr;
    SDL_Rect m_area{};
    SDL_Texture* m_tex = nullptr;
    uint32_t m_root = 0;
    std::vector<Rect> m_rects;                       // parents before children (drawing order)
    std::unordered_map<uint32_t, uint32_t> m_index;  // node -> index in m_rects
};
