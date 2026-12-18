// main.cpp — NXTree : point d'entrée, initialisation des services et boucle principale.
// Étape 1 : squelette (SDL2 + police système, écran avec « NXTree », + pour quitter).
#include <switch.h>
#include <SDL2/SDL.h>
#include <cstdio>

#include "font.h"

static constexpr int kScreenW = 1280;
static constexpr int kScreenH = 720;

// Affiche une erreur fatale via la console texte de libnx (sans SDL),
// puis attend que l'utilisateur appuie sur + pour quitter.
static void showFatalError(const char* what, Result rc) {
    consoleInit(nullptr);
    PadState pad;
    padInitializeDefault(&pad);
    printf("\n  NXTree - erreur fatale\n\n");
    printf("  %s\n", what);
    printf("  Code Result : 0x%08X (module %u, description %u)\n",
           rc, R_MODULE(rc), R_DESCRIPTION(rc));
    if (SDL_GetError() && *SDL_GetError()) printf("  SDL : %s\n", SDL_GetError());
    printf("\n  Appuyez sur + pour quitter.\n");
    while (appletMainLoop()) {
        padUpdate(&pad);
        if (padGetButtonsDown(&pad) & HidNpadButton_Plus) break;
        consoleUpdate(nullptr);
    }
    consoleExit(nullptr);
}

int main(int argc, char** argv) {
    // --- Entrées : manette (mode portable ou Joy-Con/Pro Controller n°1) ---
    padConfigureInput(1, HidNpadStyleSet_NpadStandard);
    PadState pad;
    padInitializeDefault(&pad);

    // --- SDL2 (vidéo uniquement : les entrées passent par libnx) ---
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        showFatalError("Echec de SDL_Init.", MAKERESULT(Module_HomebrewAbi, 10));
        return 1;
    }

    SDL_Window* window = SDL_CreateWindow("NXTree", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                          kScreenW, kScreenH, SDL_WINDOW_SHOWN);
    SDL_Renderer* renderer = window ? SDL_CreateRenderer(window, -1,
                                          SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC)
                                    : nullptr;
    if (!renderer) {
        if (window) SDL_DestroyWindow(window);
        SDL_Quit();
        showFatalError("Impossible de creer la fenetre ou le rendu SDL.", MAKERESULT(Module_HomebrewAbi, 11));
        return 1;
    }
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);

    // --- Police système (service pl) ---
    Result rc = g_font.init(renderer);
    if (R_FAILED(rc)) {
        g_font.exit();
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        showFatalError("Impossible de charger la police systeme (service pl).", rc);
        return 1;
    }

    // Mode de lancement : applet (Album) = peu de RAM disponible
    AppletType at = appletGetAppletType();
    bool appletMode = (at != AppletType_Application && at != AppletType_SystemApplication);

    const SDL_Color white{255, 255, 255, 255};
    const SDL_Color grey{160, 160, 170, 255};
    const SDL_Color orange{255, 170, 60, 255};

    // --- Boucle principale ---
    while (appletMainLoop()) {
        padUpdate(&pad);
        u64 down = padGetButtonsDown(&pad);
        if (down & HidNpadButton_Plus) break;

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        g_font.draw("NXTree", kScreenW / 2, 280, 64, white, 1);
        g_font.draw("Analyseur d'espace disque — étape 1 : squelette", kScreenW / 2, 380, 26, grey, 1);
        if (appletMode)
            g_font.draw("Mode applet détecté : lancez NXTree en maintenant R sur un jeu pour plus de mémoire.",
                        kScreenW / 2, 440, 22, orange, 1);
        g_font.draw("Appuyez sur + pour quitter", kScreenW / 2, 660, 22, grey, 1);

        SDL_RenderPresent(renderer);
    }

    // --- Nettoyage ---
    g_font.exit();
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
