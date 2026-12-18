// treemap.h — Treemap « squarified » (Bruls, Huizing, van Wijk) et couleurs par extension
#pragma once

#include <SDL2/SDL.h>

#include <string>
#include <unordered_map>
#include <vector>

#include "tree.h"

// Extension d'un nom de fichier en minuscules, sans le point ("" si aucune).
std::string fileExtension(const char* name);
// Couleur associée à une extension (palette fixe, puis couleur dérivée d'un hachage).
SDL_Color extensionColor(const std::string& ext);
// Couleur des fichiers situés dans /Nintendo/Contents (jeux installés sur la SD).
SDL_Color contentsColor();
// Vrai si le nœud est /Nintendo/Contents ou l'un de ses descendants.
bool isUnderContents(const Tree& tree, uint32_t node);

class Treemap {
public:
    // Zone d'affichage à l'écran.
    void init(SDL_Renderer* r, SDL_Rect area);
    void destroy();

    // Calcule la disposition pour le sous-arbre `root` et la dessine dans la texture cache.
    void setRoot(Tree& tree, uint32_t root);
    uint32_t root() const { return m_root; }

    // Dessine la texture puis la surbrillance du nœud sélectionné.
    void draw(const Tree& tree, uint32_t selected);

    // Nœud le plus profond sous le point (coordonnées écran), ou kNoNode.
    uint32_t hitTest(int x, int y) const;

    const SDL_Rect& area() const { return m_area; }

private:
    struct Rect {
        float x, y, w, h;   // relatif à la zone
        uint32_t node;
        uint8_t contents;   // dans /Nintendo/Contents
    };

    void layoutNode(const Tree& tree, uint32_t node, float x, float y, float w, float h, bool contents);
    void squarify(const Tree& tree, uint32_t parent, float x, float y, float w, float h, bool contents);
    void place(const Tree& tree, uint32_t node, float x, float y, float w, float h, bool contents);
    void render(const Tree& tree);
    void drawRects(const Tree& tree, int ox, int oy);
    const Rect* rectOf(const Tree& tree, uint32_t node) const;

    SDL_Renderer* m_r = nullptr;
    SDL_Rect m_area{};
    SDL_Texture* m_tex = nullptr;
    uint32_t m_root = 0;
    std::vector<Rect> m_rects;                       // parents avant enfants (ordre de dessin)
    std::unordered_map<uint32_t, uint32_t> m_index;  // nœud -> index dans m_rects
};
