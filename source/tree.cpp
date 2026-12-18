// tree.cpp — Construction, agrégation et tri de l'arbre
#include "tree.h"

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <malloc.h>

// Bornes du tas fournies par libnx / libsysbase
extern "C" char* fake_heap_start;
extern "C" char* fake_heap_end;

size_t heapTotal() { return (size_t)(fake_heap_end - fake_heap_start); }
size_t heapUsed() { return (size_t)mallinfo().uordblks; }

const char* StringPool::add(const char* s, size_t len) {
    size_t need = len + 1;
    if (need > kChunk) need = kChunk, len = kChunk - 1; // nom anormalement long : tronqué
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
    std::deque<Node>().swap(nodes); // libère réellement la mémoire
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

    // 1) Remontée des tailles : les enfants ont un index supérieur à leur parent,
    //    donc en parcourant à l'envers, chaque nœud est complet avant d'être ajouté.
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

    // 2) Tri des enfants de chaque dossier par taille décroissante.
    //    Déplacer un nœud dossier ne déplace pas son bloc d'enfants : il suffit
    //    ensuite de corriger le champ « parent » de ses enfants.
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
    for (uint32_t i = 0; i < count; i++) {
        Node& n = nodes[i];
        n.alloc = n.isDir ? 0 : roundAlloc(n.size);
    }
    // Les enfants ont toujours un index supérieur à leur parent (le tri ne permute
    // qu'à l'intérieur d'un bloc de frères) : un passage à rebours suffit.
    for (uint32_t i = count - 1; i > 0; i--) nodes[nodes[i].parent].alloc += nodes[i].alloc;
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
    static const char* units[] = {"o", "Kio", "Mio", "Gio", "Tio"};
    char buf[32];
    if (bytes < 1024) {
        snprintf(buf, sizeof(buf), "%llu o", (unsigned long long)bytes);
        return buf;
    }
    double v = (double)bytes;
    int u = 0;
    while (v >= 1024.0 && u < 4) { v /= 1024.0; u++; }
    // Virgule décimale à la française
    snprintf(buf, sizeof(buf), v < 10 ? "%.2f %s" : (v < 100 ? "%.1f %s" : "%.0f %s"), v, units[u]);
    for (char* c = buf; *c; c++) if (*c == '.') *c = ',';
    return buf;
}

std::string formatCount(uint64_t n) {
    std::string s = std::to_string(n);
    std::string out;
    for (size_t i = 0; i < s.size(); i++) {
        // Espace insécable (U+00A0, présente dans la police système) tous les 3 chiffres en partant de la droite
        if (i > 0 && (s.size() - i) % 3 == 0) out += "\xC2\xA0";
        out += s[i];
    }
    return out;
}
