// ui.h — Interface : barre du haut, panneau arborescence, panneau de droite, barre du bas, entrées
#pragma once

#include <SDL2/SDL.h>
#include <switch.h>

#include <vector>

#include "deleter.h"
#include "extensions.h"
#include "scanner.h"
#include "titles.h"
#include "tree.h"
#include "treemap.h"

static constexpr int kScreenW = 1280;
static constexpr int kScreenH = 720;

// Palette de l'interface
namespace colors {
static constexpr SDL_Color bg       {24, 24, 28, 255};
static constexpr SDL_Color panel    {36, 36, 42, 255};
static constexpr SDL_Color rowAlt   {30, 30, 35, 255};
static constexpr SDL_Color select   {45, 85, 150, 255};
static constexpr SDL_Color text     {235, 235, 240, 255};
static constexpr SDL_Color dim      {150, 150, 160, 255};
static constexpr SDL_Color accent   {70, 140, 230, 255};
static constexpr SDL_Color folder   {230, 190, 90, 255};
static constexpr SDL_Color track    {60, 60, 70, 255};
static constexpr SDL_Color warning  {255, 170, 60, 255};
static constexpr SDL_Color error    {235, 80, 80, 255};
}

// Répétition automatique des touches maintenues (navigation dans les listes)
class KeyRepeat {
public:
    // Retourne les touches « actives » cette image : appui initial, puis répétition
    // après un délai tant que la touche reste maintenue.
    u64 update(u64 down, u64 held, u64 mask);
private:
    u64 m_key = 0;
    int m_frames = 0;
};

// Fenêtres modales du menu contextuel (touche -)
enum class Modal : int { None, Menu, Confirm, Deleting, Result };

// Onglets (L / R)
enum class Tab : int { Browser = 0, Extensions = 1, Games = 2, Count = 3 };

// Applique le réglage de langue (repli sur l'anglais si la police n'a pas le cyrillique).
void applyLanguageSetting();

class UI {
public:
    void init(SDL_Renderer* r, bool appletMode);
    void exit();

    // Jeux installés (chargés en arrière-plan)
    void setTitles(Titles* titles) { m_titles = titles; m_map.setTitles(titles); }
    // À appeler quand le chargement des jeux se termine : recolore la treemap par jeu.
    void onTitlesReady(Tree& tree, bool scanDone);

    // À appeler une fois quand un scan se termine : réinitialise la vue.
    void onScanDone(Tree& tree);
    // Gestion des entrées sur l'écran de navigation.
    // stickR : stick droit (curseur de la treemap) ; touch : état de l'écran tactile.
    void handleInput(Tree& tree, u64 down, u64 held, HidAnalogStickState stickR,
                     const HidTouchScreenState& touch);

    // Vrai quand une fenêtre modale (menu, confirmation, suppression) est ouverte.
    bool busy() const { return m_modal != Modal::None; }
    // Menu, confirmation et suppression : dessinés par-dessus l'écran.
    void drawModal(Tree& tree);

    // Fenêtre d'avertissement (mode applet) affichée au démarrage par-dessus l'écran.
    // Retourne vrai si l'entrée a été consommée (la fenêtre est ouverte).
    bool handleNotice(u64 down);
    void drawNotice();

    void drawScanProgress(Scanner& sc);
    void drawBrowser(Tree& tree, Scanner& sc);
    void drawMessage(const char* title, const char* detail, SDL_Color color);

private:
    struct Row {
        uint32_t node;
        uint16_t depth;
    };

    // Rendu
    void fill(int x, int y, int w, int h, SDL_Color c);
    void drawHeader(Tree* tree);
    void drawFooter(const std::string& left, const char* hint);
    void drawTreePanel(Tree& tree);
    void drawMapPanel(Tree& tree);
    int drawTabs(); // retourne l'abscisse de fin des onglets
    void drawExtPanel(Tree& tree);
    void drawGamesTab();
    void drawGameDetails(const GameInfo& g, int index);
    void handleGamesInput(u64 down, u64 held, const HidTouchScreenState& touch);
    void selectGame(int index);
    int visibleGameRows() const;
    void layoutGamesMap();
    int ncaGame(const Tree& tree, uint32_t node, bool includeChunks) const;

