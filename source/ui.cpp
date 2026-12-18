// ui.cpp — Rendu de l'interface et navigation dans l'arborescence
#include "ui.h"

#include <cstdio>

#include "font.h"

// --- Disposition générale (1280x720) ---
static constexpr int kHeaderH = 64;
static constexpr int kFooterH = 40;
static constexpr int kLeftW = 600;                       // panneau arborescence (≈47 %)
static constexpr int kRightX = kLeftW + 4;               // panneau de droite
static constexpr int kColHeaderH = 26;
static constexpr int kRowsY = kHeaderH + kColHeaderH + 2;
static constexpr int kRowH = 24;
static constexpr int kRowFont = 15;
static constexpr int kIndent = 14;

// Colonnes du panneau gauche (bord droit pour les colonnes alignées à droite)
static constexpr int kColName = 8;
static constexpr int kColNameEnd = 238;
static constexpr int kColBar = 244;
static constexpr int kColBarW = 40;
static constexpr int kColPctR = 342;
static constexpr int kColSizeR = 418;
static constexpr int kColAllocR = 492;
static constexpr int kColFilesR = 546;
static constexpr int kColDirsR = 588;

// Touches de navigation soumises à la répétition automatique
static constexpr u64 kNavUp = HidNpadButton_Up | HidNpadButton_StickLUp;
static constexpr u64 kNavDown = HidNpadButton_Down | HidNpadButton_StickLDown;
static constexpr u64 kNavLeft = HidNpadButton_Left | HidNpadButton_StickLLeft;
static constexpr u64 kNavRight = HidNpadButton_Right | HidNpadButton_StickLRight;
static constexpr u64 kRepeatMask = kNavUp | kNavDown | HidNpadButton_ZL | HidNpadButton_ZR;

// Pourcentage avec virgule décimale (« 45,3 % »)
static std::string formatPct(double pct) {
    char buf[24];
    snprintf(buf, sizeof(buf), "%.1f %%", pct);
    for (char* c = buf; *c; c++) if (*c == '.') *c = ',';
    return buf;
}

// =====================================================================
// Répétition des touches
// =====================================================================
u64 KeyRepeat::update(u64 down, u64 held, u64 mask) {
    u64 d = down & mask;
    if (d) {
        m_key = d;
        m_frames = 0;
        return d;
    }
    if (m_key && (held & m_key)) {
        m_frames++;
        // 18 images (~300 ms) avant la première répétition, puis toutes les 3 images
        if (m_frames >= 18 && (m_frames - 18) % 3 == 0) return held & m_key;
        return 0;
    }
    m_key = 0;
    return 0;
}

// =====================================================================
// Arborescence : construction des lignes visibles et sélection
// =====================================================================
void UI::onScanDone(Tree& tree) {
    m_expanded.assign(tree.nodes.size(), 0);
    if (!tree.empty()) m_expanded[0] = 1; // racine dépliée par défaut
    m_sel = 0;
    m_scroll = 0;
    rebuildRows(tree);
}

void UI::rebuildRows(Tree& tree) {
    uint32_t keep = selectedNode();
    m_rows.clear();
    if (tree.empty()) return;

    // Parcours en profondeur itératif des dossiers dépliés
    std::vector<Row> stack;
    stack.push_back({0, 0});
    while (!stack.empty()) {
        Row r = stack.back();
        stack.pop_back();
        m_rows.push_back(r);
        const Node& n = tree.nodes[r.node];
        if (n.isDir && n.childCount && m_expanded[r.node]) {
            // Empilés à l'envers pour conserver l'ordre (plus gros en premier)
            for (uint32_t i = n.childCount; i > 0; i--)
                stack.push_back({n.firstChild + i - 1, (uint16_t)(r.depth + 1)});
        }
    }

    // Conserve la sélection sur le même nœud si possible
    m_sel = 0;
    for (size_t i = 0; i < m_rows.size(); i++)
        if (m_rows[i].node == keep) { m_sel = (int)i; break; }
    ensureVisible();
}

