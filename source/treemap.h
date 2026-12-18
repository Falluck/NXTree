// treemap.h — Treemap « squarified » (Bruls, Huizing, van Wijk) et couleurs par extension
#pragma once

#include <SDL2/SDL.h>

#include <string>
#include <unordered_map>
#include <vector>

#include "tree.h"

class Titles;

// Extension d'un nom de fichier en minuscules, sans le point ("" si aucune).
std::string fileExtension(const char* name);
// Couleur associée à une extension (palette fixe, puis couleur dérivée d'un hachage).
SDL_Color extensionColor(const std::string& ext);
// Couleur des fichiers situés dans un dossier Nintendo/Contents (jeux installés sur la SD).
SDL_Color contentsColor();
// Vrai si le nœud est un dossier Nintendo/Contents (racine ou emuMMC) ou l'un de ses descendants.
bool isUnderContents(const Tree& tree, uint32_t node);

// Disposition squarified générique : `sizes` triées par ordre décroissant ; `out` reçoit un
// rectangle par taille (largeur nulle si l'élément est trop petit pour être placé).
void squarifyRects(const std::vector<double>& sizes, float x, float y, float w, float h,
                   std::vector<SDL_FRect>& out);

class Treemap {
public:
    // Jeux installés : permet de colorer les .nca par jeu (facultatif).
    void setTitles(const Titles* titles) { m_titles = titles; }

    // Zone d'affichage à l'écran.
    void init(SDL_Renderer* r, SDL_Rect area);
    void destroy();

    // Calcule la disposition pour le sous-arbre `root` et la dessine dans la texture cache.
    void setRoot(Tree& tree, uint32_t root);
    uint32_t root() const { return m_root; }

    // Dessine la texture puis la surbrillance du nœud sélectionné (kNoNode : aucune).
    void draw(const Tree& tree, uint32_t selected);

    // Surligne tous les fichiers d'une extension (clé de extensions.h) ; "" pour désactiver.
    void setHighlight(const Tree& tree, const std::string& key, bool enabled);

    // Nœud le plus profond sous le point (coordonnées écran), ou kNoNode.
    uint32_t hitTest(int x, int y) const;

    const SDL_Rect& area() const { return m_area; }

private:
    // Coefficients de la surface « coussin » (van Wijk & van de Wetering) :
    // z(x, y) = x2·x² + x1·x + y2·y² + y1·y, accumulés à chaque niveau d'imbrication.
    struct Cushion {
        float x1 = 0, x2 = 0, y1 = 0, y2 = 0;
    };

    struct Rect {
        float x, y, w, h;   // relatif à la zone
        Cushion cushion;
        uint32_t node;
        uint8_t contents;   // dans /Nintendo/Contents
    };

    // Paramètres communs de la disposition récursive
    struct LayoutCtx {
        bool contents;   // sous /Nintendo/Contents
        Cushion cushion; // surface héritée du parent
        float height;    // hauteur de la bosse à ce niveau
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
    std::vector<SDL_Rect> m_hl;     // rectangles écran des fichiers surlignés

    std::vector<uint32_t> m_pixels; // image de la treemap (ARGB8888), envoyée dans m_tex

    const Titles* m_titles = nullptr;
    SDL_Renderer* m_r = nullptr;
    SDL_Rect m_area{};
    SDL_Texture* m_tex = nullptr;
    uint32_t m_root = 0;
    std::vector<Rect> m_rects;                       // parents avant enfants (ordre de dessin)
    std::unordered_map<uint32_t, uint32_t> m_index;  // nœud -> index dans m_rects
};