    // Menu contextuel et suppression
    enum class MenuAction : int { Delete, DeleteGame, ArchiveGame, Zoom, Cluster, Language, Close };
    struct MenuItem {
        std::string label;
        MenuAction action;
        bool enabled;
    };
    void openMenu(Tree& tree);
    void handleModal(Tree& tree, u64 down, u64 held);
    void runMenuAction(Tree& tree, MenuAction action);
    void cycleCluster(Tree& tree);
    void cycleLanguage(Tree& tree);
    std::string languageLabel() const;
    void applyDeletion(Tree& tree);
    void applyGameDeletion(Tree& tree);
    void addGameMenuItems(int game);
    void drawBox(int w, int h, SDL_Color border, int& x, int& y);

    // Onglets
    void switchTab(Tree& tree, int delta);
    void handleBrowserInput(Tree& tree, u64 down, u64 held);
    void handleExtInput(Tree& tree, u64 down, u64 held);
    void selectExt(Tree& tree, int index);
    void updateHighlight(Tree& tree);

    void handleTouch(Tree& tree, const HidTouchScreenState& touch);
    void handleCursor(Tree& tree, HidAnalogStickState stickR);
    void zoom(Tree& tree);
    void selectFromMap(Tree& tree, uint32_t node);
    void drawExpander(int x, int y, bool expanded);

    // Arborescence
    void rebuildRows(Tree& tree);
    void selectNode(Tree& tree, uint32_t node);
    void moveSelection(int delta);
    void ensureVisible();
    int visibleRows() const;
    uint32_t selectedNode() const { return m_rows.empty() ? 0 : m_rows[m_sel].node; }

    SDL_Renderer* m_r = nullptr;
    bool m_applet = false;
    bool m_notice = false;      // fenêtre d'avertissement ouverte
    double m_scanSeconds = 0;   // durée du dernier scan (barre du haut)

    std::vector<Row> m_rows;          // lignes visibles (dossiers dépliés aplatis)
    std::vector<uint8_t> m_expanded;  // état déplié par nœud
    int m_sel = 0;                    // ligne sélectionnée
    int m_scroll = 0;                 // première ligne affichée
    KeyRepeat m_repeat;

    Tab m_tab = Tab::Browser;

    // Menu contextuel / suppression
    Modal m_modal = Modal::None;
    std::vector<MenuItem> m_menu;
    int m_menuSel = 0;
    uint32_t m_menuNode = 0;        // élément visé par le menu
    int m_menuGame = -1;            // jeu visé par le menu (-1 : aucun)
    MenuAction m_pending = MenuAction::Close; // action en attente de confirmation
    const char* m_protectReason = nullptr;
    bool m_confirmDelete = false;   // bouton choisi dans la confirmation (faux = Annuler)
    Deleter m_deleter;
    std::string m_resultTitle, m_resultDetail;
    bool m_resultOk = false;
    std::vector<uint32_t> m_tmpChildren;

    // Onglet Extensions
    std::vector<ExtStat> m_exts;
    int m_extSel = 0;
    int m_extScroll = 0;

    // Onglet Jeux installés
    Titles* m_titles = nullptr;
    int m_gameSel = 0;
    int m_gameScroll = 0;
    std::vector<SDL_FRect> m_gameRects; // mini-treemap des jeux

    // Treemap
    Treemap m_map;
    float m_curX = 0, m_curY = 0;     // curseur du stick droit (coordonnées écran)
    bool m_cursorVisible = false;
    bool m_touching = false;          // un doigt était posé à l'image précédente
};