void UI::selectNode(Tree& tree, uint32_t node) {
    // Déplie les ancêtres pour que le nœud soit visible
    for (uint32_t p = tree.nodes[node].parent; p != kNoNode; p = tree.nodes[p].parent) m_expanded[p] = 1;
    rebuildRows(tree);
    for (size_t i = 0; i < m_rows.size(); i++)
        if (m_rows[i].node == node) { m_sel = (int)i; break; }
    ensureVisible();
}

int UI::visibleRows() const {
    return (kScreenH - kFooterH - kRowsY) / kRowH;
}

void UI::moveSelection(int delta) {
    if (m_rows.empty()) return;
    m_sel += delta;
    if (m_sel < 0) m_sel = 0;
    if (m_sel >= (int)m_rows.size()) m_sel = (int)m_rows.size() - 1;
    ensureVisible();
}

void UI::ensureVisible() {
    int vis = visibleRows();
    if (m_sel < m_scroll) m_scroll = m_sel;
    if (m_sel >= m_scroll + vis) m_scroll = m_sel - vis + 1;
    int maxScroll = (int)m_rows.size() - vis;
    if (maxScroll < 0) maxScroll = 0;
    if (m_scroll > maxScroll) m_scroll = maxScroll;
    if (m_scroll < 0) m_scroll = 0;
}

void UI::handleInput(Tree& tree, u64 down, u64 held) {
    if (m_rows.empty()) return;

    u64 nav = m_repeat.update(down, held, kRepeatMask);
    const int page = visibleRows() - 1;
    if (nav & kNavUp) moveSelection(-1);
    if (nav & kNavDown) moveSelection(+1);
    if (nav & HidNpadButton_ZL) moveSelection(-page);
    if (nav & HidNpadButton_ZR) moveSelection(+page);

    uint32_t sel = selectedNode();
    Node& n = tree.nodes[sel];
    bool expandable = n.isDir && n.childCount > 0;

    if (down & HidNpadButton_A) {
        // Déplier / replier
        if (expandable) {
            m_expanded[sel] = !m_expanded[sel];
            rebuildRows(tree);
        }
    } else if (down & kNavRight) {
        // Déplie, ou descend sur le premier enfant si déjà déplié
        if (expandable) {
            if (!m_expanded[sel]) {
                m_expanded[sel] = 1;
                rebuildRows(tree);
            } else {
                moveSelection(+1);
            }
        }
    } else if (down & kNavLeft) {
        // Replie, ou remonte au parent si déjà replié
        if (expandable && m_expanded[sel]) {
            m_expanded[sel] = 0;
            rebuildRows(tree);
        } else if (n.parent != kNoNode) {
            selectNode(tree, n.parent);
        }
    } else if (down & HidNpadButton_B) {
        // Remonte au parent et le replie
        if (n.parent != kNoNode) {
            uint32_t p = n.parent;
            m_expanded[p] = 0;
            selectNode(tree, p);
        }
    }
}

// =====================================================================
// Rendu
// =====================================================================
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
        double ratio = (double)used / (double)tree->totalSpace;
        fill(gx, gy, gw, gh, colors::track);
        fill(gx, gy, (int)(ratio * gw), gh, ratio > 0.9 ? colors::error : colors::accent);
    }

    if (m_applet)
        g_font.draw("Mode applet : mémoire limitée (lancez via un jeu en maintenant R)", 270, 38, 16,
                    colors::warning);
}

void UI::drawFooter(const std::string& left, const char* hint) {
    fill(0, kScreenH - kFooterH, kScreenW, kFooterH, colors::panel);
    int hintW = g_font.width(hint, 16);
    g_font.draw(hint, kScreenW - 16, kScreenH - kFooterH + 11, 16, colors::dim, 2);
    if (!left.empty())
        g_font.draw(left, 16, kScreenH - kFooterH + 10, 17, colors::text, 0, kScreenW - hintW - 60);
}

// Petit triangle : ▸ replié, ▾ déplié
void UI::drawExpander(int x, int y, bool expanded) {
    SDL_SetRenderDrawColor(m_r, colors::dim.r, colors::dim.g, colors::dim.b, 255);
    for (int i = 0; i < 5; i++) {
        if (expanded) SDL_RenderDrawLine(m_r, x + i, y + i, x + 8 - i, y + i);     // pointe vers le bas
        else SDL_RenderDrawLine(m_r, x + i, y - 4 + i, x + i, y + 4 - i);            // pointe vers la droite
    }
}

