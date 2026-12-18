# NXTree

Analyseur d'espace disque façon WizTree pour Nintendo Switch (homebrew `.nro`).
Outil en **lecture seule** : il n'écrit ni ne supprime rien sur la SD ou la NAND.

## Compilation

Prérequis : [devkitPro](https://devkitpro.org) avec `switch-dev` et `switch-portlibs`.

```bash
# Depuis le terminal MSYS2 de devkitPro
make
```

Résultat : `NXTree.nro`.

## Installation

Copier `NXTree.nro` dans `sdmc:/switch/NXTree/`, ou l'envoyer en Wi-Fi :

```bash
nxlink -s NXTree.nro   # Homebrew Menu en mode NetLoader (touche Y)
```

Lancer de préférence en **mode application** (maintenir R en lançant un jeu) pour disposer de plus de mémoire.

## Avancement

- [x] Étape 1 — Squelette (SDL2 + police système)
- [x] Étape 2 — Scanner de la SD
- [x] Étape 3 — Panneau arborescence
- [x] Étape 4 — Treemap
- [ ] Étape 5 — Onglet Extensions
- [ ] Étape 6 — Onglet Jeux installés
- [ ] Étape 7 — Finitions
