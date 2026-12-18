// deleter.h — Deletes a file or folder from the SD card in a separate thread,
// and protection rules for critical paths.
#pragma once

#include <switch.h>

#include <atomic>
#include <string>

enum class DeleteState : int { Idle, Running, Done, Error };

class Deleter {
public:
    // Starts the deletion (recursive for a folder). Returns false if a thread is already running.
    bool start(const std::string& path, bool isDir);
    // Deletes a game through the ns service, like System Settings > Data Management:
    // archive = false: "Delete Software" (nsDeleteApplicationCompletely);
    // archive = true: "Archive Software" (nsDeleteApplicationEntity, the icon stays).
    // In both cases, save data is kept by the system.
    bool startApplication(u64 appId, bool archive);
    // Waits for the thread to finish (call before exiting).
    void join();
    // Resets the state to Idle after the result has been read.
    void reset();

    DeleteState state() const { return (DeleteState)m_state.load(); }
    Result lastResult() const { return m_result; }
    // SD free space read again after the deletion (0 if unknown).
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
    u64 m_appId = 0;          // non-zero: deletion of a game through ns
    bool m_archive = false;
    Result m_result = 0;
    uint64_t m_freeSpace = 0;
    u64 m_startTick = 0;
    std::atomic<u64> m_endTick{0};
};

// Reason why a path cannot be deleted, or nullptr if it is allowed.
const char* deleteProtectionReason(const std::string& path, bool isDir);
