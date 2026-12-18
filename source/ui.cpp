// ui.cpp — Rendu de l'interface
#include "ui.h"

#include <cstdio>

#include "font.h"

static constexpr int kHeaderH = 64;
static constexpr int kFooterH = 40;

void UI::fill(int x, int y, int w, int h, SDL_Color c) {
    SDL_SetRenderDrawColor(m_r, c.r, c.g, c.b, c.a);
    SDL_Rect rc{x, y, w, h};
    SDL_RenderFillRect(m_r, &rc);
}

// Barre du haut : nom de l'app, volume, espace utilisé/libre/total + jauge
void UI::drawHeader(Tree* tree) {
    fill(0, 0, kScreenW, kHeaderH, colors::panel);
    g_font.draw("NXTree", 20, 14, 30, colors::text);
    g_font.draw("sdmc:/", 150, 22, 20, colors::dim);

    if (tree && tree->totalSpace > 0) {
        uint64_t used = tree->totalSpace - tree->freeSpace;
        char buf[160];
        snprintf(buf, sizeof(buf), "Utilisé %s  ·  Libre %s  ·  Total %s", formatSize(used).c_str(),
                 formatSize(tree->freeSpace).c_str(), formatSize(tree->totalSpace).c_str());
        g_font.draw(buf, kScreenW - 20, 8, 20, colors::text, 2);

        // Jauge de remplissage
        const int gx = kScreenW - 420, gy = 40, gw = 400, gh = 12;
        fill(gx, gy, gw, gh, {60, 60, 70, 255});
        int uw = (int)((double)used / (double)tree->totalSpace * gw);
        double ratio = (double)used / (double)tree->totalSpace;
        fill(gx, gy, uw, gh, ratio > 0.9 ? colors::error : colors::accent);
    }

    if (m_applet)
        g_font.draw("Mode applet : mémoire limitée (lancez via un jeu en maintenant R)", 270, 38, 16,
                    colors::warning);
}

void UI::drawFooter(const char* hint) {
    fill(0, kScreenH - kFooterH, kScreenW, kFooterH, colors::panel);
    g_font.draw(hint, 20, kScreenH - kFooterH + 9, 18, colors::dim, 0, kScreenW - 40);
}

void UI::drawScanProgress(Scanner& sc) {
    drawHeader(nullptr);

    const int cx = kScreenW / 2;
    bool finalizing = sc.state() == ScanState::Finalizing;
    g_font.draw(finalizing ? "Finalisation…" : "Analyse de la carte SD…", cx, 200, 36, colors::text, 1);

    char buf[256];
    snprintf(buf, sizeof(buf), "%s fichiers  ·  %s dossiers  ·  %s", formatCount(sc.files()).c_str(),
             formatCount(sc.dirs()).c_str(), formatSize(sc.bytes()).c_str());
    g_font.draw(buf, cx, 280, 24, colors::text, 1);

    // Barre d'activité animée (le total n'est pas connu à l'avance)
    const int bw = 700, bh = 10, bx = cx - bw / 2, by = 340;
    fill(bx, by, bw, bh, {60, 60, 70, 255});
    int t = (int)(sc.elapsedSeconds() * 400) % (bw + 160);
    int sx = bx + t - 160, ex = sx + 160;
    if (sx < bx) sx = bx;
    if (ex > bx + bw) ex = bx + bw;
    if (ex > sx) fill(sx, by, ex - sx, bh, colors::accent);

    snprintf(buf, sizeof(buf), "Durée : %.1f s   ·   Erreurs : %u", sc.elapsedSeconds(), sc.errors());
    g_font.draw(buf, cx, 380, 20, colors::dim, 1);

    g_font.draw(sc.currentPath(), cx, 430, 18, colors::dim, 1, kScreenW - 80);

    drawFooter("B : annuler le scan    + : quitter");
}

void UI::drawTopList(Tree& tree, Scanner& sc) {
    drawHeader(&tree);
    if (tree.empty()) return;

    Node& root = tree.root();
    int y = kHeaderH + 14;

    char buf[256];
    snprintf(buf, sizeof(buf),
             "Scan terminé en %.1f s  ·  %s fichiers  ·  %s dossiers  ·  %s (alloué %s)  ·  %u erreur(s)",
             sc.elapsedSeconds(), formatCount(root.files).c_str(), formatCount(root.dirs).c_str(),
             formatSize(root.size).c_str(), formatSize(root.alloc).c_str(), tree.errors);
    g_font.draw(buf, 20, y, 20, colors::text, 0, kScreenW - 40);
    y += 40;

    // En-têtes de colonnes
    const int xName = 20, xPct = 560, xSize = 820, xAlloc = 960, xFiles = 1090, xDirs = 1260;
    g_font.draw("Nom", xName, y, 18, colors::dim);
    g_font.draw("% racine", xPct, y, 18, colors::dim);
    g_font.draw("Taille", xSize, y, 18, colors::dim, 2);
    g_font.draw("Allouée", xAlloc, y, 18, colors::dim, 2);
    g_font.draw("Fichiers", xFiles, y, 18, colors::dim, 2);
    g_font.draw("Dossiers", xDirs, y, 18, colors::dim, 2);
    y += 28;

    // Top 20 des enfants de la racine (déjà triés par taille décroissante)
    const uint32_t n = root.childCount < 20 ? root.childCount : 20;
    const int rowH = 27;
    for (uint32_t i = 0; i < n; i++) {
        const Node& c = tree.nodes[root.firstChild + i];
        if (i % 2) fill(10, y - 2, kScreenW - 20, rowH, {32, 32, 38, 255});

        std::string name = c.isDir ? std::string("[") + c.name + "]" : std::string(c.name);
        g_font.draw(name, xName, y, 18, c.error ? colors::error : colors::text, 0, xPct - xName - 20);

        double pct = root.size ? (double)c.size * 100.0 / (double)root.size : 0.0;
        fill(xPct, y + 5, 120, 12, {60, 60, 70, 255});
        fill(xPct, y + 5, (int)(pct * 1.2), 12, colors::accent);
        snprintf(buf, sizeof(buf), "%.1f %%", pct);
        g_font.draw(buf, xPct + 130, y, 18, colors::text);

        g_font.draw(formatSize(c.size), xSize, y, 18, colors::text, 2);
        g_font.draw(formatSize(c.alloc), xAlloc, y, 18, colors::dim, 2);
        if (c.isDir) {
            g_font.draw(formatCount(c.files), xFiles, y, 18, colors::text, 2);
            g_font.draw(formatCount(c.dirs), xDirs, y, 18, colors::text, 2);
        }
        y += rowH;
    }

    drawFooter("X : relancer le scan    + : quitter");
}

void UI::drawMessage(const char* title, const char* detail, SDL_Color color) {
    drawHeader(nullptr);
    g_font.draw(title, kScreenW / 2, 280, 32, color, 1);
    if (detail && *detail) g_font.draw(detail, kScreenW / 2, 340, 20, colors::dim, 1, kScreenW - 80);
    drawFooter("X : relancer le scan    + : quitter");
}
