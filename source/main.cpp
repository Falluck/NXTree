// main.cpp — NXTree : point d'entrée, initialisation des services et boucle principale.
#include <switch.h>
#include <SDL2/SDL.h>
#include <cstdio>

#include "font.h"
#include "scanner.h"
#include "titles.h"
#include "tree.h"
#include "ui.h"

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
    hidInitializeTouchScreen();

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

    UI ui;
    ui.init(renderer, appletMode);

    // Jeux installés : chargés en parallèle du scan
    Titles titles;
    titles.start();
    ui.setTitles(&titles);
    TitlesState prevTitles = titles.state();

    Tree tree;
    Scanner scanner;
    scanner.start(&tree); // le scan démarre dès le lancement
    ScanState prevState = scanner.state();

    // --- Boucle principale ---
    while (appletMainLoop()) {
        padUpdate(&pad);
        u64 down = padGetButtonsDown(&pad);
        u64 held = padGetButtons(&pad);
        if (down & HidNpadButton_Plus) break;
        // Fenêtre d'avertissement ouverte : elle consomme les entrées (le scan continue derrière)
        const bool blocked = ui.handleNotice(down);
        if (blocked) down = held = 0;

        ScanState st = scanner.state();
        if (st == ScanState::Done && prevState != ScanState::Done) ui.onScanDone(tree);
        prevState = st;

        TitlesState ts = titles.state();
        if (ts == TitlesState::Done && prevTitles != TitlesState::Done) ui.onTitlesReady(tree, st == ScanState::Done);
        prevTitles = ts;

        if (scanner.running()) {
            if (down & HidNpadButton_B) scanner.cancel();
        } else if ((down & HidNpadButton_X) && !ui.busy()) {
            scanner.start(&tree);
            st = prevState = scanner.state();
        } else if (st == ScanState::Done && !blocked) {
            HidTouchScreenState touch{};
            hidGetTouchScreenStates(&touch, 1);
            ui.handleInput(tree, down, held, padGetStickPos(&pad, 1), touch);
        }

        SDL_SetRenderDrawColor(renderer, colors::bg.r, colors::bg.g, colors::bg.b, 255);
        SDL_RenderClear(renderer);

        switch (st) {
            case ScanState::Scanning:
            case ScanState::Finalizing:
                ui.drawScanProgress(scanner);
                break;
            case ScanState::Done:
                ui.drawBrowser(tree, scanner);
                break;
            case ScanState::Cancelled:
                ui.drawMessage("Scan annulé", "", colors::warning);
                break;
            case ScanState::Error: {
                char buf[96];
                Result r = scanner.lastResult();
                snprintf(buf, sizeof(buf), "Code Result : 0x%08X (module %u, description %u)", r,
                         R_MODULE(r), R_DESCRIPTION(r));
                ui.drawMessage("Impossible d'ouvrir la carte SD", buf, colors::error);
                break;
            }
            case ScanState::Idle:
                break;
        }

        if (st == ScanState::Done) ui.drawModal(tree);
        ui.drawNotice();
        SDL_RenderPresent(renderer);
    }

    // Arrêt propre du scan en cours avant de libérer quoi que ce soit
    scanner.cancel();
    scanner.join();
    tree.clear();

    // --- Nettoyage ---
    ui.exit();
    titles.exit(); // libère les icônes avant la destruction du rendu
    g_font.exit();
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
