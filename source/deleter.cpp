// deleter.cpp — Suppression (seule écriture effectuée par NXTree, toujours après confirmation)
#include "deleter.h"

#include <cstring>
#include <strings.h>

static constexpr size_t kThreadStack = 64 * 1024;

// =====================================================================
// Protection des chemins critiques (comparaisons insensibles à la casse : FAT/exFAT)
// =====================================================================

// Ni le dossier ni son contenu ne peuvent être supprimés
static const char* const kProtectedTrees[] = {
    "/Nintendo",       // jeux, sauvegardes et données de la console sur la SD
    "/emuMMC",         // emuNAND
    "/bootloader",     // hekate : configuration et payloads
    "/switch/NXTree",  // NXTree lui-même
};

// Le dossier lui-même est protégé, mais son contenu peut être supprimé
static const char* const kProtectedDirs[] = {
    "/", "/atmosphere", "/atmosphere/contents", "/switch",
};

// Fichiers indispensables au démarrage du CFW
static const char* const kProtectedFiles[] = {
    "/payload.bin",          "/boot.dat",          "/boot.ini",
    "/hbmenu.nro",           "/atmosphere/package3", "/atmosphere/stratosphere.romfs",
    "/atmosphere/hbl.nsp",   "/atmosphere/fusee.bin", "/atmosphere/fusee-secondary.bin",
};

// Vrai si `path` est égal à `base` ou se trouve dessous
static bool isUnder(const std::string& path, const char* base) {
    size_t n = strlen(base);
    if (path.size() < n || strncasecmp(path.c_str(), base, n) != 0) return false;
    return path.size() == n || path[n] == '/';
}

const char* deleteProtectionReason(const std::string& path, bool isDir) {
    // Exception : les captures et vidéos de l'Album peuvent être supprimées (le dossier
    // Album lui-même reste protégé). L'Album de la console peut garder des miniatures
    // fantômes jusqu'au prochain redémarrage.
    if (isUnder(path, "/Nintendo/Album")) {
        if (isDir && strcasecmp(path.c_str(), "/Nintendo/Album") == 0)
            return "Dossier système : seul son contenu peut être supprimé.";
        return nullptr;
    }

    for (const char* t : kProtectedTrees)
        if (isUnder(path, t)) {
            if (isUnder(path, "/Nintendo"))
                return "Données de la console : pour un jeu, utilisez « Supprimer le jeu » (menu ou onglet Jeux).";
            if (isUnder(path, "/emuMMC")) return "emuMMC : sa suppression effacerait votre emuNAND.";
            if (isUnder(path, "/bootloader")) return "Bootloader (hekate) : nécessaire au démarrage.";
            return "NXTree ne peut pas se supprimer lui-même.";
        }
    if (isDir)
        for (const char* d : kProtectedDirs)
            if (strcasecmp(path.c_str(), d) == 0) return "Dossier système : seul son contenu peut être supprimé.";
    if (!isDir)
        for (const char* f : kProtectedFiles)
            if (strcasecmp(path.c_str(), f) == 0) return "Fichier indispensable au démarrage du CFW.";
    return nullptr;
}

// =====================================================================
// Thread de suppression
// =====================================================================
bool Deleter::start(const std::string& path, bool isDir) {
    if (m_threadActive) {
        if (state() == DeleteState::Running) return false;
        join();
    }
    // Dernier filet de sécurité : la protection est revérifiée ici
    if (deleteProtectionReason(path, isDir)) return false;

    m_path = path;
    m_isDir = isDir;
    m_appId = 0;
    return launch();
}

bool Deleter::startApplication(u64 appId, bool archive) {
    if (m_threadActive) {
        if (state() == DeleteState::Running) return false;
        join();
    }
    if (appId == 0) return false;
    m_path.clear();
    m_appId = appId;
    m_archive = archive;
    return launch();
}

bool Deleter::launch() {
    m_result = 0;
    m_freeSpace = 0;
    m_startTick = armGetSystemTick();
    m_endTick = 0;
    m_state = (int)DeleteState::Running;

    Result rc = threadCreate(&m_thread, threadEntry, this, nullptr, kThreadStack, 0x2C, -2);
    if (R_SUCCEEDED(rc)) rc = threadStart(&m_thread);
    if (R_FAILED(rc)) {
        threadClose(&m_thread);
        m_result = rc;
        m_state = (int)DeleteState::Error;
        return true;
    }
    m_threadActive = true;
    return true;
}

void Deleter::join() {
    if (!m_threadActive) return;
    threadWaitForExit(&m_thread);
    threadClose(&m_thread);
    m_threadActive = false;
}

void Deleter::reset() {
    if (state() != DeleteState::Running) {
        join();
        m_state = (int)DeleteState::Idle;
    }
}

double Deleter::elapsedSeconds() const {
    if (!m_startTick) return 0.0;
    u64 end = m_endTick ? (u64)m_endTick : armGetSystemTick();
    return (double)(end - m_startTick) / (double)armGetSystemTickFreq();
}

void Deleter::threadEntry(void* arg) {
    static_cast<Deleter*>(arg)->run();
}

void Deleter::run() {
    FsFileSystem fs;
    Result rc = fsOpenSdCardFileSystem(&fs);
    if (R_SUCCEEDED(rc)) {
        if (m_appId) {
            // Jeu : le système supprime lui-même ses contenus et met à jour ses registres
            rc = m_archive ? nsDeleteApplicationEntity(m_appId) : nsDeleteApplicationCompletely(m_appId);
        } else {
            rc = m_isDir ? fsFsDeleteDirectoryRecursively(&fs, m_path.c_str()) : fsFsDeleteFile(&fs, m_path.c_str());
        }
        s64 freeSp = 0;
        if (R_SUCCEEDED(fsFsGetFreeSpace(&fs, "/", &freeSp))) m_freeSpace = (uint64_t)freeSp;
        fsFsClose(&fs);
    }
    m_result = rc;
    m_endTick = armGetSystemTick();
    m_state = (int)(R_SUCCEEDED(rc) ? DeleteState::Done : DeleteState::Error);
}
