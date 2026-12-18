// tree.cpp — Tree construction, aggregation and sorting
#include "tree.h"

#include "i18n.h"

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <malloc.h>

// Heap bounds provided by libnx / libsysbase
extern "C" char* fake_heap_start;
extern "C" char* fake_heap_end;

size_t heapTotal() { return (size_t)(fake_heap_end - fake_heap_start); }
size_t heapUsed() { return (size_t)mallinfo().uordblks; }

const char* StringPool::add(const char* s, size_t len) {
    size_t need = len + 1;
    if (need > kChunk) need = kChunk, len = kChunk - 1; // abnormally long name: truncated
    if (m_pos + need > kChunk) {
        m_chunks.emplace_back(new char[kChunk]);
        m_pos = 0;
    }
    char* dst = m_chunks.back().get() + m_pos;
    memcpy(dst, s, len);
    dst[len] = '\0';
    m_pos += need;
    m_used += need;
    return dst;
}

void StringPool::clear() {
    m_chunks.clear();
    m_chunks.shrink_to_fit();
    m_pos = kChunk;
    m_used = 0;
}

void Tree::clear() {
    std::deque<Node>().swap(nodes); // actually frees the memory
    names.clear();
    totalSpace = freeSpace = 0;
    errors = 0;
    truncated = false;
}

uint32_t Tree::addNode(const char* name, size_t nameLen, uint32_t parent, bool isDir, uint64_t size) {
    Node n{};
    n.name = names.add(name, nameLen);
    n.size = isDir ? 0 : size;
    n.alloc = isDir ? 0 : roundAlloc(size);
    n.parent = parent;
    n.firstChild = kNoNode;
    n.isDir = isDir ? 1 : 0;
    nodes.push_back(n);
    return (uint32_t)(nodes.size() - 1);
}

void Tree::finalize() {
    const uint32_t count = (uint32_t)nodes.size();
    if (count == 0) return;

    // 1) Size propagation: children have a higher index than their parent,
    //    so when iterating backwards, each node is complete before being added.
    for (uint32_t i = count - 1; i > 0; i--) {
        const Node& c = nodes[i];
        Node& p = nodes[c.parent];
        p.size  += c.size;
        p.alloc += c.alloc;
        if (c.isDir) {
            p.files += c.files;
            p.dirs  += c.dirs + 1;
        } else {
            p.files += 1;
        }
    }

    // 2) Sorts the children of each folder by decreasing size.
    //    Moving a folder node does not move its block of children: it is then
    //    enough to fix the "parent" field of its children.
    for (uint32_t i = 0; i < count; i++) {
        Node& d = nodes[i];
        if (!d.isDir || d.childCount < 2) continue;
        auto first = nodes.begin() + d.firstChild;
        auto last = first + d.childCount;
        std::sort(first, last, [](const Node& a, const Node& b) {
            if (a.size != b.size) return a.size > b.size;
            return strcasecmp(a.name, b.name) < 0;
        });
        for (uint32_t k = d.firstChild; k < d.firstChild + d.childCount; k++) {
            const Node& c = nodes[k];
            if (!c.isDir) continue;
            for (uint32_t g = 0; g < c.childCount; g++) nodes[c.firstChild + g].parent = k;
        }
    }
}

void Tree::setClusterSize(uint32_t size) {
    clusterSize = size;
    const uint32_t count = (uint32_t)nodes.size();
    if (count == 0) return;
    for (uint32_t i = 0; i < count; i++) {
        Node& n = nodes[i];
        n.alloc = (n.isDir || n.deleted) ? 0 : roundAlloc(n.size);
    }
    // Children always have a higher index than their parent (sorting only permutes
    // within a block of siblings): a single backward pass is enough.
    for (uint32_t i = count - 1; i > 0; i--)
        if (!nodes[i].deleted) nodes[nodes[i].parent].alloc += nodes[i].alloc;
}

void Tree::removeNode(uint32_t idx) {
    if (idx == 0 || idx >= nodes.size() || nodes[idx].deleted) return;
    const Node& n = nodes[idx];

    // 1) Subtracts its totals from all ancestors
    const uint64_t size = n.size, alloc = n.alloc;
    const uint32_t files = n.isDir ? n.files : 1;
    const uint32_t dirs = n.isDir ? n.dirs + 1 : 0;
    for (uint32_t p = n.parent; p != kNoNode; p = nodes[p].parent) {
        Node& a = nodes[p];
        a.size -= size;
        a.alloc -= alloc;
        a.files -= files;
        a.dirs -= dirs;
    }

    // 2) Marks the node and all its contents (iterative walk over the child blocks)
    std::vector<uint32_t> stack{idx};
    while (!stack.empty()) {
        uint32_t i = stack.back();
        stack.pop_back();
        Node& d = nodes[i];
        d.deleted = 1;
        if (d.isDir && d.firstChild != kNoNode)
            for (uint32_t c = 0; c < d.childCount; c++) stack.push_back(d.firstChild + c);
    }
}

void Tree::liveChildren(uint32_t idx, std::vector<uint32_t>& out) const {
    out.clear();
    const Node& d = nodes[idx];
    if (!d.isDir || d.firstChild == kNoNode) return;
    bool sorted = true;
    for (uint32_t c = d.firstChild; c < d.firstChild + d.childCount; c++) {
        if (nodes[c].deleted) continue;
        if (!out.empty() && nodes[c].size > nodes[out.back()].size) sorted = false;
        out.push_back(c);
    }
    // After a deletion, folder sizes may have changed: re-sort if needed
    if (!sorted)
        std::stable_sort(out.begin(), out.end(),
                         [this](uint32_t a, uint32_t b) { return nodes[a].size > nodes[b].size; });
}

std::string Tree::path(uint32_t idx) const {
    if (idx == 0 || idx >= nodes.size()) return "/";
    std::vector<const char*> parts;
    for (uint32_t i = idx; i != 0 && i != kNoNode; i = nodes[i].parent) parts.push_back(nodes[i].name);
    std::string p;
    for (auto it = parts.rbegin(); it != parts.rend(); ++it) {
        p += '/';
        p += *it;
    }
    return p;
}

std::string formatSize(uint64_t bytes) {
    char buf[32];
    if (bytes < 1024) {
        snprintf(buf, sizeof(buf), "%llu %s", (unsigned long long)bytes, sizeUnit(0));
        return buf;
    }
    double v = (double)bytes;
    int u = 0;
    while (v >= 1024.0 && u < 4) { v /= 1024.0; u++; }
    snprintf(buf, sizeof(buf), v < 10 ? "%.2f %s" : (v < 100 ? "%.1f %s" : "%.0f %s"), v, sizeUnit(u));
    // Decimal separator of the current language
    const char sep = decimalSeparator();
    for (char* c = buf; *c; c++) if (*c == '.') *c = sep;
    return buf;
}

std::string formatCount(uint64_t n) {
    std::string s = std::to_string(n);
    std::string out;
    const char* sep = thousandsSeparator();
    for (size_t i = 0; i < s.size(); i++) {
        // Thousands separator every 3 digits, starting from the right
        if (i > 0 && (s.size() - i) % 3 == 0) out += sep;
        out += s[i];
    }
    return out;
}
