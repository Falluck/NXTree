# NXTree

A **WizTree**-style disk space analyzer for the Nintendo Switch (homebrew `.nro`).

NXTree scans the SD card, shows its contents as a size-sorted tree and as a **treemap**
(proportional map with a cushion effect), groups used space by extension and lists the games
installed on the NAND and the SD card.

> NXTree writes nothing to the SD card or the NAND, except its configuration file `NXTree.ini`
> and the **deletions** you deliberately start from the menu (`-` button) and confirm.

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
- **Three languages**: English, French and Russian. By default, the console language is used
  (French or Russian), English otherwise. Can be changed from the menu (`-` button).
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
; language = auto | en | fr | ru
language=auto
```

- `auto`: console language if it is French or Russian, English otherwise.
- `en`, `fr`, `ru`: forced language.

The choice made in the menu (`-` button → Language) is saved to this file.

All UI texts live in `source/strings.inc` (one line per text, with its three translations):
it is the only file to edit to fix a translation.

## Deletion and protected paths

Deletion is **permanent** (there is no recycle bin). To avoid making the console or the games
unusable, some paths cannot be deleted:

| Protection | Paths |
|---|---|
| Folder and all its contents | `/Nintendo` (games and data: manage them from System Settings), `/emuMMC`, `/bootloader`, `/switch/NXTree` |
| Folder only (contents can be deleted) | `/`, `/atmosphere`, `/atmosphere/contents`, `/switch`, `/Nintendo/Album` |
| Boot files | `payload.bin`, `boot.dat`, `boot.ini`, `hbmenu.nro`, `atmosphere/package3`, `atmosphere/stratosphere.romfs`, `atmosphere/hbl.nsp`, `atmosphere/fusee*.bin` |

Only the contents of `/Nintendo/Album` (screenshots and videos) can be deleted directly;
the console's Album may show ghost thumbnails until the next reboot.

Other files under `/Nintendo` are never erased directly: the console would keep the game in its
records ("corrupted" game, orphaned DLC and updates). To free a game's space, use
**Delete game** or **Archive game**, which go through the system.

If a deletion fails, part of the contents may already have been deleted: rescan (X) to get an
accurate state again.

## Installation

1. Download `NXTree-vX.Y.Z.zip` from the [Releases](https://github.com/Falluck/SwitchTree/releases)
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

The `icon.jpg` icon is generated by `python tools/make_icon.py` (Pillow required).

## Architecture

```
source/
├── main.cpp        main loop, service initialization and cleanup
├── scanner.*       iterative SD card traversal in a thread (fsFsOpenDirectory / fsDirRead)
├── tree.*          compact tree: indexed nodes, children in contiguous blocks, string pool
├── treemap.*       squarified layout, cushion shading, colors per extension
├── extensions.*    statistics per extension
├── titles.*        installed games (ns, ncm), icons decoded by turbojpeg
├── deleter.*       deletion in a thread and path protection rules
├── ui.*            tabs, panels, status bars, input (controller, stick, touch)
├── font.*          system font (pl service) and text cache
├── i18n.*          current language, console language detection, number formats
├── strings.inc     UI texts in English, French and Russian
└── config.*        reading / writing NXTree.ini
```

Notable points:

- The tree stores ~48 bytes per item: hundreds of thousands of files fit in a few tens of MiB.
  A folder's children are contiguous and always placed after their parent, which allows
  sizes to be propagated in a single pass.
- The treemap is computed only once per layout (end of scan, zoom) into an in-memory image,
  then displayed as a texture.
- The occupied size per game relies on the `ApplicationOccupiedSize` structure documented by
  switchbrew (opaque in libnx).

## Progress

- [x] Step 1 — Skeleton (SDL2 + system font)
- [x] Step 2 — SD card scanner
- [x] Step 3 — Tree panel
- [x] Step 4 — Treemap
- [x] Step 5 — Extensions tab
- [x] Step 6 — Installed games tab
- [x] Step 7 — Finishing touches
- [x] Deletion from the context menu
- [x] English / French / Russian translation
