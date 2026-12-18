// scanner.cpp — Iterative traversal of the SD card with fsFsOpenDirectory / fsDirRead.
// Read-only: no file is created, modified or deleted.
#include "scanner.h"

#include "i18n.h"

#include <algorithm>
#include <cstring>
#include <vector>

static constexpr size_t kEntriesPerRead = 256;      // entries read per fsDirRead call
static constexpr size_t kThreadStack = 128 * 1024;  // scan thread stack
static constexpr int kThreadPrio = 0x2C;            // same priority as the main thread
// Memory kept free for the UI (treemap, icons, textures): below it, the scan stops
static constexpr size_t kMemReserve = 48 * 1024 * 1024;

Result Scanner::start(Tree* tree) {
    join(); // makes sure no previous scan is still running

    m_tree = tree;
    m_tree->clear();
    m_cancel = false;
    m_files = 0;
    m_dirs = 0;
    m_bytes = 0;
    m_errors = 0;
    m_lastResult = 0;
    m_startTick = armGetSystemTick();
    m_endTick = 0;
    mutexInit(&m_pathMutex);
    setCurrentPath("/");
    m_state = (int)ScanState::Scanning;

    Result rc = threadCreate(&m_thread, threadEntry, this, nullptr, kThreadStack, kThreadPrio, -2);
    if (R_FAILED(rc)) {
        m_lastResult = rc;
        m_state = (int)ScanState::Error;
        return rc;
    }
    rc = threadStart(&m_thread);
    if (R_FAILED(rc)) {
        threadClose(&m_thread);
        m_lastResult = rc;
        m_state = (int)ScanState::Error;
        return rc;
    }
    m_threadActive = true;
    return 0;
}

void Scanner::join() {
    if (!m_threadActive) return;
    threadWaitForExit(&m_thread);
    threadClose(&m_thread);
    m_threadActive = false;
}

double Scanner::elapsedSeconds() const {
    u64 start = m_startTick;
    if (!start) return 0.0;
    u64 end = m_endTick ? (u64)m_endTick : armGetSystemTick();
    return (double)(end - start) / (double)armGetSystemTickFreq();
}

void Scanner::setCurrentPath(const char* p) {
    mutexLock(&m_pathMutex);
    strncpy(m_curPath, p, sizeof(m_curPath) - 1);
    m_curPath[sizeof(m_curPath) - 1] = '\0';
    mutexUnlock(&m_pathMutex);
}

std::string Scanner::currentPath() {
    mutexLock(&m_pathMutex);
    std::string s(m_curPath);
    mutexUnlock(&m_pathMutex);
    return s;
}

void Scanner::threadEntry(void* arg) {
    static_cast<Scanner*>(arg)->run();
}

void Scanner::run() {
    Tree& tree = *m_tree;

    FsFileSystem fs;
    Result rc = fsOpenSdCardFileSystem(&fs);
    if (R_FAILED(rc)) {
        m_lastResult = rc;
        m_endTick = armGetSystemTick();
        m_state = (int)ScanState::Error;
        return;
    }

    s64 total = 0, freeSp = 0;
    if (R_SUCCEEDED(fsFsGetTotalSpace(&fs, "/", &total))) tree.totalSpace = (uint64_t)total;
    if (R_SUCCEEDED(fsFsGetFreeSpace(&fs, "/", &freeSp))) tree.freeSpace = (uint64_t)freeSp;

    // Entry buffer on the heap (256 × 784 B ≈ 200 KiB: too big for the stack)
    std::vector<FsDirectoryEntry> entries(kEntriesPerRead);

    // Explicit stack: (folder index, full path)
    struct Pending { uint32_t idx; std::string path; };
    std::vector<Pending> stack;

    tree.addNode("", 0, kNoNode, true, 0); // root "/"
    stack.push_back({0, "/"});

    const size_t heapLimit = heapTotal() > kMemReserve ? heapTotal() - kMemReserve : 0;
    uint32_t dirsSinceCheck = 0;

    while (!stack.empty() && !m_cancel) {
        // Memory safeguard (checked every 64 folders): in applet mode especially, the heap
        // is limited. Unread folders stay empty: the partial tree remains consistent.
        if (++dirsSinceCheck >= 64) {
            dirsSinceCheck = 0;
            if (heapUsed() > heapLimit) {
                tree.truncated = true;
                break;
            }
        }

        Pending cur = std::move(stack.back());
        stack.pop_back();
        setCurrentPath(cur.path.c_str());

        FsDir dir;
        rc = fsFsOpenDirectory(&fs, cur.path.c_str(), FsDirOpenMode_ReadDirs | FsDirOpenMode_ReadFiles, &dir);
        if (R_FAILED(rc)) {
            // Unreadable folder: mark it and carry on
            tree.nodes[cur.idx].error = 1;
            m_errors++;
            continue;
        }

        // All children of this folder are appended in a row: contiguous block
        uint32_t first = (uint32_t)tree.nodes.size();
        uint32_t childCount = 0;
        size_t subdirStart = stack.size();

        while (!m_cancel) {
            s64 read = 0;
            rc = fsDirRead(&dir, &read, kEntriesPerRead, entries.data());
            if (R_FAILED(rc)) {
                tree.nodes[cur.idx].error = 1;
                m_errors++;
                break;
            }
            if (read <= 0) break;

            for (s64 i = 0; i < read; i++) {
                const FsDirectoryEntry& e = entries[i];
                size_t nameLen = strnlen(e.name, sizeof(e.name));
                bool isDir = (e.type == FsDirEntryType_Dir);
                uint64_t size = isDir ? 0 : (uint64_t)e.file_size;
                uint32_t idx = tree.addNode(e.name, nameLen, cur.idx, isDir, size);
                childCount++;

                if (isDir) {
                    m_dirs++;
                    std::string childPath = cur.path;
                    if (childPath.back() != '/') childPath += '/';
                    childPath.append(e.name, nameLen);
                    if (childPath.size() < FS_MAX_PATH - 1) {
                        stack.push_back({idx, std::move(childPath)});
                    } else {
                        tree.nodes[idx].error = 1; // path too long for the fs API
                        m_errors++;
                    }
                } else {
                    m_files++;
                    m_bytes += size;
                }
            }
        }
        fsDirClose(&dir);

        Node& d = tree.nodes[cur.idx];
        d.firstChild = childCount ? first : kNoNode;
        d.childCount = childCount;

        // Reverses the added subfolders to visit them in reading order
        std::reverse(stack.begin() + subdirStart, stack.end());
    }

    fsFsClose(&fs);
    tree.errors = m_errors;

    if (m_cancel) {
        tree.clear();
        m_endTick = armGetSystemTick();
        m_state = (int)ScanState::Cancelled;
        return;
    }

    m_state = (int)ScanState::Finalizing;
    setCurrentPath(tr(Str::SCAN_SORTING));
    tree.finalize();

    m_endTick = armGetSystemTick();
    m_state = (int)ScanState::Done;
}
