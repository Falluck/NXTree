// ui.cpp — Rendu de l'interface et navigation dans l'arborescence
#include "ui.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "config.h"
#include "font.h"
#include "i18n.h"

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

// Treemap : sous la ligne d'en-tête du panneau de droite
static constexpr int kMapY = kHeaderH + kColHeaderH;
static constexpr SDL_Rect kMapArea{kRightX, kMapY, kScreenW - kRightX, kScreenH - kFooterH - kMapY};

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

// Colonnes de l'onglet Extensions
static constexpr int kExtSwatch = 10;
static constexpr int kExtLabel = 32;
static constexpr int kExtLabelEnd = 196;
static constexpr int kExtBar = 202;
static constexpr int kExtBarW = 60;
static constexpr int kExtPctR = 336;
static constexpr int kExtSizeR = 420;
static constexpr int kExtAllocR = 500;
static constexpr int kExtFilesR = 588;

// Onglet Jeux installés
static constexpr int kGameRowH = 52;
static constexpr int kGameIcon = 44;
static constexpr int kGameName = 62;
static constexpr int kGameNandR = 420;
static constexpr int kGameSdR = 504;
static constexpr int kGameTotalR = 588;
static constexpr SDL_Rect kGamesMap{kRightX + 4, 430, kScreenW - kRightX - 8, kScreenH - kFooterH - 430 - 4};

// Tailles de cluster proposées avec la touche - (l'API fs ne donne pas la valeur réelle)
static const uint32_t kClusterSizes[] = {4096, 32768, 65536, 131072, 262144};

static const Str kTabNames[] = {Str::TAB_TREE, Str::TAB_EXT, Str::TAB_GAMES};

// Touches de navigation soumises à la répétition automatique
static constexpr u64 kNavUp = HidNpadButton_Up | HidNpadButton_StickLUp;
static constexpr u64 kNavDown = HidNpadButton_Down | HidNpadButton_StickLDown;
static constexpr u64 kNavLeft = HidNpadButton_Left | HidNpadButton_StickLLeft;
static constexpr u64 kNavRight = HidNpadButton_Right | HidNpadButton_StickLRight;
static constexpr u64 kRepeatMask = kNavUp | kNavDown | HidNpadButton_ZL | HidNpadButton_ZR;

