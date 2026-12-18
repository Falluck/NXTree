// tree.h — Tree of the SD card files/folders, compact in memory.
//
// Layout:
//  - All nodes live in a std::deque (no copying when it grows,
//    unlike std::vector) and reference each other by 32-bit index.
//  - The children of a folder occupy a CONTIGUOUS block [firstChild, firstChild + childCount).
//    This comes naturally: the scanner reads a whole folder before moving to the next one.
//  - A child always has a higher index than its parent, which allows sizes to be
//    propagated in a single pass in decreasing order.
//  - Names are stored in a string pool (256 KiB blocks).
#pragma once

#include <cstdint>
#include <deque>
#include <memory>
#include <string>
#include <vector>

static constexpr uint32_t kNoNode = 0xFFFFFFFF;

struct Node {
    const char* name;     // points into the string pool
    uint64_t size;        // cumulative real size (bytes)
    uint64_t alloc;       // cumulative allocated size (rounded up to the cluster)
    uint32_t parent;      // parent index (kNoNode for the root)
    uint32_t firstChild;  // index of the first child (contiguous block)
    uint32_t childCount;  // number of direct children
    uint32_t files;       // number of contained files (recursive)
    uint32_t dirs;        // number of contained subfolders (recursive)
    uint8_t  isDir;
    uint8_t  error;       // 1 = unreadable folder
    uint8_t  deleted;     // 1 = deleted from NXTree (ignored everywhere, along with its contents)
};

// String pool: allocates in large blocks to avoid thousands of small allocations.
class StringPool {
public:
    const char* add(const char* s, size_t len);
    void clear();
    size_t bytesUsed() const { return m_used; }
private:
    static constexpr size_t kChunk = 256 * 1024;
    std::vector<std::unique_ptr<char[]>> m_chunks;
    size_t m_pos = kChunk; // forces the allocation of a first block
    size_t m_used = 0;
};

class Tree {
public:
    std::deque<Node> nodes;
    StringPool names;

    uint64_t totalSpace = 0;   // SD card capacity
    uint64_t freeSpace = 0;    // SD card free space
    uint32_t clusterSize = 128 * 1024; // kept from one scan to the next
    uint32_t errors = 0;       // unreadable folders
    bool truncated = false;    // scan stopped for lack of memory (partial result)

    void clear();
    bool empty() const { return nodes.empty(); }
    Node& root() { return nodes[0]; }

    // Adds a node and returns its index.
    uint32_t addNode(const char* name, size_t nameLen, uint32_t parent, bool isDir, uint64_t size);

    // After the scan: propagates sizes/counters up to the parents,
    // then sorts the children of each folder by decreasing size.
    void finalize();

    // Removes a deleted node: marks it (with all its contents) and subtracts
    // its sizes and counters from all its ancestors.
    void removeNode(uint32_t idx);

    // Remaining children of a folder, sorted by decreasing size.
    void liveChildren(uint32_t idx, std::vector<uint32_t>& out) const;

    // Changes the cluster size and recomputes all allocated sizes.
    void setClusterSize(uint32_t size);

    // Full path of a node (e.g. "/switch/NXTree").
    std::string path(uint32_t idx) const;

    uint64_t roundAlloc(uint64_t size) const {
        return size == 0 ? 0 : ((size + clusterSize - 1) / clusterSize) * clusterSize;
    }
};

// Heap memory (newlib): total size and bytes currently allocated.
size_t heapTotal();
size_t heapUsed();

// Formats a size (units and decimal separator of the current language).
std::string formatSize(uint64_t bytes);
// Formats an integer with the thousands separator of the current language.
std::string formatCount(uint64_t n);
