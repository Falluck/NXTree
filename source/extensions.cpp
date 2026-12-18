// extensions.cpp — Agrégation des tailles par extension
#include "extensions.h"

#include <algorithm>
#include <cstring>
#include <unordered_map>

#include "i18n.h"
#include "treemap.h"

const char* const kContentsKey = "\x01contents";

std::string extensionKey(const char* name, bool underContents) {
    return underContents ? std::string(kContentsKey) : fileExtension(name);
}

std::vector<ExtStat> computeExtensions(const Tree& tree) {
    std::vector<ExtStat> out;
    const uint32_t count = (uint32_t)tree.nodes.size();
    if (count == 0) return out;

    // Indicateur « sous Nintendo/Contents » propagé en un seul passage :
    // un parent a toujours un index inférieur à ses enfants.
    std::vector<uint8_t> contents(count, 0);
    std::unordered_map<std::string, size_t> index;

    for (uint32_t i = 1; i < count; i++) {
        const Node& n = tree.nodes[i];
        if (n.deleted) continue;
        contents[i] = contents[n.parent];
        if (n.isDir) {
            if (!contents[i] && strcmp(n.name, "Contents") == 0 &&
                strcmp(tree.nodes[n.parent].name, "Nintendo") == 0)
                contents[i] = 1;
            continue;
        }

        std::string key = extensionKey(n.name, contents[i]);
        auto it = index.find(key);
        size_t k;
        if (it == index.end()) {
            k = out.size();
            index.emplace(key, k);
            ExtStat e;
            e.key = key;
            if (key == kContentsKey) {
                e.label = tr(Str::EXT_CONTENTS);
                e.color = contentsColor();
            } else if (key.empty()) {
                e.label = tr(Str::EXT_NONE);
                e.color = extensionColor(key);
            } else {
                e.label = "." + key;
                e.color = extensionColor(key);
            }
            out.push_back(std::move(e));
        } else {
            k = it->second;
        }
        ExtStat& e = out[k];
        e.size += n.size;
        e.alloc += n.alloc;
        e.files++;
    }

    std::sort(out.begin(), out.end(), [](const ExtStat& a, const ExtStat& b) {
        if (a.size != b.size) return a.size > b.size;
        return a.label < b.label;
    });
    return out;
}
