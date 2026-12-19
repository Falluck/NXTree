// ui.h — UI: top bar, tree panel, right panel, bottom bar, input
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

// UI palette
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

// Auto-repeat of held buttons (list navigation)
class KeyRepeat {
public:
    // Returns the "active" buttons this frame: initial press, then repeat
    // after a delay as long as the button stays held.
    u64 update(u64 down, u64 held, u64 mask);
private:
    u64 m_key = 0;
    int m_frames = 0;
};

// Modal windows of the context menu (- button)
enum class Modal : int { None, Menu, Confirm, Deleting, Result };

// Tabs (L / R)
enum class Tab : int { Browser = 0, Extensions = 1, Games = 2, Count = 3 };

// Applies the language setting (falls back to English if the font has no Cyrillic).
void applyLanguageSetting();

class UI {
public:
    void init(SDL_Renderer* r, bool appletMode);
    void exit();

    // Installed games (loaded in the background)
    void setTitles(Titles* titles) { m_titles = titles; m_map.setTitles(titles); }
    // Call when the games finish loading: recolors the treemap per game.
    void onTitlesReady(Tree& tree, bool scanDone);

    // Call once when a scan finishes: resets the view.
    void onScanDone(Tree& tree);
    // Input handling on the browsing screen.
    // stickR: right stick (treemap cursor); touch: touch screen state.
    void handleInput(Tree& tree, u64 down, u64 held, HidAnalogStickState stickR,
                     const HidTouchScreenState& touch);

    // True when a modal window (menu, confirmation, deletion) is open.
    bool busy() const { return m_modal != Modal::None; }
    // Menu, confirmation and deletion: drawn on top of the screen.
    void drawModal(Tree& tree);

    // Warning window (applet mode) shown at startup on top of the screen.
    // Returns true if the input was consumed (the window is open).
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

    // Rendering
    void fill(int x, int y, int w, int h, SDL_Color c);
    void drawHeader(Tree* tree);
    void drawFooter(const std::string& left, const char* hint);
    void drawTreePanel(Tree& tree);
    void drawMapPanel(Tree& tree);
    int drawTabs(); // returns the x coordinate where the tabs end
    void drawExtPanel(Tree& tree);
    void drawGamesTab();
    void drawGameDetails(const GameInfo& g, int index);
    void handleGamesInput(u64 down, u64 held, const HidTouchScreenState& touch);
    void selectGame(int index);
    int visibleGameRows() const;
    void layoutGamesMap();
    int ncaGame(const Tree& tree, uint32_t node, bool includeChunks) const;

    // Context menu and deletion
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
    void cycleLanguage(Tree& tree, int step = 1);
    std::string languageLabel() const;
    void applyDeletion(Tree& tree);
    void applyGameDeletion(Tree& tree);
    void addGameMenuItems(int game);
    void drawBox(int w, int h, SDL_Color border, int& x, int& y);

    // Tabs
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

    // Tree
    void rebuildRows(Tree& tree);
    void selectNode(Tree& tree, uint32_t node);
    void moveSelection(int delta);
    void ensureVisible();
    int visibleRows() const;
    uint32_t selectedNode() const { return m_rows.empty() ? 0 : m_rows[m_sel].node; }

    SDL_Renderer* m_r = nullptr;
    bool m_applet = false;
    bool m_notice = false;      // warning window open
    double m_scanSeconds = 0;   // duration of the last scan (top bar)

    std::vector<Row> m_rows;          // visible rows (expanded folders flattened)
    std::vector<uint8_t> m_expanded;  // expanded state per node
    int m_sel = 0;                    // selected row
    int m_scroll = 0;                 // first displayed row
    KeyRepeat m_repeat;

    Tab m_tab = Tab::Browser;

    // Context menu / deletion
    Modal m_modal = Modal::None;
    std::vector<MenuItem> m_menu;
    int m_menuSel = 0;
    uint32_t m_menuNode = 0;        // item targeted by the menu
    int m_menuGame = -1;            // game targeted by the menu (-1: none)
    MenuAction m_pending = MenuAction::Close; // action waiting for confirmation
    const char* m_protectReason = nullptr;
    bool m_confirmDelete = false;   // button chosen in the confirmation (false = Cancel)
    Deleter m_deleter;
    std::string m_resultTitle, m_resultDetail;
    bool m_resultOk = false;
    std::vector<uint32_t> m_tmpChildren;

    // Extensions tab
    std::vector<ExtStat> m_exts;
    int m_extSel = 0;
    int m_extScroll = 0;

    // Installed games tab
    Titles* m_titles = nullptr;
    int m_gameSel = 0;
    int m_gameScroll = 0;
    std::vector<SDL_FRect> m_gameRects; // games mini-treemap

    // Treemap
    Treemap m_map;
    float m_curX = 0, m_curY = 0;     // right stick cursor (screen coordinates)
    bool m_cursorVisible = false;
    bool m_touching = false;          // a finger was down on the previous frame
};
