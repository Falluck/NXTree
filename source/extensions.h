// extensions.h — Statistiques par extension de fichier (onglet « Extensions »)
#pragma once

#include <SDL2/SDL.h>

#include <string>
#include <vector>

#include "tree.h"

// Clé spéciale regroupant les fichiers de Nintendo/Contents (même couleur que dans la treemap)
extern const char* const kContentsKey;

struct ExtStat {
    std::string key;    // extension en minuscules, "" (aucune) ou kContentsKey
    std::string label;  // texte affiché (dans la langue courante au moment du calcul)
    SDL_Color color;    // couleur utilisée dans la treemap
    uint64_t size = 0;
    uint64_t alloc = 0;
    uint32_t files = 0;
};

// Clé d'extension d'un fichier, en tenant compte de Nintendo/Contents.
std::string extensionKey(const char* name, bool underContents);

// Parcourt tout l'arbre et retourne les extensions triées par taille décroissante.
std::vector<ExtStat> computeExtensions(const Tree& tree);
