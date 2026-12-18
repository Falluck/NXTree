# NXTree

Analyseur d'espace disque façon **WizTree** pour Nintendo Switch (homebrew `.nro`).

NXTree parcourt la carte SD, affiche son contenu sous forme d'arborescence triée par taille
et de **treemap** (carte proportionnelle avec effet coussin), regroupe l'espace par extension
et liste les jeux installés sur la NAND et la SD.

> NXTree n'écrit rien sur la SD ou la NAND, sauf son fichier de configuration `NXTree.ini` et
> les **suppressions** lancées volontairement depuis le menu (touche `-`) et confirmées.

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
- **Suppression** d'un fichier ou d'un dossier depuis le menu contextuel (touche `-`), avec
  confirmation obligatoire (« Annuler » sélectionné par défaut). L'arborescence, la treemap, les
  extensions et l'espace libre sont mis à jour sans nouveau scan.
- **Suppression ou archivage d'un jeu** via le système (service `ns`), exactement comme
  Paramètres > Gestion des données : jeu de base, mises à jour et DLC, sur la NAND et la SD ;
  les sauvegardes sont conservées. Disponible dans l'onglet Jeux installés et sur les `.nca`
  d'un jeu dans l'arborescence.
- **Taille allouée** : chaque fichier est arrondi à la taille de cluster (128 Kio par défaut,
  modifiable depuis le menu car l'API ne la fournit pas).
- **Trois langues** : anglais, français et russe. Par défaut, la langue de la console est
  utilisée (français ou russe), sinon l'anglais. Modifiable depuis le menu (touche `-`).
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
| - | Menu : supprimer (fichier, dossier ou jeu), archiver un jeu, zoomer, taille de cluster, langue |
| + | Quitter |

## Langue et configuration

Au premier lancement, NXTree crée `NXTree.ini` à côté du `.nro`
(par défaut `sdmc:/switch/NXTree/NXTree.ini`) :

```ini
; language = auto | en | fr | ru
language=auto
```

- `auto` : langue de la console si elle est en français ou en russe, anglais sinon.
- `en`, `fr`, `ru` : langue imposée.

Le choix fait dans le menu (touche `-` → Langue) est enregistré dans ce fichier.

Les textes sont regroupés dans `source/strings.inc` (une ligne par texte, avec ses trois
traductions) : c'est le seul fichier à modifier pour corriger une traduction.

## Suppression et chemins protégés

La suppression est **définitive** (pas de corbeille). Pour éviter de rendre la console ou les
jeux inutilisables, certains chemins ne peuvent pas être supprimés :

| Protection | Chemins |
|---|---|
| Dossier et tout son contenu | `/Nintendo` (jeux et données : à gérer depuis les Paramètres), `/emuMMC`, `/bootloader`, `/switch/NXTree` |
| Dossier seul (contenu supprimable) | `/`, `/atmosphere`, `/atmosphere/contents`, `/switch`, `/Nintendo/Album` |
| Fichiers de démarrage | `payload.bin`, `boot.dat`, `boot.ini`, `hbmenu.nro`, `atmosphere/package3`, `atmosphere/stratosphere.romfs`, `atmosphere/hbl.nsp`, `atmosphere/fusee*.bin` |

Seul le contenu de `/Nintendo/Album` (captures et vidéos) peut être supprimé directement ;
l'Album de la console peut afficher des miniatures fantômes jusqu'au prochain redémarrage.

Les autres fichiers de `/Nintendo` ne sont jamais effacés directement : la console garderait le jeu
dans ses registres (jeu « corrompu », DLC et mises à jour orphelins). Pour libérer la place
d'un jeu, utiliser **Supprimer le jeu** ou **Archiver le jeu**, qui passent par le système.

En cas d'échec, une partie du contenu a pu être supprimée : relancer le scan (X) pour
retrouver un état exact.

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
├── deleter.*       suppression dans un thread et règles de protection des chemins
├── ui.*            onglets, panneaux, barres d'état, entrées (manette, stick, tactile)
├── font.*          police système (service pl) et cache de textes
├── i18n.*          langue courante, détection de la langue de la console, formats numériques
├── strings.inc     textes de l'interface en anglais, français et russe
└── config.*        lecture / écriture de NXTree.ini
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
- [x] Suppression depuis le menu contextuel
- [x] Traduction anglais / français / russe
