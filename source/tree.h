// tree.h — Arbre des fichiers/dossiers de la SD, compact en mémoire.
//
// Organisation :
//  - Tous les nœuds sont dans un std::deque (pas de recopie lors de la croissance,
//    contrairement à std::vector) et se référencent par index 32 bits.
//  - Les enfants d'un dossier occupent un bloc CONTIGU [firstChild, firstChild + childCount).
//    C'est naturel : le scanner lit un dossier en entier avant de passer au suivant.
//  - Un enfant a toujours un index supérieur à celui de son parent, ce qui permet de
//    remonter les tailles en un seul passage en ordre décroissant.
//  - Les noms sont stockés dans un pool de chaînes (blocs de 256 Kio).
#pragma once

#include <cstdint>
#include <deque>
#include <memory>
#include <string>
#include <vector>

static constexpr uint32_t kNoNode = 0xFFFFFFFF;

struct Node {
    const char* name;     // pointe dans le pool de chaînes
    uint64_t size;        // taille réelle cumulée (octets)
    uint64_t alloc;       // taille allouée cumulée (arrondie au cluster)
    uint32_t parent;      // index du parent (kNoNode pour la racine)
    uint32_t firstChild;  // index du premier enfant (bloc contigu)
    uint32_t childCount;  // nombre d'enfants directs
    uint32_t files;       // nombre de fichiers contenus (récursif)
    uint32_t dirs;        // nombre de sous-dossiers contenus (récursif)
    uint8_t  isDir;
    uint8_t  error;       // 1 = dossier illisible
    uint8_t  deleted;     // 1 = supprimé depuis NXTree (ignoré partout, ainsi que son contenu)
};

// Pool de chaînes : alloue par gros blocs pour éviter des milliers de petites allocations.
class StringPool {
public:
    const char* add(const char* s, size_t len);
    void clear();
    size_t bytesUsed() const { return m_used; }
private:
    static constexpr size_t kChunk = 256 * 1024;
    std::vector<std::unique_ptr<char[]>> m_chunks;
    size_t m_pos = kChunk; // force l'allocation d'un premier bloc
    size_t m_used = 0;
};

class Tree {
public:
    std::deque<Node> nodes;
    StringPool names;

    uint64_t totalSpace = 0;   // capacité de la SD
    uint64_t freeSpace = 0;    // espace libre de la SD
    uint32_t clusterSize = 128 * 1024; // conservée d'un scan à l'autre
    uint32_t errors = 0;       // dossiers illisibles
    bool truncated = false;    // scan arrêté faute de mémoire (résultat partiel)

    void clear();
    bool empty() const { return nodes.empty(); }
    Node& root() { return nodes[0]; }

    // Ajoute un nœud et retourne son index.
    uint32_t addNode(const char* name, size_t nameLen, uint32_t parent, bool isDir, uint64_t size);

    // Après le scan : remonte les tailles/compteurs vers les parents,
    // puis trie les enfants de chaque dossier par taille décroissante.
    void finalize();

    // Retire un nœud supprimé : le marque (avec tout son contenu) et retranche
    // ses tailles et compteurs de tous ses ancêtres.
    void removeNode(uint32_t idx);

    // Enfants encore présents d'un dossier, triés par taille décroissante.
    void liveChildren(uint32_t idx, std::vector<uint32_t>& out) const;

    // Change la taille de cluster et recalcule toutes les tailles allouées.
    void setClusterSize(uint32_t size);

    // Chemin complet d'un nœud (ex. "/switch/NXTree").
    std::string path(uint32_t idx) const;

    uint64_t roundAlloc(uint64_t size) const {
        return size == 0 ? 0 : ((size + clusterSize - 1) / clusterSize) * clusterSize;
    }
};

// Mémoire du tas (newlib) : taille totale et octets actuellement alloués.
size_t heapTotal();
size_t heapUsed();

// Formate une taille (unités et séparateur décimal de la langue courante).
std::string formatSize(uint64_t bytes);
// Formate un entier avec le séparateur de milliers de la langue courante.
std::string formatCount(uint64_t n);
