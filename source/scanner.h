// scanner.h — Traversal of the SD card in a separate thread (native libnx fs API)
#pragma once

#include <switch.h>
#include <atomic>
#include <string>

#include "tree.h"

enum class ScanState : int {
    Idle,       // no scan started
    Scanning,   // folder traversal in progress
    Finalizing, // size aggregation and sorting
    Done,       // finished, the tree is usable
    Cancelled,  // cancelled by the user (the tree is cleared)
    Error,      // fatal error (see lastResult)
};

class Scanner {
public:
    // Starts scanning the SD card into `tree` (which is cleared first).
    Result start(Tree* tree);
    // Requests the scan to stop (B).
    void cancel() { m_cancel = true; }
    // Waits for the thread to finish and frees it. Call before restarting or exiting.
    void join();

    ScanState state() const { return (ScanState)m_state.load(); }
    bool running() const { auto s = state(); return s == ScanState::Scanning || s == ScanState::Finalizing; }

    // Progress (readable from the UI thread)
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