void UI::drawTreePanel(Tree& tree) {
    // En-têtes de colonnes
    fill(0, kHeaderH, kLeftW, kColHeaderH, {44, 44, 52, 255});
    const int hy = kHeaderH + 4;
    g_font.draw("Nom", kColName, hy, 15, colors::dim);
    g_font.draw("% parent", kColPctR, hy, 15, colors::dim, 2);
    g_font.draw("Taille", kColSizeR, hy, 15, colors::dim, 2);
    g_font.draw("Allouée", kColAllocR, hy, 15, colors::dim, 2);
    g_font.draw("Fich.", kColFilesR, hy, 15, colors::dim, 2);
    g_font.draw("Doss.", kColDirsR, hy, 15, colors::dim, 2);

    SDL_Rect clip{0, kRowsY, kLeftW, kScreenH - kFooterH - kRowsY};
    SDL_RenderSetClipRect(m_r, &clip);

    const int vis = visibleRows();
    for (int i = 0; i < vis + 1 && m_scroll + i < (int)m_rows.size(); i++) {
        const int ri = m_scroll + i;
        const Row& row = m_rows[ri];
        const Node& n = tree.nodes[row.node];
        const int y = kRowsY + i * kRowH;
        const int ty = y + 3;

        if (ri == m_sel) fill(0, y, kLeftW, kRowH, colors::select);
        else if (ri % 2) fill(0, y, kLeftW, kRowH, colors::rowAlt);

        // Indentation, triangle, icône, nom
        int x = kColName + row.depth * kIndent;
        if (n.isDir && n.childCount) drawExpander(x, y + kRowH / 2 - 2, m_expanded[row.node]);
        x += 12;
        if (n.isDir) {
            fill(x, y + 7, 6, 3, colors::folder);   // onglet du dossier
            fill(x, y + 9, 13, 9, colors::folder);
        } else {
            fill(x + 2, y + 6, 9, 12, colors::dim);  // feuille
        }
        x += 18;
        const char* name = (row.node == 0) ? "sdmc:/" : n.name;
        SDL_Color nameColor = n.error ? colors::error : colors::text;
        if (kColNameEnd - x > 12) g_font.draw(name, x, ty, kRowFont, nameColor, 0, kColNameEnd - x);

        // % du parent avec petite barre
        double pct = 100.0;
        if (n.parent != kNoNode) {
            uint64_t ps = tree.nodes[n.parent].size;
            pct = ps ? (double)n.size * 100.0 / (double)ps : 0.0;
        }
        fill(kColBar, y + 7, kColBarW, 10, colors::track);
        fill(kColBar, y + 7, (int)(pct * kColBarW / 100.0 + 0.5), 10, colors::accent);
        g_font.draw(formatPct(pct), kColPctR, ty, kRowFont - 1, colors::text, 2);

        g_font.draw(formatSize(n.size), kColSizeR, ty, kRowFont, colors::text, 2);
        g_font.draw(formatSize(n.alloc), kColAllocR, ty, kRowFont, colors::dim, 2);
        if (n.isDir) {
            g_font.draw(formatCount(n.files), kColFilesR, ty, kRowFont, colors::text, 2);
            g_font.draw(formatCount(n.dirs), kColDirsR, ty, kRowFont, colors::text, 2);
        }
    }
    SDL_RenderSetClipRect(m_r, nullptr);

    // Barre de défilement
    if ((int)m_rows.size() > vis) {
        const int sy = kRowsY, sh = kScreenH - kFooterH - kRowsY;
        int th = sh * vis / (int)m_rows.size();
        if (th < 20) th = 20;
        int tyb = sy + (sh - th) * m_scroll / ((int)m_rows.size() - vis);
        fill(kLeftW - 6, sy, 4, sh, colors::rowAlt);
        fill(kLeftW - 6, tyb, 4, th, colors::dim);
    }

    // Séparateur vertical
    fill(kLeftW, kHeaderH, 4, kScreenH - kHeaderH - kFooterH, colors::panel);
}

