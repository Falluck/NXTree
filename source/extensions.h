// extensions.h — Statistics per file extension ("Extensions" tab)
#pragma once

#include <SDL2/SDL.h>

#include <string>
#include <vector>

#include "tree.h"

// Special key grouping the files of Nintendo/Contents (same color as in the treemap)
extern const char* const kContentsKey;

struct ExtStat {
    std::string key;    // lowercase extension, "" (none) or kContentsKey
    std::string label;  // displayed text (in the current language at computation time)
    SDL_Color color;    // color used in the treemap
    uint64_t size = 0;
    uint64_t alloc = 0;
    uint32_t files = 0;
};

// Extension key of a file, taking Nintendo/Contents into account.
std::string extensionKey(const char* name, bool underContents);

// Walks the whole tree and returns the extensions sorted by decreasing size.
std::vector<ExtStat> computeExtensions(const Tree& tree);
