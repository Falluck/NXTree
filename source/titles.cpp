// titles.cpp — Installed games list, sizes per storage, icons, .nca -> game mapping.
// Read-only: no data is modified.
#include "titles.h"

#include <turbojpeg.h>

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <memory>

// Layout of NsApplicationOccupiedSize (opaque in libnx, documented on switchbrew):
// 4 entries of 0x20 bytes, one per storage.
struct OccupiedSizeEntity {
    u8 storageId;     // NcmStorageId
    u8 pad[7];
    u64 appSize;      // base game
    u64 patchSize;    // update
    u64 addOnSize;    // add-on content
};
static_assert(sizeof(OccupiedSizeEntity) == 0x20, "OccupiedSizeEntity must be 0x20 bytes");
static_assert(sizeof(NsApplicationOccupiedSize) == 4 * sizeof(OccupiedSizeEntity), "unexpected size");

static constexpr size_t kThreadStack = 64 * 1024;

// =====================================================================
// Colors
// =====================================================================
static SDL_Color hsv(float h, float s, float v) {
    float c = v * s, x = c * (1 - std::fabs(std::fmod(h / 60.0f, 2.0f) - 1)), m = v - c;
    float r = 0, g = 0, b = 0;
    if (h < 60) { r = c; g = x; } else if (h < 120) { r = x; g = c; } else if (h < 180) { g = c; b = x; }
    else if (h < 240) { g = x; b = c; } else if (h < 300) { r = x; b = c; } else { r = c; b = x; }
    return {(uint8_t)((r + m) * 255), (uint8_t)((g + m) * 255), (uint8_t)((b + m) * 255), 255};
}

SDL_Color gameColor(u64 appId) {
    // Mixes the bits of the identifier (splitmix64) to spread the hues
    u64 z = appId + 0x9E3779B97F4A7C15ull;
    z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ull;
    z = (z ^ (z >> 27)) * 0x94D049BB133111EBull;
    z ^= z >> 31;
    float hue = (float)(z % 360);
    float sat = 0.50f + (float)((z >> 16) % 30) / 100.0f;  // 0.50 to 0.79
    float val = 0.75f + (float)((z >> 32) % 20) / 100.0f;  // 0.75 to 0.94
    return hsv(hue, sat, val);
}

// =====================================================================
// Loading thread
// =====================================================================
void Titles::start() {
    m_state = (int)TitlesState::Loading;
    Result rc = nsInitialize();
    if (R_FAILED(rc)) {
        m_lastResult = rc;
        m_errorWhere = "nsInitialize";
        m_state = (int)TitlesState::Error;
        return;
    }
    m_nsOk = true;
    m_ncmOk = R_SUCCEEDED(ncmInitialize()); // optional: only used for per-game colors

    rc = threadCreate(&m_thread, threadEntry, this, nullptr, kThreadStack, 0x2C, -2);
    if (R_SUCCEEDED(rc)) rc = threadStart(&m_thread);
    if (R_FAILED(rc)) {
        threadClose(&m_thread);
        m_lastResult = rc;
        m_errorWhere = "threadCreate";
        m_state = (int)TitlesState::Error;
        return;
    }
    m_threadActive = true;
}

void Titles::exit() {
    if (m_threadActive) {
        threadWaitForExit(&m_thread);
        threadClose(&m_thread);
        m_threadActive = false;
    }
    for (GameInfo& g : games)
        if (g.iconTex) SDL_DestroyTexture(g.iconTex);
    games.clear();
    m_ncaToGame.clear();
    if (m_ncmOk) ncmExit();
    if (m_nsOk) nsExit();
    m_ncmOk = m_nsOk = false;
}

void Titles::threadEntry(void* arg) {
    static_cast<Titles*>(arg)->run();
}

void Titles::run() {
    loadGames();
    if (state() == TitlesState::Error) return;
    if (m_ncmOk) loadNcaMap();
    m_state = (int)TitlesState::Done;
}