// Panneau de droite : détails de l'élément sélectionné (la treemap viendra ici à l'étape 4)
void UI::drawDetailsPanel(Tree& tree, Scanner& sc) {
    const int x = kRightX + 24, w = kScreenW - x - 24;
    int y = kHeaderH + 24;
    const uint32_t sel = selectedNode();
    const Node& n = tree.nodes[sel];
    const Node& root = tree.root();

    g_font.draw(sel == 0 ? "sdmc:/" : n.name, x, y, 28, n.isDir ? colors::folder : colors::text, 0, w);
    y += 44;
    g_font.draw(sel == 0 ? "/" : tree.path(sel), x, y, 16, colors::dim, 0, w);
    y += 40;

    auto line = [&](const char* label, const std::string& value) {
        g_font.draw(label, x, y, 18, colors::dim);
        g_font.draw(value, x + 220, y, 18, colors::text, 0, w - 220);
        y += 30;
    };

    line("Type", n.isDir ? "Dossier" : "Fichier");
    line("Taille", formatSize(n.size) + "  (" + formatCount(n.size) + " octets)");
    line("Taille allouée", formatSize(n.alloc) + "  (cluster " + formatSize(tree.clusterSize) + ")");
    if (n.parent != kNoNode) {
        uint64_t ps = tree.nodes[n.parent].size;
        line("% du parent", formatPct(ps ? (double)n.size * 100.0 / (double)ps : 0.0));
    }
    uint64_t used = tree.totalSpace - tree.freeSpace;
    if (used) line("% de l'espace utilisé", formatPct((double)n.size * 100.0 / (double)used));
    if (n.isDir) {
        line("Fichiers", formatCount(n.files));
        line("Sous-dossiers", formatCount(n.dirs));
        line("Éléments directs", formatCount(n.childCount));
    }
    if (n.error) {
        y += 6;
        g_font.draw("Dossier illisible : contenu ignoré", x, y, 18, colors::error);
        y += 30;
    }

    // Résumé du scan en bas du panneau
    char buf[200];
    snprintf(buf, sizeof(buf), "Scan : %.1f s  ·  %s fichiers  ·  %s dossiers  ·  %u erreur(s)",
             sc.elapsedSeconds(), formatCount(root.files).c_str(), formatCount(root.dirs).c_str(), tree.errors);
    g_font.draw(buf, x, kScreenH - kFooterH - 34, 16, colors::dim, 0, w);
}

void UI::drawBrowser(Tree& tree, Scanner& sc) {
    drawHeader(&tree);
    if (tree.empty() || m_rows.empty()) return;
    drawTreePanel(tree);
    drawDetailsPanel(tree, sc);
    const uint32_t sel = selectedNode();
    drawFooter(sel == 0 ? "/" : tree.path(sel), "A déplier  B parent  ZL/ZR page  X rescanner  + quitter");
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
    fill(bx, by, bw, bh, colors::track);
    int t = (int)(sc.elapsedSeconds() * 400) % (bw + 160);
    int sx = bx + t - 160, ex = sx + 160;
    if (sx < bx) sx = bx;
    if (ex > bx + bw) ex = bx + bw;
    if (ex > sx) fill(sx, by, ex - sx, bh, colors::accent);

    snprintf(buf, sizeof(buf), "Durée : %.1f s   ·   Erreurs : %u", sc.elapsedSeconds(), sc.errors());
    g_font.draw(buf, cx, 380, 20, colors::dim, 1);

    g_font.draw(sc.currentPath(), cx, 430, 18, colors::dim, 1, kScreenW - 80);

    drawFooter("", "B annuler le scan  + quitter");
}

void UI::drawMessage(const char* title, const char* detail, SDL_Color color) {
    drawHeader(nullptr);
    g_font.draw(title, kScreenW / 2, 280, 32, color, 1);
    if (detail && *detail) g_font.draw(detail, kScreenW / 2, 340, 20, colors::dim, 1, kScreenW - 80);
    drawFooter("", "X relancer le scan  + quitter");
}
