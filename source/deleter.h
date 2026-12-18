// deleter.h — Suppression d'un fichier ou d'un dossier de la SD dans un thread séparé,
// et règles de protection des chemins critiques.
#pragma once

#include <switch.h>

#include <atomic>
#include <string>

enum class DeleteState : int { Idle, Running, Done, Error };

class Deleter {
public:
    // Lance la suppression (récursive pour un dossier). Retourne faux si un thread tourne déjà.
    bool start(const std::string& path, bool isDir);
    // Supprime un jeu via le service ns, comme Paramètres > Gestion des données :
    // archive = faux : « Supprimer le logiciel » (nsDeleteApplicationCompletely) ;
    // archive = vrai : « Archiver le logiciel » (nsDeleteApplicationEntity, l'icône reste).
    // Dans les deux cas, les sauvegardes sont conservées par le système.
    bool startApplication(u64 appId, bool archive);
    // Attend la fin du thread (à appeler avant de quitter).
    void join();
    // Remet l'état à Idle après lecture du résultat.
    void reset();

    DeleteState state() const { return (DeleteState)m_state.load(); }
    Result lastResult() const { return m_result; }
    // Espace libre de la SD relu après la suppression (0 si inconnu).
    uint64_t freeSpace() const { return m_freeSpace; }
    double elapsedSeconds() const;

private:
    static void threadEntry(void* arg);
    void run();
    bool launch();

    Thread m_thread{};
    bool m_threadActive = false;
    std::atomic<int> m_state{(int)DeleteState::Idle};
    std::string m_path;
    bool m_isDir = false;
    u64 m_appId = 0;          // non nul : suppression d'un jeu via ns
    bool m_archive = false;
    Result m_result = 0;
    uint64_t m_freeSpace = 0;
    u64 m_startTick = 0;
    std::atomic<u64> m_endTick{0};
};

// Raison pour laquelle un chemin ne peut pas être supprimé, ou nullptr s'il est autorisé.
const char* deleteProtectionReason(const std::string& path, bool isDir);
