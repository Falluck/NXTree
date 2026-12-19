# NXTree

A **WizTree**-style disk space analyzer for the Nintendo Switch (homebrew `.nro`).

<p align="center">
  <img width="1024" height="576" alt="2026121822172100-899BF99A6A4D5CD93E86FC3EDF92F308" src="https://github.com/user-attachments/assets/1d903313-bd3f-4a1c-80c7-3667853919f8" />
</p>

NXTree scans the SD card, shows its contents as a size-sorted tree and as a **treemap**
(proportional map with a cushion effect), groups used space by extension and lists the games
installed on the NAND and the SD card.

> NXTree writes nothing to the SD card or the NAND, except its configuration file `NXTree.ini`
> and the **deletions** you deliberately start from the menu (`-` button) and confirm: files and
> folders on the SD card, or games (on the NAND and/or the SD card) through the system.

## Features

- **Fast scan** of the SD card using the native file system API (batched `fsDirRead`),
  in a separate thread: live progress, cancel with B.
- **Tree view**: Name, % of parent, Size, Allocated size, Files, Folders; expandable folders
  sorted by decreasing size.
- **Squarified treemap** with "cushion" shading (van Wijk & van de Wetering), colors per
  extension, selection synchronized with the tree, zoom, right-stick cursor and touch
  selection.
- **Extensions tab**: space used per file type, highlighted in the treemap.
- **Installed games tab**: size per game (base game, update, DLC) on the NAND and the SD card,
  with icons and a mini-treemap. In the main treemap, `.nca` files take the color of their
  game and the tree shows the game name.
- **Deletion** of a file or folder from the context menu (`-` button), with mandatory
  confirmation ("Cancel" selected by default). The tree, treemap, extensions and free space
  are updated without a new scan.
- **Game deletion or archiving** through the system (`ns` service), exactly like
  System Settings > Data Management: base game, updates and DLC, on the NAND and the SD card;
  save data is kept. Available in the Installed games tab and on a game's `.nca` files in the
  tree.
- **Allocated size**: each file is rounded up to the cluster size (128 KiB by default,
  adjustable from the menu since the API does not report it).
- **12 languages**: English, French, Russian, German, Spanish, Italian, Dutch, Portuguese,
  Japanese, Chinese (simplified and traditional) and Korean. By default, the console language
  is used (English if it is not one of them). Can be changed from the menu (`-` button).
  Chinese and Korean use the matching system fonts of the console, which also lets game and
  file names in these scripts display correctly.
- **Memory safeguard**: if memory runs low (applet mode), the scan stops cleanly and the
  partial result is flagged.

## Controls

| Button | Action |
|---|---|
| D-pad / left stick | Navigate the list (hold to scroll) |
| A | Expand / collapse a folder |
| Right / Left | Expand (or go down) / collapse (or go up) |
| B | Go up to the parent · cancel the scan |
| Y | Zoom the treemap into the selected folder (again: zoom out) |
| X | Rescan |
| L / R | Switch tab (Tree, Extensions, Installed games) |
| ZL / ZR | Previous / next page |
| Right stick | Treemap cursor (selects the hovered item) |
| Touch screen | Touch a rectangle or a row to select it |
| - | Menu: delete (file, folder or game), archive a game, zoom, cluster size, language |
| + | Exit |

## Language and configuration

On first launch, NXTree creates `NXTree.ini` next to the `.nro`
(by default `sdmc:/switch/NXTree/NXTree.ini`):

```ini
; language = auto | en | fr | ru | de | es | it | nl | pt | ja | zh-hans | zh-hant | ko
language=auto
```

- `auto`: console language if it is supported, English otherwise.
- `en`, `fr`, `ru`, `de`, `es`, `it`, `nl`, `pt`, `ja`, `zh-hans`, `zh-hant`, `ko`: forced language.

The choice made in the menu (`-` button → Language, A or Left / Right) is saved to this file.

All UI texts live in `source/strings.inc` (one entry per text, with its twelve translations):
it is the only file to edit to fix a translation.

## Deletion and protected paths

Deletion is **permanent** (there is no recycle bin). To avoid making the console or the games
unusable, some paths cannot be deleted:

| Protection | Paths |
|---|---|
| Folder and all its contents | `/Nintendo` (except the contents of `/Nintendo/Album`; games are removed with **Delete game** / **Archive game**), `/emuMMC`, `/bootloader`, `/switch/NXTree` |
| Folder only (contents can be deleted) | `/`, `/atmosphere`, `/atmosphere/contents`, `/switch`, `/Nintendo/Album` |
| Boot files | `payload.bin`, `boot.dat`, `boot.ini`, `hbmenu.nro`, `atmosphere/package3`, `atmosphere/stratosphere.romfs`, `atmosphere/hbl.nsp`, `atmosphere/fusee*.bin` |

Other files under `/Nintendo` are never erased directly: the console would keep the game in its
records ("corrupted" game, orphaned DLC and updates). To free a game's space, use
**Delete game** or **Archive game**.

If a deletion fails, part of the contents may already have been deleted: rescan (X) to get an
accurate state again.

## Installation

1. Download `NXTree-vX.Y.Z.zip` from the [Releases](https://github.com/Falluck/NXTree/releases)
   page and extract its contents **to the root of the SD card** (it creates
   `switch/NXTree/NXTree.nro`).
2. Launch NXTree from the Homebrew Menu, preferably in **application mode**: hold **R** while
   starting a game. From the Album (applet mode), memory is limited and the scan of a very
   full SD card may be incomplete.

Tested on firmware 22.1.0 with Atmosphère.

## Building

Requirements: [devkitPro](https://devkitpro.org) with the `switch-dev` and `switch-portlibs`
packages (SDL2, SDL2_ttf, libjpeg-turbo).

```bash
# From the devkitPro MSYS2 terminal
make
```

Output: `NXTree.nro`. To send it over Wi-Fi (Homebrew Menu in NetLoader mode, Y button):

```bash
nxlink -s NXTree.nro   # -s also redirects printf to the PC terminal
```