void Titles::loadGames() {
    // 1) List of installed applications
    std::vector<NsApplicationRecord> records;
    {
        NsApplicationRecord buf[64];
        s32 offset = 0, count = 0;
        do {
            Result rc = nsListApplicationRecord(buf, 64, offset, &count);
            if (R_FAILED(rc)) {
                m_lastResult = rc;
                m_errorWhere = "nsListApplicationRecord";
                m_state = (int)TitlesState::Error;
                return;
            }
            records.insert(records.end(), buf, buf + count);
            offset += count;
        } while (count == 64);
    }
    m_total = (int)records.size();

    // Control data buffer (NACP + JPEG icon, ~0x24000 bytes): on the heap
    std::unique_ptr<NsApplicationControlData> ctrl(new NsApplicationControlData);
    tjhandle tj = tjInitDecompress();

    std::vector<GameInfo> list;
    list.reserve(records.size());
    for (const NsApplicationRecord& rec : records) {
        GameInfo g;
        g.appId = rec.application_id;
        g.color = gameColor(g.appId);

        // 2) Occupied size per storage
        NsApplicationOccupiedSize occ{};
        if (R_SUCCEEDED(nsCalculateApplicationOccupiedSize(g.appId, &occ))) {
            OccupiedSizeEntity ent[4];
            memcpy(ent, &occ, sizeof(ent));
            for (const OccupiedSizeEntity& e : ent) {
                int s = (e.storageId == NcmStorageId_SdCard) ? kSd
                      : (e.storageId == NcmStorageId_BuiltInUser) ? kNand : -1;
                if (s < 0) continue;
                g.app[s] += e.appSize;
                g.patch[s] += e.patchSize;
                g.addon[s] += e.addOnSize;
            }
        }

        // 3) Name, publisher and icon
        u64 actual = 0;
        Result rc = nsGetApplicationControlData(NsApplicationControlSource_Storage, g.appId, ctrl.get(),
                                                sizeof(NsApplicationControlData), &actual);
        if (R_SUCCEEDED(rc) && actual >= sizeof(NacpStruct)) {
            NacpLanguageEntry* lang = nullptr;
            if (R_SUCCEEDED(nacpGetLanguageEntry(&ctrl->nacp, &lang)) && lang) {
                g.name.assign(lang->name, strnlen(lang->name, sizeof(lang->name)));
                g.publisher.assign(lang->author, strnlen(lang->author, sizeof(lang->author)));
            }
            size_t jpegSize = actual - sizeof(NacpStruct);
            if (tj && jpegSize > 0) {
                // Decodes straight to the target size (256 -> 128: 1/2 scaling handled by turbojpeg)
                g.iconRGBA.resize((size_t)kIconSize * kIconSize * 4);
                if (tjDecompress2(tj, ctrl->icon, (unsigned long)jpegSize, g.iconRGBA.data(), kIconSize, 0,
                                  kIconSize, TJPF_RGBA, TJFLAG_FASTDCT) != 0) {
                    g.iconRGBA.clear();
                    g.iconRGBA.shrink_to_fit();
                }
            }
        }
        if (g.name.empty()) {
            char buf[32];
            snprintf(buf, sizeof(buf), "%016lX", g.appId);
            g.name = buf;
        }

        list.push_back(std::move(g));
        m_loaded++;
    }
    if (tj) tjDestroy(tj);

    std::sort(list.begin(), list.end(), [](const GameInfo& a, const GameInfo& b) {
        if (a.total() != b.total()) return a.total() > b.total();
        return a.name < b.name;
    });
    games = std::move(list);
}