// Pourcentage avec virgule décimale (« 45,3 % »)
static std::string formatPct(double pct) {
    char buf[24];
    // Anglais : « 45.3% » ; français et russe : « 45,3 % »
    snprintf(buf, sizeof(buf), i18nLang() == Lang::En ? "%.1f%%" : "%.1f %%", pct);
    const char sep = decimalSeparator();
    for (char* c = buf; *c; c++) if (*c == '.') *c = sep;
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
void UI::init(SDL_Renderer* r, bool appletMode) {
    m_r = r;
    m_applet = appletMode;
    m_notice = appletMode;
    m_map.init(r, kMapArea);
    m_curX = kMapArea.x + kMapArea.w / 2.0f;
    m_curY = kMapArea.y + kMapArea.h / 2.0f;
}

void UI::exit() {
    m_deleter.join(); // ne jamais quitter au milieu d'une suppression
    m_map.destroy();
}

void UI::onScanDone(Tree& tree) {
    m_expanded.assign(tree.nodes.size(), 0);
    if (!tree.empty()) m_expanded[0] = 1; // racine dépliée par défaut
    m_sel = 0;
    m_scroll = 0;
    m_cursorVisible = false;
    rebuildRows(tree);
    m_exts = computeExtensions(tree);
    m_extSel = 0;
    m_extScroll = 0;
    m_map.setRoot(tree, 0);
    updateHighlight(tree);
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
            // Enfants encore présents (hors suppressions), du plus gros au plus petit ;
            // empilés à l'envers pour conserver cet ordre
            tree.liveChildren(r.node, m_tmpChildren);
            for (size_t i = m_tmpChildren.size(); i > 0; i--)
                stack.push_back({m_tmpChildren[i - 1], (uint16_t)(r.depth + 1)});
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

void UI::handleInput(Tree& tree, u64 down, u64 held, HidAnalogStickState stickR,
                     const HidTouchScreenState& touch) {
    if (m_rows.empty()) return;

    // Fenêtre modale ouverte : elle reçoit toutes les entrées
    if (m_modal != Modal::None) {
        handleModal(tree, down, held);
        return;
    }

    if (down & HidNpadButton_L) switchTab(tree, -1);
    if (down & HidNpadButton_R) switchTab(tree, +1);

    // Touche - : menu contextuel de l'élément sélectionné
    if (down & HidNpadButton_Minus) {
        openMenu(tree);
        return;
    }

    switch (m_tab) {
        case Tab::Browser:
            handleTouch(tree, touch);
            handleCursor(tree, stickR);
            if (down & HidNpadButton_Y) zoom(tree);
            handleBrowserInput(tree, down, held);
            break;
        case Tab::Extensions:
            handleTouch(tree, touch);
            handleCursor(tree, stickR);
            if (down & HidNpadButton_Y) zoom(tree);
            handleExtInput(tree, down, held);
            break;
        case Tab::Games:
            handleGamesInput(down, held, touch);
            break;
        default:
            break;
    }
}

// Change d'onglet (L / R), avec bouclage
void UI::switchTab(Tree& tree, int delta) {
    const int n = (int)Tab::Count;
    m_tab = (Tab)(((int)m_tab + delta + n) % n);
    m_cursorVisible = false;
    updateHighlight(tree);
}

// La surbrillance par extension n'est active que dans l'onglet Extensions
void UI::updateHighlight(Tree& tree) {
    bool on = m_tab == Tab::Extensions && !m_exts.empty();
    m_map.setHighlight(tree, on ? m_exts[m_extSel].key : std::string(), on);
}

void UI::selectExt(Tree& tree, int index) {
    if (m_exts.empty()) return;
    if (index < 0) index = 0;
    if (index >= (int)m_exts.size()) index = (int)m_exts.size() - 1;
    m_extSel = index;
    const int vis = visibleRows();
    if (m_extSel < m_extScroll) m_extScroll = m_extSel;
    if (m_extSel >= m_extScroll + vis) m_extScroll = m_extSel - vis + 1;
    updateHighlight(tree);
}

void UI::onTitlesReady(Tree& tree, bool scanDone) {
    m_gameSel = 0;
    m_gameScroll = 0;
    layoutGamesMap();
    // La treemap a pu être dessinée avant que les jeux soient connus : on la recolore
    if (scanDone && !tree.empty()) m_map.setRoot(tree, m_map.root());
}

// Jeu propriétaire d'un nœud .nca, ou -1. includeChunks : accepte aussi les morceaux « 00 »…
// d'un dossier .nca (FAT32).
int UI::ncaGame(const Tree& tree, uint32_t node, bool includeChunks) const {
    if (!m_titles || m_titles->state() != TitlesState::Done) return -1;
    const Node& n = tree.nodes[node];
    int g = m_titles->gameForNca(n.name);
    if (g < 0 && includeChunks && !n.isDir && n.parent != kNoNode) g = m_titles->gameForNca(tree.nodes[n.parent].name);
    return g;
}

int UI::visibleGameRows() const {
    return (kScreenH - kFooterH - kRowsY) / kGameRowH;
}

void UI::layoutGamesMap() {
    m_gameRects.clear();
    if (!m_titles || m_titles->state() != TitlesState::Done) return;
    std::vector<double> sizes;
    for (const GameInfo& g : m_titles->games) sizes.push_back((double)g.total());
    squarifyRects(sizes, (float)kGamesMap.x, (float)kGamesMap.y, (float)kGamesMap.w, (float)kGamesMap.h,
                  m_gameRects);
}

void UI::selectGame(int index) {
    if (!m_titles || m_titles->games.empty()) return;
    const int n = (int)m_titles->games.size();
    m_gameSel = index < 0 ? 0 : (index >= n ? n - 1 : index);
    const int vis = visibleGameRows();
    if (m_gameSel < m_gameScroll) m_gameScroll = m_gameSel;
    if (m_gameSel >= m_gameScroll + vis) m_gameScroll = m_gameSel - vis + 1;
}

void UI::handleGamesInput(u64 down, u64 held, const HidTouchScreenState& touch) {
    if (!m_titles || m_titles->state() != TitlesState::Done) return;
    u64 nav = m_repeat.update(down, held, kRepeatMask);
    const int page = visibleGameRows() - 1;
    if (nav & kNavUp) selectGame(m_gameSel - 1);
    if (nav & kNavDown) selectGame(m_gameSel + 1);
    if (nav & HidNpadButton_ZL) selectGame(m_gameSel - page);
    if (nav & HidNpadButton_ZR) selectGame(m_gameSel + page);

    // Tactile : ligne de la liste ou rectangle de la mini-treemap
    if (touch.count == 0) {
        m_touching = false;
        return;
    }
    const int tx = (int)touch.touches[0].x, ty = (int)touch.touches[0].y;
    const bool newTouch = !m_touching;
    m_touching = true;
    if (newTouch && tx < kLeftW && ty >= kRowsY && ty < kScreenH - kFooterH) {
        int ri = m_gameScroll + (ty - kRowsY) / kGameRowH;
        if (ri < (int)m_titles->games.size()) selectGame(ri);
        return;
    }
    for (size_t i = 0; i < m_gameRects.size(); i++) {
        const SDL_FRect& r = m_gameRects[i];
        if (tx >= r.x && tx < r.x + r.w && ty >= r.y && ty < r.y + r.h) {
            selectGame((int)i);
            break;
        }
    }
}

void UI::handleExtInput(Tree& tree, u64 down, u64 held) {
    u64 nav = m_repeat.update(down, held, kRepeatMask);
    const int page = visibleRows() - 1;
    if (nav & kNavUp) selectExt(tree, m_extSel - 1);
    if (nav & kNavDown) selectExt(tree, m_extSel + 1);
    if (nav & HidNpadButton_ZL) selectExt(tree, m_extSel - page);
    if (nav & HidNpadButton_ZR) selectExt(tree, m_extSel + page);
}

void UI::handleBrowserInput(Tree& tree, u64 down, u64 held) {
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
// Menu contextuel (touche -) et suppression
// =====================================================================
void UI::openMenu(Tree& tree) {
    m_menu.clear();
    m_menuSel = 0;
    m_protectReason = nullptr;
    m_menuGame = -1;

    if (m_tab == Tab::Browser) {
        m_menuNode = selectedNode();
        const Node& n = tree.nodes[m_menuNode];
        const std::string path = tree.path(m_menuNode);
        m_protectReason = deleteProtectionReason(path, n.isDir);
        m_menu.push_back({tr(n.isDir ? Str::MENU_DEL_DIR : Str::MENU_DEL_FILE), MenuAction::Delete,
                          m_protectReason == nullptr});
        // Contenu d'un jeu identifié : suppression du jeu entier via le système
        int game = ncaGame(tree, m_menuNode, true);
        if (game >= 0) addGameMenuItems(game);
        if (n.isDir) m_menu.push_back({tr(Str::MENU_ZOOM), MenuAction::Zoom, true});
    } else if (m_tab == Tab::Games && m_titles && m_titles->state() == TitlesState::Done &&
               !m_titles->games.empty()) {
        addGameMenuItems(m_gameSel);
    }
    m_menu.push_back({trf(Str::MENU_CLUSTER, formatSize(tree.clusterSize).c_str()), MenuAction::Cluster, true});
    m_menu.push_back({languageLabel(), MenuAction::Language, true});
    m_menu.push_back({tr(Str::MENU_CLOSE), MenuAction::Close, true});

    // Sélection initiale sur la première entrée disponible
    while (m_menuSel < (int)m_menu.size() - 1 && !m_menu[m_menuSel].enabled) m_menuSel++;
    m_modal = Modal::Menu;
}

void UI::addGameMenuItems(int game) {
    m_menuGame = game;
    const GameInfo& g = m_titles->games[game];
    const bool installed = g.total() > 0;
    m_menu.push_back({trf(Str::MENU_DEL_GAME, g.name.c_str()), MenuAction::DeleteGame, true});
    m_menu.push_back({tr(Str::MENU_ARCHIVE), MenuAction::ArchiveGame, installed});
}

void applyLanguageSetting() {
    Lang lang = resolveLanguage(config().language);
    // Sans glyphes cyrilliques dans la police système, le russe serait illisible
    if (lang == Lang::Ru && !g_font.hasGlyph(0x0416)) lang = Lang::En;
    i18nSetLang(lang);
}

std::string UI::languageLabel() const {
    std::string name = langName(i18nLang());
    if (config().language == LangSetting::Auto) name = trf(Str::LANG_AUTO, name.c_str());
    return trf(Str::MENU_LANGUAGE, name.c_str());
}

// Réglage suivant (Automatique → English → Français → Русский), enregistré dans NXTree.ini
void UI::cycleLanguage(Tree& tree) {
    const int n = (int)LangSetting::Count;
    config().language = (LangSetting)(((int)config().language + 1) % n);
    configSave();
    applyLanguageSetting();

    // Textes calculés à l'avance : libellés des extensions et du menu
    std::string key = m_exts.empty() ? std::string() : m_exts[m_extSel].key;
    m_exts = computeExtensions(tree);
    for (size_t k = 0; k < m_exts.size(); k++)
        if (m_exts[k].key == key) { m_extSel = (int)k; break; }
    openMenu(tree); // reconstruit les entrées dans la nouvelle langue
    for (size_t i = 0; i < m_menu.size(); i++)
        if (m_menu[i].action == MenuAction::Language) m_menuSel = (int)i;
}

void UI::cycleCluster(Tree& tree) {
    const size_t n = sizeof(kClusterSizes) / sizeof(kClusterSizes[0]);
    size_t i = 0;
    while (i < n && kClusterSizes[i] != tree.clusterSize) i++;
    tree.setClusterSize(kClusterSizes[(i + 1) % n]);
    std::string key = m_exts.empty() ? std::string() : m_exts[m_extSel].key;
    m_exts = computeExtensions(tree);
    for (size_t k = 0; k < m_exts.size(); k++)
        if (m_exts[k].key == key) { m_extSel = (int)k; break; }
}

void UI::runMenuAction(Tree& tree, MenuAction action) {
    switch (action) {
        case MenuAction::Delete:
        case MenuAction::DeleteGame:
        case MenuAction::ArchiveGame:
            m_pending = action;
            m_confirmDelete = false; // « Annuler » sélectionné par défaut
            m_modal = Modal::Confirm;
            break;
        case MenuAction::Zoom:
            m_map.setRoot(tree, m_menuNode);
            m_modal = Modal::None;
            break;
        case MenuAction::Cluster:
            cycleCluster(tree);
            // le menu reste ouvert pour enchaîner les changements
            m_menu[m_menuSel].label = trf(Str::MENU_CLUSTER, formatSize(tree.clusterSize).c_str());
            break;
        case MenuAction::Language:
            cycleLanguage(tree);
            break;
        case MenuAction::Close:
            m_modal = Modal::None;
            break;
    }
}

void UI::handleModal(Tree& tree, u64 down, u64 held) {
    switch (m_modal) {
        case Modal::Menu: {
            u64 nav = m_repeat.update(down, held, kRepeatMask);
            const int n = (int)m_menu.size();
            if (nav & kNavUp) m_menuSel = (m_menuSel + n - 1) % n;
            if (nav & kNavDown) m_menuSel = (m_menuSel + 1) % n;
            if (down & (HidNpadButton_B | HidNpadButton_Minus)) m_modal = Modal::None;
            else if ((down & HidNpadButton_A) && m_menu[m_menuSel].enabled)
                runMenuAction(tree, m_menu[m_menuSel].action);
            break;
        }
        case Modal::Confirm:
            if (down & (kNavLeft | kNavRight)) m_confirmDelete = !m_confirmDelete;
            if (down & HidNpadButton_B) {
                m_modal = Modal::Menu;
            } else if (down & HidNpadButton_A) {
                if (!m_confirmDelete) {
                    m_modal = Modal::Menu;
                } else {
                    bool ok;
                    if (m_pending == MenuAction::Delete) {
                        const Node& n = tree.nodes[m_menuNode];
                        ok = m_deleter.start(tree.path(m_menuNode), n.isDir);
                    } else {
                        ok = m_deleter.startApplication(m_titles->games[m_menuGame].appId,
                                                        m_pending == MenuAction::ArchiveGame);
                    }
                    m_modal = ok ? Modal::Deleting : Modal::None;
                }
            }
            break;
        case Modal::Deleting:
            // Attend la fin du thread : aucune entrée n'est acceptée pendant la suppression
            if (m_deleter.state() == DeleteState::Done || m_deleter.state() == DeleteState::Error) {
                if (m_pending == MenuAction::Delete) applyDeletion(tree);
                else applyGameDeletion(tree);
                m_modal = Modal::Result;
            }
            break;
        case Modal::Result:
            if (down & (HidNpadButton_A | HidNpadButton_B)) m_modal = Modal::None;
            break;
        default:
            break;
    }
}

// Met à jour l'arbre, les vues et l'espace libre après la suppression
void UI::applyDeletion(Tree& tree) {
    const Node& n = tree.nodes[m_menuNode];
    const std::string name = n.name;
    const uint64_t size = n.size;

    if (m_deleter.state() == DeleteState::Error) {
        char buf[160];
        Result r = m_deleter.lastResult();
        snprintf(buf, sizeof(buf), tr(Str::RESULT_CODE), r, R_MODULE(r), R_DESCRIPTION(r));
        m_resultOk = false;
        m_resultTitle = tr(Str::DEL_FAIL);
        m_resultDetail = std::string(buf) + "  —  " + tr(Str::DEL_FAIL_PARTIAL);
        m_deleter.reset();
        return;
    }

    const uint32_t parent = n.parent;
    tree.removeNode(m_menuNode);
    if (m_deleter.freeSpace()) tree.freeSpace = m_deleter.freeSpace();

    // Si la treemap était zoomée dans l'élément supprimé, on remonte au premier ancêtre restant
    uint32_t zr = m_map.root();
    while (zr != 0 && tree.nodes[zr].deleted) zr = tree.nodes[zr].parent;

    selectNode(tree, parent); // reconstruit aussi les lignes (l'élément disparaît)
    m_exts = computeExtensions(tree);
    if (m_extSel >= (int)m_exts.size()) m_extSel = m_exts.empty() ? 0 : (int)m_exts.size() - 1;
    m_map.setRoot(tree, zr);
    updateHighlight(tree);

    m_resultOk = true;
    m_resultTitle = tr(Str::DEL_DONE);
    m_resultDetail = trf(Str::DEL_DONE_DETAIL, name.c_str(), formatSize(size).c_str(), m_deleter.elapsedSeconds());
    m_deleter.reset();
}

// Après la suppression d'un jeu par le système : met à jour l'arbre (seulement les .nca qui ont
// réellement disparu de la SD), la liste des jeux et les vues.
void UI::applyGameDeletion(Tree& tree) {
    const bool archive = m_pending == MenuAction::ArchiveGame;
    const GameInfo& g = m_titles->games[m_menuGame];
    const std::string name = g.name;
    const uint64_t size = g.total();

    if (m_deleter.state() == DeleteState::Error) {
        char buf[160];
        Result r = m_deleter.lastResult();
        snprintf(buf, sizeof(buf), tr(Str::RESULT_CODE), r, R_MODULE(r), R_DESCRIPTION(r));
        m_resultOk = false;
        m_resultTitle = tr(archive ? Str::GAME_ARCH_FAIL : Str::GAME_DEL_FAIL);
        m_resultDetail = buf;
        m_deleter.reset();
        return;
    }

    // Contenus du jeu présents dans l'arbre : on vérifie qu'ils ont bien disparu de la SD
    // (le même jeu peut exister dans le Nintendo/Contents de l'autre système, sysNAND/emuMMC).
    if (!tree.empty()) {
        FsFileSystem fs;
        if (R_SUCCEEDED(fsOpenSdCardFileSystem(&fs))) {
            const uint32_t count = (uint32_t)tree.nodes.size();
            for (uint32_t i = 1; i < count; i++) {
                const Node& n = tree.nodes[i];
                if (n.deleted || strlen(n.name) < 32 || m_titles->gameForNca(n.name) != m_menuGame) continue;
                FsDirEntryType type;
                if (R_FAILED(fsFsGetEntryType(&fs, tree.path(i).c_str(), &type))) tree.removeNode(i);
            }
            fsFsClose(&fs);
        }
    }
    if (m_deleter.freeSpace()) tree.freeSpace = m_deleter.freeSpace();

    // Liste des jeux et vues
    m_titles->onGameDeleted(m_menuGame, archive);
    if (m_gameSel >= (int)m_titles->games.size()) m_gameSel = m_titles->games.empty() ? 0 : (int)m_titles->games.size() - 1;
    selectGame(m_gameSel);
    layoutGamesMap();
    if (!tree.empty()) {
        uint32_t zr = m_map.root();
        while (zr != 0 && tree.nodes[zr].deleted) zr = tree.nodes[zr].parent;
        uint32_t sel = selectedNode();
        while (sel != 0 && tree.nodes[sel].deleted) sel = tree.nodes[sel].parent;
        selectNode(tree, sel);
        m_exts = computeExtensions(tree);
        if (m_extSel >= (int)m_exts.size()) m_extSel = m_exts.empty() ? 0 : (int)m_exts.size() - 1;
        m_map.setRoot(tree, zr);
        updateHighlight(tree);
    }

    m_resultOk = true;
    m_resultTitle = tr(archive ? Str::GAME_ARCHIVED : Str::GAME_DELETED);
    m_resultDetail = trf(Str::GAME_DONE_DETAIL, name.c_str(), formatSize(size).c_str(), m_deleter.elapsedSeconds());
    m_deleter.reset();
    m_menuGame = -1;
}

// Cadre centré sur fond assombri ; retourne sa position
void UI::drawBox(int w, int h, SDL_Color border, int& x, int& y) {
    fill(0, 0, kScreenW, kScreenH, {0, 0, 0, 160});
    x = (kScreenW - w) / 2;
    y = (kScreenH - h) / 2;
    fill(x - 2, y - 2, w + 4, h + 4, border);
    fill(x, y, w, h, colors::panel);
}

void UI::drawModal(Tree& tree) {
    if (m_modal == Modal::None) return;
    const int cx = kScreenW / 2;
    int x, y;

    if (m_modal == Modal::Menu) {
        const int rowH = 40, w = 620, h = 96 + (int)m_menu.size() * rowH + (m_protectReason ? 34 : 0);
        drawBox(w, h, colors::accent, x, y);
        std::string title = (m_tab == Tab::Browser) ? (m_menuNode == 0 ? "sdmc:/" : tree.nodes[m_menuNode].name)
                          : (m_menuGame >= 0 ? m_titles->games[m_menuGame].name : std::string(tr(Str::MENU_OPTIONS)));
        g_font.draw(title, cx, y + 18, 22, colors::text, 1, w - 40);
        int iy = y + 64;
        for (int i = 0; i < (int)m_menu.size(); i++) {
            const MenuItem& it = m_menu[i];
            if (i == m_menuSel) fill(x + 12, iy, w - 24, rowH - 4, colors::select);
            const bool danger = it.action == MenuAction::Delete || it.action == MenuAction::DeleteGame ||
                                it.action == MenuAction::ArchiveGame;
            SDL_Color c = !it.enabled ? colors::dim : (danger ? colors::error : colors::text);
            g_font.draw(it.label, x + 30, iy + 7, 19, c, 0, w - 60);
            iy += rowH;
            // Raison de la protection juste sous l'entrée « Supprimer » désactivée
            if (it.action == MenuAction::Delete && !it.enabled && m_protectReason) {
                g_font.draw(trf(Str::MENU_PROTECTED, m_protectReason), x + 30, iy - 6, 15, colors::warning, 0,
                            w - 60);
                iy += 34;
            }
        }
        g_font.draw(tr(Str::MENU_HINT), cx, y + h - 30, 15, colors::dim, 1);
        return;
    }

    if (m_modal == Modal::Confirm) {
        const int w = 760, h = 300;
        drawBox(w, h, colors::error, x, y);
        if (m_pending == MenuAction::Delete) {
            const Node& n = tree.nodes[m_menuNode];
            g_font.draw(tr(n.isDir ? Str::CONF_DEL_DIR : Str::CONF_DEL_FILE),
                        cx, y + 20, 26, colors::error, 1);
            g_font.draw(tree.path(m_menuNode), cx, y + 74, 18, colors::text, 1, w - 60);
            std::string info = n.isDir ? trf(Str::CONF_DIR_INFO, formatSize(n.size).c_str(), formatCount(n.files).c_str(),
                                             formatCount(n.dirs).c_str())
                                       : formatSize(n.size);
            g_font.draw(info, cx, y + 108, 18, colors::text, 1);
            g_font.draw(tr(Str::CONF_IRREVERSIBLE), cx, y + 148, 17,
                        colors::warning, 1);
        } else {
            const GameInfo& g = m_titles->games[m_menuGame];
            const bool archive = m_pending == MenuAction::ArchiveGame;
            g_font.draw(tr(archive ? Str::CONF_ARCHIVE_GAME : Str::CONF_DEL_GAME), cx, y + 20, 26, colors::error, 1);
            g_font.draw(g.name, cx, y + 70, 20, colors::text, 1, w - 60);
            std::string info = trf(Str::CONF_GAME_INFO, formatSize(g.total(kNand)).c_str(), formatSize(g.total(kSd)).c_str());
            g_font.draw(info, cx, y + 106, 17, colors::text, 1, w - 40);
            g_font.draw(tr(archive ? Str::CONF_ARCHIVE_NOTE : Str::CONF_DELETE_NOTE),
                        cx, y + 146, 16, colors::warning, 1, w - 40);
        }

        // Boutons : Annuler (par défaut) / Supprimer
        const int bw = 220, bh = 46, by = y + h - 90;
        const int bx1 = cx - bw - 20, bx2 = cx + 20;
        fill(bx1, by, bw, bh, !m_confirmDelete ? colors::select : colors::track);
        fill(bx2, by, bw, bh, m_confirmDelete ? colors::error : colors::track);
        g_font.draw(tr(Str::BTN_CANCEL), bx1 + bw / 2, by + 11, 20, colors::text, 1);
        g_font.draw(tr(Str::BTN_DELETE), bx2 + bw / 2, by + 11, 20, colors::text, 1);
        g_font.draw(tr(Str::CONF_HINT), cx, y + h - 32, 15, colors::dim, 1);
        return;
    }

    if (m_modal == Modal::Deleting) {
        const int w = 600, h = 170;
        drawBox(w, h, colors::warning, x, y);
        g_font.draw(tr(m_pending == MenuAction::ArchiveGame ? Str::PROG_ARCHIVING : Str::PROG_DELETING), cx,
                    y + 24, 24, colors::text, 1);
        g_font.draw(m_pending == MenuAction::Delete ? tree.path(m_menuNode) : m_titles->games[m_menuGame].name, cx,
                    y + 66, 16, colors::dim, 1, w - 60);
        // Barre d'activité (la durée totale n'est pas connue)
        const int bw = w - 80, bx = x + 40, by = y + 112;
        fill(bx, by, bw, 10, colors::track);
        int t = (int)(m_deleter.elapsedSeconds() * 300) % (bw + 120);
        int sx = std::max(bx, bx + t - 120), ex = std::min(bx + bw, bx + t);
        if (ex > sx) fill(sx, by, ex - sx, 10, colors::warning);
        return;
    }

    if (m_modal == Modal::Result) {
        const int w = 760, h = 190;
        drawBox(w, h, m_resultOk ? colors::accent : colors::error, x, y);
        g_font.draw(m_resultTitle, cx, y + 24, 24, m_resultOk ? colors::text : colors::error, 1);
        g_font.draw(m_resultDetail, cx, y + 76, 17, colors::text, 1, w - 50);
        g_font.draw(tr(Str::A_CLOSE), cx, y + h - 40, 16, colors::dim, 1);
    }
}

// =====================================================================
// Treemap : zoom, curseur, tactile
// =====================================================================

// Y : zoome sur le dossier sélectionné ; si c'est déjà la racine du zoom, dézoome d'un niveau.
void UI::zoom(Tree& tree) {
    uint32_t sel = selectedNode();
    uint32_t target = tree.nodes[sel].isDir ? sel : tree.nodes[sel].parent;
    if (target == m_map.root()) {
        if (target == 0) return;
        target = tree.nodes[target].parent;
    }
    m_map.setRoot(tree, target);
}

// Sélection depuis la treemap : met à jour l'arborescence (dépliée si nécessaire)
void UI::selectFromMap(Tree& tree, uint32_t node) {
    if (node == kNoNode) return;
    if (m_tab == Tab::Extensions) {
        // Onglet Extensions : sélectionne l'extension du fichier survolé
        const Node& n = tree.nodes[node];
        if (n.isDir) return;
        std::string key = extensionKey(n.name, isUnderContents(tree, node));
        for (size_t i = 0; i < m_exts.size(); i++)
            if (m_exts[i].key == key) {
                if ((int)i != m_extSel) selectExt(tree, (int)i);
                break;
            }
        return;
    }
    if (node == selectedNode()) return;
    selectNode(tree, node);
}

void UI::handleCursor(Tree& tree, HidAnalogStickState stickR) {
    const int dead = 5000;
    float dx = (std::abs(stickR.x) > dead) ? stickR.x / 32767.0f : 0.0f;
    float dy = (std::abs(stickR.y) > dead) ? -stickR.y / 32767.0f : 0.0f; // y du stick : vers le haut
    if (dx == 0.0f && dy == 0.0f) return;

    // Vitesse progressive : précis près du centre, rapide en butée
    const float speed = 14.0f;
    m_curX += dx * std::abs(dx) * speed;
    m_curY += dy * std::abs(dy) * speed;
    const float x0 = kMapArea.x, y0 = kMapArea.y;
    const float x1 = kMapArea.x + kMapArea.w - 1, y1 = kMapArea.y + kMapArea.h - 1;
    m_curX = m_curX < x0 ? x0 : (m_curX > x1 ? x1 : m_curX);
    m_curY = m_curY < y0 ? y0 : (m_curY > y1 ? y1 : m_curY);
    m_cursorVisible = true;

    selectFromMap(tree, m_map.hitTest((int)m_curX, (int)m_curY));
}

void UI::handleTouch(Tree& tree, const HidTouchScreenState& touch) {
    if (touch.count == 0) {
        m_touching = false;
        return;
    }
    const int tx = (int)touch.touches[0].x, ty = (int)touch.touches[0].y;
    const bool newTouch = !m_touching;
    m_touching = true;

    // Treemap : le doigt sélectionne l'élément touché (glisser fonctionne aussi)
    uint32_t hit = m_map.hitTest(tx, ty);
    if (hit != kNoNode) {
        m_curX = (float)tx;
        m_curY = (float)ty;
        m_cursorVisible = false;
        selectFromMap(tree, hit);
        return;
    }

    // Onglet Extensions : toucher une ligne la sélectionne
    if (m_tab == Tab::Extensions) {
        if (newTouch && tx < kLeftW && ty >= kRowsY && ty < kScreenH - kFooterH) {
            int ri = m_extScroll + (ty - kRowsY) / kRowH;
            if (ri < (int)m_exts.size()) selectExt(tree, ri);
        }
        return;
    }

    // Arborescence : toucher une ligne la sélectionne, la retoucher déplie/replie
    if (newTouch && tx < kLeftW && ty >= kRowsY && ty < kScreenH - kFooterH) {
        int ri = m_scroll + (ty - kRowsY) / kRowH;
        if (ri < 0 || ri >= (int)m_rows.size()) return;
        if (ri == m_sel) {
            uint32_t node = m_rows[ri].node;
            const Node& n = tree.nodes[node];
            if (n.isDir && n.childCount) {
                m_expanded[node] = !m_expanded[node];
                rebuildRows(tree);
            }
        } else {
            m_sel = ri;
            ensureVisible();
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
    const int tabsEnd = tree ? drawTabs() : 150;

    if (tree && tree->totalSpace > 0) {
        uint64_t used = tree->totalSpace - tree->freeSpace;
        const std::string space = trf(Str::HDR_SPACE, formatSize(used).c_str(), formatSize(tree->freeSpace).c_str(),
                                      formatSize(tree->totalSpace).c_str());
        // Les textes varient selon la langue (le russe est plus long) : on réduit la taille
        // jusqu'à ce que l'espace disque tienne à droite des onglets sans les chevaucher.
        const int avail = kScreenW - 20 - (tabsEnd + 24);
        static const int sizes[] = {20, 18, 16, 15};
        int size = 15;
        for (int sz : sizes)
            if (g_font.width(space, sz) <= avail) { size = sz; break; }
        g_font.draw(space, kScreenW - 20, 8 + (20 - size) / 2, size, colors::text, 2, avail);

        // Jauge de remplissage
        const int gx = kScreenW - 420, gy = 40, gw = 400, gh = 12;
        double ratio = (double)used / (double)tree->totalSpace;
        fill(gx, gy, gw, gh, colors::track);
        fill(gx, gy, (int)(ratio * gw), gh, ratio > 0.9 ? colors::error : colors::accent);
    }

    // Seconde ligne : mode applet, résumé du scan, taille de cluster
    int x = 160;
    if (m_applet) x += g_font.draw(tr(Str::HDR_APPLET), x, 40, 14, colors::warning) + 16;
    if (tree && !tree->empty()) {
        if (tree->truncated) x += g_font.draw(tr(Str::HDR_TRUNCATED), x, 40, 14, colors::error) + 16;
        const Node& root = tree->root();
        std::string sum = trf(Str::HDR_SUMMARY, m_scanSeconds, formatCount(root.files).c_str(),
                              formatCount(root.dirs).c_str(), tree->errors, formatSize(tree->clusterSize).c_str());
        g_font.draw(sum, x, 40, 14, colors::dim, 0, kScreenW - 440 - x);
    }
}

bool UI::handleNotice(u64 down) {
    if (!m_notice) return false;
    if (down & (HidNpadButton_A | HidNpadButton_B)) m_notice = false;
    return true;
}

// Fenêtre centrée sur fond assombri
void UI::drawNotice() {
    if (!m_notice) return;
    fill(0, 0, kScreenW, kScreenH, {0, 0, 0, 170});
    const int w = 760, h = 260, x = (kScreenW - w) / 2, y = (kScreenH - h) / 2;
    fill(x - 2, y - 2, w + 4, h + 4, colors::warning);
    fill(x, y, w, h, colors::panel);
    g_font.draw(tr(Str::NOTICE_TITLE), kScreenW / 2, y + 24, 28, colors::warning, 1);
    g_font.draw(tr(Str::NOTICE_L1), kScreenW / 2, y + 84, 18, colors::text, 1, w - 40);
    g_font.draw(tr(Str::NOTICE_L2), kScreenW / 2, y + 112, 18, colors::text, 1, w - 40);
    g_font.draw(tr(Str::NOTICE_L3), kScreenW / 2, y + 152, 18, colors::text, 1, w - 40);
    g_font.draw(tr(Str::NOTICE_CONTINUE), kScreenW / 2, y + h - 44, 18, colors::dim, 1);
}

// Onglets dans la barre du haut : l'onglet actif est souligné
int UI::drawTabs() {
    int x = 160;
    for (int i = 0; i < (int)Tab::Count; i++) {
        bool active = i == (int)m_tab;
        int w = g_font.draw(tr(kTabNames[i]), x, 9, 18, active ? colors::text : colors::dim);
        if (active) fill(x, 33, w, 3, colors::accent);
        x += w + 26;
    }
    return x + g_font.draw("L / R", x, 11, 15, colors::dim);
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
    g_font.draw(tr(Str::COL_NAME), kColName, hy, 15, colors::dim);
    g_font.draw(tr(Str::COL_PCT_PARENT), kColPctR, hy, 15, colors::dim, 2);
    g_font.draw(tr(Str::COL_SIZE), kColSizeR, hy, 15, colors::dim, 2);
    g_font.draw(tr(Str::COL_ALLOC), kColAllocR, hy, 15, colors::dim, 2);
    g_font.draw(tr(Str::COL_FILES_SHORT), kColFilesR, hy, 15, colors::dim, 2);
    g_font.draw(tr(Str::COL_DIRS_SHORT), kColDirsR, hy, 15, colors::dim, 2);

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
        // Contenu Nintendo identifié : on affiche le nom du jeu (couleur du jeu)
        int game = ncaGame(tree, row.node, false);
        if (game >= 0) {
            name = m_titles->games[game].name.c_str();
            nameColor = m_titles->games[game].color;
        }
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

// Panneau de droite : treemap du dossier zoomé
void UI::drawMapPanel(Tree& tree) {
    fill(kRightX, kHeaderH, kScreenW - kRightX, kColHeaderH, {44, 44, 52, 255});
    const uint32_t zr = m_map.root();
    std::string title = trf(Str::MAP_TITLE, zr == 0 ? "sdmc:/" : tree.path(zr).c_str());
    if (m_tab == Tab::Extensions && !m_exts.empty())
        title += "   —   " + trf(Str::MAP_HIGHLIGHT, m_exts[m_extSel].label.c_str());
    const char* hint = tr(zr == 0 ? Str::MAP_ZOOM : Str::MAP_ZOOM_OUT);
    int hintW = g_font.width(hint, 15);
    g_font.draw(hint, kScreenW - 10, kHeaderH + 4, 15, colors::dim, 2);
    g_font.draw(title, kRightX + 10, kHeaderH + 4, 15, colors::text, 0, kScreenW - kRightX - hintW - 40);

    m_map.draw(tree, m_tab == Tab::Browser ? selectedNode() : kNoNode);

    // Curseur du stick droit (croix)
    if (m_cursorVisible) {
        int cx = (int)m_curX, cy = (int)m_curY;
        SDL_SetRenderDrawColor(m_r, 0, 0, 0, 255);
        fill(cx - 9, cy - 2, 19, 5, {0, 0, 0, 255});
        fill(cx - 2, cy - 9, 5, 19, {0, 0, 0, 255});
        fill(cx - 8, cy - 1, 17, 3, {255, 255, 255, 255});
        fill(cx - 1, cy - 8, 3, 17, {255, 255, 255, 255});
    }
}

void UI::drawBrowser(Tree& tree, Scanner& sc) {
    m_scanSeconds = sc.elapsedSeconds();
    drawHeader(&tree);
    if (tree.empty() || m_rows.empty()) return;
    if (m_tab == Tab::Games) {
        drawGamesTab();
        return;
    }
    if (m_tab == Tab::Extensions) {
        drawExtPanel(tree);
        drawMapPanel(tree);
        if (!m_exts.empty()) {
            const ExtStat& e = m_exts[m_extSel];
            uint64_t total = tree.root().size;
            std::string left = trf(Str::FOOT_EXT, e.label.c_str(), formatSize(e.size).c_str(), formatCount(e.files).c_str(),
                                   formatPct(total ? (double)e.size * 100.0 / (double)total : 0.0).c_str());
            drawFooter(left, tr(Str::HINT_EXT));
        }
        return;
    }

    drawTreePanel(tree);
    drawMapPanel(tree);

    // Barre du bas : chemin complet + taille de la sélection
    const uint32_t sel = selectedNode();
    const Node& n = tree.nodes[sel];
    std::string left = (sel == 0 ? std::string("/") : tree.path(sel)) + "   —   " + formatSize(n.size);
    if (n.isDir) left += "  ·  " + trf(Str::FOOT_FILES, formatCount(n.files).c_str());
    int game = ncaGame(tree, sel, true);
    if (game >= 0) left += "  ·  " + trf(Str::FOOT_GAME, m_titles->games[game].name.c_str());
    drawFooter(left, tr(Str::HINT_TREE));
}

// Onglet Extensions : liste triée par taille totale, avec la couleur de la treemap
void UI::drawExtPanel(Tree& tree) {
    fill(0, kHeaderH, kLeftW, kColHeaderH, {44, 44, 52, 255});
    const int hy = kHeaderH + 4;
    g_font.draw(tr(Str::COL_EXT), kExtLabel, hy, 15, colors::dim);
    g_font.draw(tr(Str::COL_PCT_TOTAL), kExtPctR, hy, 15, colors::dim, 2);
    g_font.draw(tr(Str::COL_SIZE), kExtSizeR, hy, 15, colors::dim, 2);
    g_font.draw(tr(Str::COL_ALLOC), kExtAllocR, hy, 15, colors::dim, 2);
    g_font.draw(tr(Str::COL_FILES), kExtFilesR, hy, 15, colors::dim, 2);

    SDL_Rect clip{0, kRowsY, kLeftW, kScreenH - kFooterH - kRowsY};
    SDL_RenderSetClipRect(m_r, &clip);

    const uint64_t total = tree.root().size;
    const int vis = visibleRows();
    for (int i = 0; i < vis + 1 && m_extScroll + i < (int)m_exts.size(); i++) {
        const int ri = m_extScroll + i;
        const ExtStat& e = m_exts[ri];
        const int y = kRowsY + i * kRowH;
        const int ty = y + 3;

        if (ri == m_extSel) fill(0, y, kLeftW, kRowH, colors::select);
        else if (ri % 2) fill(0, y, kLeftW, kRowH, colors::rowAlt);

        // Pastille de couleur (bordée de noir pour rester visible sur la sélection)
        fill(kExtSwatch - 1, y + 4, 16, 16, {0, 0, 0, 255});
        fill(kExtSwatch, y + 5, 14, 14, e.color);

        g_font.draw(e.label, kExtLabel, ty, kRowFont, colors::text, 0, kExtLabelEnd - kExtLabel);

        double pct = total ? (double)e.size * 100.0 / (double)total : 0.0;
        fill(kExtBar, y + 7, kExtBarW, 10, colors::track);
        fill(kExtBar, y + 7, (int)(pct * kExtBarW / 100.0 + 0.5), 10, e.color);
        g_font.draw(formatPct(pct), kExtPctR, ty, kRowFont - 1, colors::text, 2);

        g_font.draw(formatSize(e.size), kExtSizeR, ty, kRowFont, colors::text, 2);
        g_font.draw(formatSize(e.alloc), kExtAllocR, ty, kRowFont, colors::dim, 2);
        g_font.draw(formatCount(e.files), kExtFilesR, ty, kRowFont, colors::text, 2);
    }
    SDL_RenderSetClipRect(m_r, nullptr);

    // Barre de défilement
    if ((int)m_exts.size() > vis) {
        const int sy = kRowsY, sh = kScreenH - kFooterH - kRowsY;
        int th = sh * vis / (int)m_exts.size();
        if (th < 20) th = 20;
        int tyb = sy + (sh - th) * m_extScroll / ((int)m_exts.size() - vis);
        fill(kLeftW - 6, sy, 4, sh, colors::rowAlt);
        fill(kLeftW - 6, tyb, 4, th, colors::dim);
    }

    fill(kLeftW, kHeaderH, 4, kScreenH - kHeaderH - kFooterH, colors::panel);
}

// Onglet Jeux installés : liste (icône, nom, NAND, SD, total), détails et mini-treemap
void UI::drawGamesTab() {
    if (!m_titles || m_titles->state() == TitlesState::Loading || m_titles->state() == TitlesState::Idle) {
        char buf[96];
        snprintf(buf, sizeof(buf), tr(Str::GAMES_LOADING), m_titles ? m_titles->loaded() : 0,
                 m_titles ? m_titles->total() : 0);
        g_font.draw(buf, kScreenW / 2, 320, 24, colors::text, 1);
        drawFooter("", tr(Str::HINT_TAB));
        return;
    }
    if (m_titles->state() == TitlesState::Error) {
        char buf[128];
        Result r = m_titles->lastResult();
        snprintf(buf, sizeof(buf), "%s : 0x%08X (module %u, description %u)", m_titles->errorWhere(), r,
                 R_MODULE(r), R_DESCRIPTION(r));
        g_font.draw(tr(Str::GAMES_ERROR), kScreenW / 2, 280, 28, colors::error, 1);
        g_font.draw(buf, kScreenW / 2, 330, 20, colors::dim, 1);
        drawFooter("", tr(Str::HINT_TAB));
        return;
    }

    const std::vector<GameInfo>& games = m_titles->games;
    if (games.empty()) {
        g_font.draw(tr(Str::GAMES_NONE), kScreenW / 2, 320, 24, colors::dim, 1);
        drawFooter("", tr(Str::HINT_TAB));
        return;
    }

    // --- Liste ---
    fill(0, kHeaderH, kLeftW, kColHeaderH, {44, 44, 52, 255});
    const int hy = kHeaderH + 4;
    g_font.draw(tr(Str::COL_GAME), kGameName, hy, 15, colors::dim);
    g_font.draw("NAND", kGameNandR, hy, 15, colors::dim, 2);
    g_font.draw("SD", kGameSdR, hy, 15, colors::dim, 2);
    g_font.draw(tr(Str::COL_TOTAL), kGameTotalR, hy, 15, colors::dim, 2);

    SDL_Rect clip{0, kRowsY, kLeftW, kScreenH - kFooterH - kRowsY};
    SDL_RenderSetClipRect(m_r, &clip);
    const int vis = visibleGameRows();
    for (int i = 0; i < vis + 1 && m_gameScroll + i < (int)games.size(); i++) {
        const int gi = m_gameScroll + i;
        const GameInfo& g = games[gi];
        const int y = kRowsY + i * kGameRowH;

        if (gi == m_gameSel) fill(0, y, kLeftW, kGameRowH, colors::select);
        else if (gi % 2) fill(0, y, kLeftW, kGameRowH, colors::rowAlt);
        fill(0, y, 4, kGameRowH, g.color); // repère de couleur (identique à la treemap)

        SDL_Rect ir{10, y + (kGameRowH - kGameIcon) / 2, kGameIcon, kGameIcon};
        if (SDL_Texture* t = m_titles->icon(m_r, gi)) SDL_RenderCopy(m_r, t, nullptr, &ir);
        else fill(ir.x, ir.y, ir.w, ir.h, colors::track);

        const int nameMax = kGameNandR - 80 - kGameName;
        g_font.draw(g.name, kGameName, y + 6, 16, colors::text, 0, nameMax);
        g_font.draw(g.publisher, kGameName, y + 29, 13, colors::dim, 0, nameMax);

        const int ty = y + 16;
        g_font.draw(g.total(kNand) ? formatSize(g.total(kNand)) : "—", kGameNandR, ty, kRowFont, colors::text, 2);
        g_font.draw(g.total(kSd) ? formatSize(g.total(kSd)) : "—", kGameSdR, ty, kRowFont, colors::text, 2);
        g_font.draw(formatSize(g.total()), kGameTotalR, ty, kRowFont, colors::text, 2);
    }
    SDL_RenderSetClipRect(m_r, nullptr);

    if ((int)games.size() > vis) {
        const int sy = kRowsY, sh = kScreenH - kFooterH - kRowsY;
        int th = sh * vis / (int)games.size();
        if (th < 20) th = 20;
        int tyb = sy + (sh - th) * m_gameScroll / ((int)games.size() - vis);
        fill(kLeftW - 6, sy, 4, sh, colors::rowAlt);
        fill(kLeftW - 6, tyb, 4, th, colors::dim);
    }
    fill(kLeftW, kHeaderH, 4, kScreenH - kHeaderH - kFooterH, colors::panel);

    // --- Détails du jeu sélectionné ---
    drawGameDetails(games[m_gameSel], m_gameSel);

    // --- Mini-treemap des jeux ---
    g_font.draw(tr(Str::GAMES_MAP), kGamesMap.x, kGamesMap.y - 26, 16, colors::dim);
    fill(kGamesMap.x, kGamesMap.y, kGamesMap.w, kGamesMap.h, {18, 18, 22, 255});
    for (size_t i = 0; i < m_gameRects.size(); i++) {
        const SDL_FRect& f = m_gameRects[i];
        int x0 = (int)(f.x + 0.5f), y0 = (int)(f.y + 0.5f);
        int x1 = (int)(f.x + f.w + 0.5f), y1 = (int)(f.y + f.h + 0.5f);
        if (x1 - x0 < 2 || y1 - y0 < 2) continue;
        fill(x0, y0, x1 - x0 - 1, y1 - y0 - 1, games[i].color);
        // Icône du jeu au centre si le rectangle est assez grand
        int side = std::min(x1 - x0, y1 - y0) - 8;
        if (side > 96) side = 96;
        if (side >= 28) {
            if (SDL_Texture* t = m_titles->icon(m_r, (int)i)) {
                SDL_Rect ir{(x0 + x1) / 2 - side / 2, (y0 + y1) / 2 - side / 2, side, side};
                SDL_RenderCopy(m_r, t, nullptr, &ir);
            }
        }
    }
    if (m_gameSel < (int)m_gameRects.size()) {
        const SDL_FRect& f = m_gameRects[m_gameSel];
        if (f.w > 0) {
            SDL_Rect o{(int)(f.x + 0.5f), (int)(f.y + 0.5f), (int)(f.w + 0.5f), (int)(f.h + 0.5f)};
            SDL_SetRenderDrawColor(m_r, 255, 255, 255, 255);
            SDL_RenderDrawRect(m_r, &o);
            SDL_Rect o2{o.x + 1, o.y + 1, o.w - 2, o.h - 2};
            SDL_RenderDrawRect(m_r, &o2);
        }
    }

    // --- Barre du bas : totaux ---
    uint64_t nand = 0, sd = 0;
    for (const GameInfo& g : games) { nand += g.total(kNand); sd += g.total(kSd); }
    std::string left = trf(Str::GAMES_FOOT, formatCount(games.size()).c_str(), formatSize(nand).c_str(),
                           formatSize(sd).c_str(), formatSize(nand + sd).c_str());
    drawFooter(left, tr(Str::HINT_GAMES));
}

void UI::drawGameDetails(const GameInfo& g, int index) {
    const int x = kRightX + 20;
    int y = kHeaderH + 16;
    SDL_Rect ir{x, y, 128, 128};
    if (SDL_Texture* t = m_titles->icon(m_r, index)) SDL_RenderCopy(m_r, t, nullptr, &ir);
    else fill(ir.x, ir.y, ir.w, ir.h, colors::track);

    const int tx = x + 146, tw = kScreenW - tx - 16;
    g_font.draw(g.name, tx, y + 4, 24, colors::text, 0, tw);
    g_font.draw(g.publisher, tx, y + 40, 17, colors::dim, 0, tw);
    char id[40];
    snprintf(id, sizeof(id), "ID %016lX", g.appId);
    g_font.draw(id, tx, y + 66, 15, colors::dim);
    fill(tx, y + 96, 26, 14, g.color);
    g_font.draw(trf(Str::GAME_TOTAL, formatSize(g.total()).c_str()), tx + 36, y + 93, 17, colors::text);

    // Tableau : jeu de base / mise à jour / DLC × NAND / SD
    y += 148;
    const int c0 = x, c1 = x + 300, c2 = x + 420, c3 = kScreenW - 24;
    g_font.draw("NAND", c1, y, 15, colors::dim, 2);
    g_font.draw("SD", c2, y, 15, colors::dim, 2);
    g_font.draw(tr(Str::COL_TOTAL), c3, y, 15, colors::dim, 2);
    y += 24;
    auto line = [&](const char* label, const uint64_t v[2]) {
        g_font.draw(label, c0, y, 16, colors::text);
        g_font.draw(v[kNand] ? formatSize(v[kNand]) : "—", c1, y, 16, colors::text, 2);
        g_font.draw(v[kSd] ? formatSize(v[kSd]) : "—", c2, y, 16, colors::text, 2);
        g_font.draw(formatSize(v[kNand] + v[kSd]), c3, y, 16, colors::text, 2);
        y += 24;
    };
    line(tr(Str::GAME_BASE), g.app);
    line(tr(Str::GAME_UPDATE), g.patch);
    line(tr(Str::GAME_DLC), g.addon);
}

void UI::drawScanProgress(Scanner& sc) {
    drawHeader(nullptr);

    const int cx = kScreenW / 2;
    bool finalizing = sc.state() == ScanState::Finalizing;
    g_font.draw(tr(finalizing ? Str::SCAN_FINALIZING : Str::SCAN_RUNNING), cx, 200, 36, colors::text, 1);

    char buf[256];
    snprintf(buf, sizeof(buf), tr(Str::SCAN_COUNTS), formatCount(sc.files()).c_str(),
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

    snprintf(buf, sizeof(buf), tr(Str::SCAN_TIME), sc.elapsedSeconds(), sc.errors());
    g_font.draw(buf, cx, 380, 20, colors::dim, 1);

    g_font.draw(sc.currentPath(), cx, 430, 18, colors::dim, 1, kScreenW - 80);

    drawFooter("", tr(Str::HINT_SCAN));
}

void UI::drawMessage(const char* title, const char* detail, SDL_Color color) {
    drawHeader(nullptr);
    g_font.draw(title, kScreenW / 2, 280, 32, color, 1);
    if (detail && *detail) g_font.draw(detail, kScreenW / 2, 340, 20, colors::dim, 1, kScreenW - 80);
    drawFooter("", tr(Str::HINT_MESSAGE));
}
