// ui.h — Rendu de l'interface (écrans de scan et de résultats)
#pragma once

#include <SDL2/SDL.h>

#include "scanner.h"
#include "tree.h"

static constexpr int kScreenW = 1280;
static constexpr int kScreenH = 720;

// Palette de l'interface
namespace colors {
static constexpr SDL_Color bg       {24, 24, 28, 255};
static constexpr SDL_Color panel    {36, 36, 42, 255};
static constexpr SDL_Color text     {235, 235, 240, 255};
static constexpr SDL_Color dim      {150, 150, 160, 255};
static constexpr SDL_Color accent   {70, 140, 230, 255};
static constexpr SDL_Color warning  {255, 170, 60, 255};
static constexpr SDL_Color error    {235, 80, 80, 255};
}

class UI {
public:
    void init(SDL_Renderer* r, bool appletMode) { m_r = r; m_applet = appletMode; }

    // Écran pendant le scan (progression, compteurs, chemin en cours)
    void drawScanProgress(Scanner& sc);
    // Écran de résultats : top 20 des éléments de la racine (étape 2)
    void drawTopList(Tree& tree, Scanner& sc);
    // Écran d'erreur ou d'annulation
    void drawMessage(const char* title, const char* detail, SDL_Color color);

private:
    void fill(int x, int y, int w, int h, SDL_Color c);
    void drawHeader(Tree* tree);
    void drawFooter(const char* hint);

    SDL_Renderer* m_r = nullptr;
    bool m_applet = false;
};
