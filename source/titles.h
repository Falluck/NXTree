// titles.h — Jeux installés (services ns et ncm), chargés dans un thread séparé
#pragma once

#include <SDL2/SDL.h>
#include <switch.h>

#include <atomic>
#include <string>
#include <unordered_map>
#include <vector>

// Index de stockage dans les tableaux de tailles
enum StorageIdx { kNand = 0, kSd = 1 };

struct GameInfo {
    u64 appId = 0;
    std::string name;
    std::string publisher;
    // Tailles par stockage [kNand / kSd] : jeu de base, mise à jour, contenus additionnels (DLC)
    uint64_t app[2] = {0, 0};
    uint64_t patch[2] = {0, 0};
    uint64_t addon[2] = {0, 0};
    uint64_t total(int s) const { return app[s] + patch[s] + addon[s]; }
    uint64_t total() const { return total(kNand) + total(kSd); }

    std::vector<uint8_t> iconRGBA;  // icône décodée (kIconSize x kIconSize, RGBA)
    SDL_Texture* iconTex = nullptr; // créée à la demande par le thread principal
    SDL_Color color{};              // couleur du jeu dans les treemaps
};

enum class TitlesState : int { Idle, Loading, Done, Error };

class Titles {
public:
    static constexpr int kIconSize = 128;

    // Initialise ns/ncm et lance le chargement en arrière-plan.
    void start();
    // Attend la fin du thread, libère les textures et ferme les services.
    void exit();

    TitlesState state() const { return (TitlesState)m_state.load(); }
    int loaded() const { return m_loaded; }
    int total() const { return m_total; }
    Result lastResult() const { return m_lastResult; }
    const char* errorWhere() const { return m_errorWhere; }

    // Disponible quand state() == Done : jeux triés par taille totale décroissante.
    std::vector<GameInfo> games;

    // Index du jeu propriétaire d'un fichier/dossier .nca de la SD, ou -1.
    int gameForNca(const char* name) const;

    // Après une suppression via ns : retire le jeu de la liste (archive = faux), ou remet ses
    // tailles à zéro (archive = vrai, le jeu reste installé sous forme d'icône).
    void onGameDeleted(int index, bool archive);

    // Texture de l'icône (créée au premier appel). nullptr si pas d'icône.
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

    // Identifiant de contenu (32 caractères hexadécimaux) -> index du jeu
    std::unordered_map<std::string, int> m_ncaToGame;
};

// Couleur stable et bien distincte pour un jeu (teinte dérivée de son identifiant).
SDL_Color gameColor(u64 appId);
