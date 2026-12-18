// titles.h — Installed games (ns and ncm services), loaded in a separate thread
#pragma once

#include <SDL2/SDL.h>
#include <switch.h>

#include <atomic>
#include <string>
#include <unordered_map>
#include <vector>

// Storage index in the size arrays
enum StorageIdx { kNand = 0, kSd = 1 };

struct GameInfo {
    u64 appId = 0;
    std::string name;
    std::string publisher;
    // Sizes per storage [kNand / kSd]: base game, update, add-on content (DLC)
    uint64_t app[2] = {0, 0};
    uint64_t patch[2] = {0, 0};
    uint64_t addon[2] = {0, 0};
    uint64_t total(int s) const { return app[s] + patch[s] + addon[s]; }
    uint64_t total() const { return total(kNand) + total(kSd); }

    std::vector<uint8_t> iconRGBA;  // decoded icon (kIconSize x kIconSize, RGBA)
    SDL_Texture* iconTex = nullptr; // created on demand by the main thread
    SDL_Color color{};              // color of the game in the treemaps
};

enum class TitlesState : int { Idle, Loading, Done, Error };

class Titles {
public:
    static constexpr int kIconSize = 128;

    // Initializes ns/ncm and starts loading in the background.
    void start();
    // Waits for the thread to finish, frees the textures and closes the services.
    void exit();

    TitlesState state() const { return (TitlesState)m_state.load(); }
    int loaded() const { return m_loaded; }
    int total() const { return m_total; }
    Result lastResult() const { return m_lastResult; }
    const char* errorWhere() const { return m_errorWhere; }

    // Available when state() == Done: games sorted by decreasing total size.
    std::vector<GameInfo> games;

    // Index of the game owning a .nca file/folder on the SD card, or -1.
    int gameForNca(const char* name) const;

    // After a deletion through ns: removes the game from the list (archive = false), or resets its
    // sizes to zero (archive = true, the game stays installed as an icon).
    void onGameDeleted(int index, bool archive);

    // Icon texture (created on first call). nullptr if there is no icon.
    SDL_Texture* icon(SDL_Renderer* r, int index);

private:
    static void threadEntry(void* arg);
    void run();
    void loadGames();
    void loadNcaMap();

    Thread m_thread{};
    bool m_threadActive = false;
    bool m_nsOk = false, m_ncmOk = false;
    std::atomic<int> m_state{(int)TitlesState::Idle};
    std::atomic<int> m_loaded{0}, m_total{0};
    Result m_lastResult = 0;
    const char* m_errorWhere = "";

    // Content identifier (32 hexadecimal characters) -> game index
    std::unordered_map<std::string, int> m_ncaToGame;
};

// Stable and clearly distinct color for a game (hue derived from its identifier).
SDL_Color gameColor(u64 appId);
