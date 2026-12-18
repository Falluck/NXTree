// scanner.h — Parcours de la carte SD dans un thread séparé (API fs native de libnx)
#pragma once

#include <switch.h>
#include <atomic>
#include <string>

#include "tree.h"

enum class ScanState : int {
    Idle,       // aucun scan lancé
    Scanning,   // parcours des dossiers en cours
    Finalizing, // agrégation des tailles et tri
    Done,       // terminé, l'arbre est utilisable
    Cancelled,  // annulé par l'utilisateur (l'arbre est vidé)
    Error,      // erreur fatale (voir lastResult)
};

class Scanner {
public:
    // Lance le scan de la SD dans `tree` (qui est vidé au préalable).
    Result start(Tree* tree);
    // Demande l'arrêt du scan (B).
    void cancel() { m_cancel = true; }
    // Attend la fin du thread et le libère. À appeler avant de relancer ou de quitter.
    void join();

    ScanState state() const { return (ScanState)m_state.load(); }
    bool running() const { auto s = state(); return s == ScanState::Scanning || s == ScanState::Finalizing; }

    // Progression (lisible depuis le thread de l'interface)
    uint64_t files() const { return m_files; }
    uint64_t dirs() const { return m_dirs; }
    uint64_t bytes() const { return m_bytes; }
    uint32_t errors() const { return m_errors; }
    Result lastResult() const { return m_lastResult; }
    double elapsedSeconds() const;
    std::string currentPath();

private:
    static void threadEntry(void* arg);
    void run();
    void setCurrentPath(const char* p);

    Tree* m_tree = nullptr;
    Thread m_thread{};
    bool m_threadActive = false;

    std::atomic<int> m_state{(int)ScanState::Idle};
    std::atomic<bool> m_cancel{false};
    std::atomic<uint64_t> m_files{0}, m_dirs{0}, m_bytes{0};
    std::atomic<uint32_t> m_errors{0};
    Result m_lastResult = 0;
    std::atomic<u64> m_startTick{0}, m_endTick{0};

    Mutex m_pathMutex{};
    char m_curPath[FS_MAX_PATH] = "/";
};