// SD ncm database: which contents (.nca) belong to which game
void Titles::loadNcaMap() {
    NcmContentMetaDatabase db;
    if (R_FAILED(ncmOpenContentMetaDatabase(&db, NcmStorageId_SdCard))) return;

    std::unordered_map<u64, int> appIndex;
    for (size_t i = 0; i < games.size(); i++) appIndex[games[i].appId] = (int)i;

    std::vector<NcmContentMetaKey> keys(256);
    std::vector<NcmContentInfo> infos(64);
    s32 total = 0, written = 0;
    // Lists all keys (games, updates, DLC) installed on the SD card
    while (true) {
        Result rc = ncmContentMetaDatabaseList(&db, &total, &written, keys.data(), (s32)keys.size(),
                                               NcmContentMetaType_Unknown, 0, 0, UINT64_MAX,
                                               NcmContentInstallType_Full);
        if (R_FAILED(rc)) { written = 0; break; }
        if (total <= (s32)keys.size()) break;
        keys.resize(total); // buffer too small: start again with the right size
    }

    static const char hex[] = "0123456789abcdef";
    for (s32 k = 0; k < written; k++) {
        const NcmContentMetaKey& key = keys[k];
        // Identifier of the base application:
        //  - update: appId + 0x800; - DLC: appId + 0x1000 + n
        u64 appId = key.id;
        if (key.type == NcmContentMetaType_Patch) appId = key.id & ~0xFFFull;
        else if (key.type == NcmContentMetaType_AddOnContent) appId = (key.id & ~0xFFFull) - 0x1000;
        auto it = appIndex.find(appId);
        if (it == appIndex.end()) continue;

        s32 start = 0, got = 0;
        do {
            if (R_FAILED(ncmContentMetaDatabaseListContentInfo(&db, &got, infos.data(), (s32)infos.size(), &key,
                                                               start)))
                break;
            for (s32 i = 0; i < got; i++) {
                char id[33];
                for (int b = 0; b < 16; b++) {
                    id[b * 2] = hex[infos[i].content_id.c[b] >> 4];
                    id[b * 2 + 1] = hex[infos[i].content_id.c[b] & 0xF];
                }
                id[32] = '\0';
                m_ncaToGame[id] = it->second;
            }
            start += got;
        } while (got == (s32)infos.size());
        // The "meta" content (.cnmt.nca) is not listed by ListContentInfo: no visible impact.
    }
    ncmContentMetaDatabaseClose(&db);
}

int Titles::gameForNca(const char* name) const {
    if (m_ncaToGame.empty() || strlen(name) < 32) return -1;
    char id[33];
    for (int i = 0; i < 32; i++) {
        char c = (char)tolower((unsigned char)name[i]);
        if (!((c >= '0' && c <= '9') || (c >= 'a' && c <= 'f'))) return -1;
        id[i] = c;
    }
    id[32] = '\0';
    auto it = m_ncaToGame.find(id);
    return it == m_ncaToGame.end() ? -1 : it->second;
}

void Titles::onGameDeleted(int index, bool archive) {
    if (index < 0 || index >= (int)games.size()) return;
    // Its contents no longer exist: they must no longer be associated with the game
    for (auto it = m_ncaToGame.begin(); it != m_ncaToGame.end();) {
        if (it->second == index) it = m_ncaToGame.erase(it);
        else ++it;
    }
    if (archive) {
        GameInfo& g = games[index];
        for (int s = 0; s < 2; s++) g.app[s] = g.patch[s] = g.addon[s] = 0;
        // The archived game moves to the end of the list (zero size): restore the order
        std::vector<int> order(games.size());
        for (size_t i = 0; i < order.size(); i++) order[i] = (int)i;
        std::stable_sort(order.begin(), order.end(),
                         [this](int a, int b) { return games[a].total() > games[b].total(); });
        std::vector<int> newIndex(games.size());
        std::vector<GameInfo> sorted;
        sorted.reserve(games.size());
        for (size_t i = 0; i < order.size(); i++) {
            newIndex[order[i]] = (int)i;
            sorted.push_back(std::move(games[order[i]]));
        }
        games = std::move(sorted);
        for (auto& kv : m_ncaToGame) kv.second = newIndex[kv.second];
        return;
    }
    if (games[index].iconTex) SDL_DestroyTexture(games[index].iconTex);
    games.erase(games.begin() + index);
    for (auto& kv : m_ncaToGame)
        if (kv.second > index) kv.second--;
}

SDL_Texture* Titles::icon(SDL_Renderer* r, int index) {
    if (index < 0 || index >= (int)games.size()) return nullptr;
    GameInfo& g = games[index];
    if (g.iconTex || g.iconRGBA.empty()) return g.iconTex;
    g.iconTex = SDL_CreateTexture(r, SDL_PIXELFORMAT_RGBA32, SDL_TEXTUREACCESS_STATIC, kIconSize, kIconSize);
    if (g.iconTex) SDL_UpdateTexture(g.iconTex, nullptr, g.iconRGBA.data(), kIconSize * 4);
    return g.iconTex;
}
