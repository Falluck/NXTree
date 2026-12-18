// main.cpp — NXTree: entry point, service initialization and main loop.
#include <switch.h>
#include <SDL2/SDL.h>
#include <cstdio>

#include "config.h"
#include "font.h"
#include "i18n.h"
#include "scanner.h"
#include "titles.h"
#include "tree.h"
#include "ui.h"

// Shows a fatal error through the libnx text console (without SDL),
// then waits for the user to press + to exit.
static void showFatalError(const char* what, Result rc) {
    consoleInit(nullptr);
    PadState pad;
    padInitializeDefault(&pad);
    printf("\n  %s\n\n", tr(Str::FATAL_TITLE));
    printf("  %s\n", what);
    printf("  Result 0x%08X (module %u, description %u)\n", rc, R_MODULE(rc), R_DESCRIPTION(rc));
    if (SDL_GetError() && *SDL_GetError()) printf("  SDL : %s\n", SDL_GetError());
    printf("\n  %s\n", tr(Str::FATAL_PRESS));
    while (appletMainLoop()) {
        padUpdate(&pad);
        if (padGetButtonsDown(&pad) & HidNpadButton_Plus) break;
        consoleUpdate(nullptr);
    }
    consoleExit(nullptr);
}

int main(int argc, char** argv) {
    // --- Configuration (NXTree.ini next to the .nro) and language ---
    configInit(argc, argv);
    i18nSetLang(resolveLanguage(config().language)); // refined once the font is loaded

    // --- Input: controller (handheld mode or Joy-Con/Pro Controller #1) ---
    padConfigureInput(1, HidNpadStyleSet_NpadStandard);
    PadState pad;
    padInitializeDefault(&pad);
    hidInitializeTouchScreen();

    // --- SDL2 (video only: input goes through libnx) ---
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        showFatalError(tr(Str::FATAL_SDL_INIT), MAKERESULT(Module_HomebrewAbi, 10));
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
        showFatalError(tr(Str::FATAL_WINDOW), MAKERESULT(Module_HomebrewAbi, 11));
        return 1;
    }
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);

    // --- System font (pl service) ---
    Result rc = g_font.init(renderer);
    if (R_FAILED(rc)) {
        g_font.exit();
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        showFatalError(tr(Str::FATAL_FONT), rc);
        return 1;
    }

    applyLanguageSetting(); // checks that the font covers the selected language

    // Launch mode: applet (Album) = little RAM available
    AppletType at = appletGetAppletType();
    bool appletMode = (at != AppletType_Application && at != AppletType_SystemApplication);

    UI ui;
    ui.init(renderer, appletMode);

    // Installed games: loaded in parallel with the scan
    Titles titles;
    titles.start();
    ui.setTitles(&titles);
    TitlesState prevTitles = titles.state();

    Tree tree;
    Scanner scanner;
    scanner.start(&tree); // the scan starts right away
    ScanState prevState = scanner.state();

    // --- Main loop ---
    while (appletMainLoop()) {
        padUpdate(&pad);
        u64 down = padGetButtonsDown(&pad);
        u64 held = padGetButtons(&pad);
        if (down & HidNpadButton_Plus) break;
        // Warning window open: it consumes the input (the scan keeps running behind it)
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
                ui.drawMessage(tr(Str::SCAN_CANCELLED), "", colors::warning);
                break;
            case ScanState::Error: {
                char buf[160];
                Result r = scanner.lastResult();
                snprintf(buf, sizeof(buf), tr(Str::RESULT_CODE), r,
                         R_MODULE(r), R_DESCRIPTION(r));
                ui.drawMessage(tr(Str::SD_OPEN_FAIL), buf, colors::error);
                break;
            }
            case ScanState::Idle:
                break;
        }

        if (st == ScanState::Done) ui.drawModal(tree);
        ui.drawNotice();
        SDL_RenderPresent(renderer);
    }

    // Cleanly stops the running scan before freeing anything
    scanner.cancel();
    scanner.join();
    tree.clear();

    // --- Cleanup ---
    ui.exit();
    titles.exit(); // frees the icons before the renderer is destroyed
    g_font.exit();
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
