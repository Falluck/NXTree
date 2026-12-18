# NXTree

Analyseur d'espace disque façon **WizTree** pour Nintendo Switch (homebrew `.nro`).

NXTree parcourt la carte SD, affiche son contenu sous forme d'arborescence triée par taille
et de **treemap** (carte proportionnelle avec effet coussin), regroupe l'espace par extension
et liste les jeux installés sur la NAND et la SD.

> Outil en **lecture seule** : il n'écrit, ne modifie ni ne supprime rien sur la SD ou la NAND.

## Fonctionnalités

- **Scan rapide** de la SD avec l'API native du système de fichiers (`fsDirRead` par lots),
  dans un thread séparé : progression en direct, annulation avec B.
- **Arborescence** : Nom, % du parent, Taille, Taille allouée, Fichiers, Dossiers ; dossiers
  dépliables, triés par taille décroissante.
- **Treemap squarified** avec ombrage « coussin » (van Wijk & van de Wetering), couleur par
  extension, sélection synchronisée avec l'arborescence, zoom, curseur au stick droit et
  sélection tactile.
- **Onglet Extensions** : espace occupé par type de fichier, avec surbrillance dans la treemap.
- **Onglet Jeux installés** : taille par jeu (jeu de base, mise à jour, DLC) sur la NAND et la
  SD, avec icônes et mini-treemap. Dans la treemap principale, les fichiers `.nca` prennent la
  couleur de leur jeu et l'arborescence affiche le nom du jeu.
- **Taille allouée** : chaque fichier est arrondi à la taille de cluster (128 Kio par défaut,
  modifiable avec la touche `-` car l'API ne la fournit pas).
- **Garde-fou mémoire** : si la mémoire manque (mode applet), le scan s'arrête proprement et le
  résultat partiel est signalé.

## Commandes

| Bouton | Action |
|---|---|
| Croix / stick gauche | Naviguer dans la liste (maintenir pour défiler) |
| A | Déplier / replier un dossier |
| Droite / Gauche | Déplier (ou descendre) / replier (ou remonter) |
| B | Remonter au parent · annuler le scan |
| Y | Zoomer la treemap sur le dossier sélectionné (de nouveau : dézoomer) |
| X | Relancer le scan |
| L / R | Changer d'onglet (Arborescence, Extensions, Jeux installés) |
| ZL / ZR | Page précédente / suivante |
| Stick droit | Curseur dans la treemap (sélectionne l'élément survolé) |
| Écran tactile | Toucher un rectangle ou une ligne pour le sélectionner |
| - | Changer la taille de cluster (colonne Allouée) |
| + | Quitter |

## Installation

1. Copier `NXTree.nro` dans `sdmc:/switch/NXTree/`.
2. Lancer depuis l'Homebrew Menu, de préférence en **mode application** : maintenir **R** en
   lançant un jeu. Depuis l'Album (mode applet), la mémoire est limitée et le scan d'une SD
   très remplie peut être incomplet.

Testé sur firmware 22.1.0 avec Atmosphère.

## Compilation

Prérequis : [devkitPro](https://devkitpro.org) avec les paquets `switch-dev` et
`switch-portlibs` (SDL2, SDL2_ttf, libjpeg-turbo).

```bash
# Depuis le terminal MSYS2 de devkitPro
make
```

Résultat : `NXTree.nro`. Pour l'envoyer en Wi-Fi (Homebrew Menu en mode NetLoader, touche Y) :

```bash
nxlink -s NXTree.nro   # -s redirige aussi printf vers le terminal du PC
```

L'icône `icon.jpg` est générée par `python tools/make_icon.py` (Pillow requis).

## Architecture

```
source/
├── main.cpp        boucle principale, initialisation et libération des services
├── scanner.*       parcours itératif de la SD dans un thread (fsFsOpenDirectory / fsDirRead)
├── tree.*          arbre compact : nœuds indexés, enfants en blocs contigus, pool de chaînes
├── treemap.*       disposition squarified, ombrage coussin, couleurs par extension
├── extensions.*    statistiques par extension
├── titles.*        jeux installés (ns, ncm), icônes décodées par turbojpeg
├── ui.*            onglets, panneaux, barres d'état, entrées (manette, stick, tactile)
└── font.*          police système (service pl) et cache de textes
```

Points notables :

- L'arbre stocke ~48 octets par élément : des centaines de milliers de fichiers tiennent en
  quelques dizaines de Mio. Les enfants d'un dossier sont contigus et toujours placés après
  leur parent, ce qui permet de remonter les tailles en un seul passage.
- La treemap est calculée une seule fois par disposition (fin de scan, zoom) dans une image en
  mémoire, puis affichée comme texture.
- La taille occupée par jeu s'appuie sur la structure `ApplicationOccupiedSize` documentée par
  switchbrew (opaque dans libnx).

## Avancement

- [x] Étape 1 — Squelette (SDL2 + police système)
- [x] Étape 2 — Scanner de la SD
- [x] Étape 3 — Panneau arborescence
- [x] Étape 4 — Treemap
- [x] Étape 5 — Onglet Extensions
- [x] Étape 6 — Onglet Jeux installés
- [x] Étape 7 — Finitions
