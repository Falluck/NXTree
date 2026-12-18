// strings.inc — Table des textes de l'interface : X(identifiant, anglais, français, russe)
// Inclus par i18n.h (énumération) et i18n.cpp (table). Les « %s », « %d »… sont des
// formats printf : ils doivent être identiques et dans le même ordre dans les trois langues.

// --- Onglets ---
X(TAB_TREE,        "Tree",                 "Arborescence",            "Дерево")
X(TAB_EXT,         "Extensions",           "Extensions",              "Расширения")
X(TAB_GAMES,       "Installed games",      "Jeux installés",          "Установленные игры")

// --- Barre du haut ---
X(HDR_SPACE,       "sdmc:/  ·  Used %s  ·  Free %s  ·  Total %s",
                   "sdmc:/  ·  Utilisé %s  ·  Libre %s  ·  Total %s",
                   "sdmc:/  ·  Занято %s  ·  Свободно %s  ·  Всего %s")
X(HDR_APPLET,      "Applet mode",          "Mode applet",             "Режим апплета")
X(HDR_TRUNCATED,   "Incomplete scan: not enough memory",
                   "Scan incomplet : mémoire insuffisante",
                   "Сканирование неполное: мало памяти")
X(HDR_SUMMARY,     "Scan %.1f s  ·  %s files  ·  %s folders  ·  %u error(s)  ·  cluster %s",
                   "Scan %.1f s  ·  %s fichiers  ·  %s dossiers  ·  %u erreur(s)  ·  cluster %s",
                   "Скан %.1f с  ·  файлов: %s  ·  папок: %s  ·  ошибок: %u  ·  кластер %s")

// --- Fenêtre « mode applet » ---
X(NOTICE_TITLE,    "Applet mode detected", "Mode applet détecté",     "Обнаружен режим апплета")
X(NOTICE_L1,       "NXTree was launched from the Album: available memory is limited.",
                   "NXTree a été lancé depuis l'Album : la mémoire disponible est limitée.",
                   "NXTree запущен из Альбома: доступная память ограничена.")
X(NOTICE_L2,       "On a very full SD card, the scan may be incomplete.",
                   "Sur une carte SD très remplie, le scan pourra être incomplet.",
                   "На сильно заполненной SD-карте сканирование может быть неполным.")
X(NOTICE_L3,       "Tip: launch NXTree by holding R while starting a game.",
                   "Conseil : lancez NXTree en maintenant R au démarrage d'un jeu.",
                   "Совет: запускайте NXTree, удерживая R при запуске игры.")
X(NOTICE_CONTINUE, "A: continue",          "A : continuer",           "A: продолжить")

// --- Colonnes ---
X(COL_NAME,        "Name",                 "Nom",                     "Имя")
X(COL_PCT_PARENT,  "% parent",             "% parent",                "% род.")
X(COL_SIZE,        "Size",                 "Taille",                  "Размер")
X(COL_ALLOC,       "Allocated",            "Allouée",                 "Выдел.")
X(COL_FILES_SHORT, "Files",                "Fich.",                   "Файл.")
X(COL_DIRS_SHORT,  "Dirs",                 "Doss.",                   "Папк.")
X(COL_EXT,         "Extension",            "Extension",               "Расширение")
X(COL_PCT_TOTAL,   "% total",              "% total",                 "% всего")
X(COL_FILES,       "Files",                "Fichiers",                "Файлы")
X(COL_GAME,        "Game",                 "Jeu",                     "Игра")
X(COL_TOTAL,       "Total",                "Total",                   "Всего")

// --- Treemap ---
X(MAP_TITLE,       "Treemap: %s",          "Treemap : %s",            "Карта: %s")
X(MAP_HIGHLIGHT,   "%s highlighted",       "%s en surbrillance",      "выделено: %s")
X(MAP_ZOOM,        "Y zoom in",            "Y zoomer",                "Y приблизить")
X(MAP_ZOOM_OUT,    "Y zoom in / out",      "Y zoomer / dézoomer",     "Y приблизить / отдалить")

// --- Barre du bas ---
X(FOOT_FILES,      "%s files",             "%s fichiers",             "файлов: %s")
X(FOOT_GAME,       "Game: %s",             "Jeu : %s",                "Игра: %s")
X(FOOT_EXT,        "%s   —   %s  ·  %s files  ·  %s",
                   "%s   —   %s  ·  %s fichiers  ·  %s",
                   "%s   —   %s  ·  файлов: %s  ·  %s")
X(HINT_TREE,       "L/R tab  A expand  B parent  Y zoom  - menu  X rescan  + quit",
                   "L/R onglet  A déplier  B parent  Y zoom  - menu  X rescanner  + quitter",
                   "L/R вкладка  A раскрыть  B вверх  Y масштаб  - меню  X скан  + выход")
X(HINT_EXT,        "L/R tab  ZL/ZR page  Y zoom  - menu  X rescan  + quit",
                   "L/R onglet  ZL/ZR page  Y zoom  - menu  X rescanner  + quitter",
                   "L/R вкладка  ZL/ZR стр.  Y масштаб  - меню  X скан  + выход")
X(HINT_GAMES,      "L/R tab  ZL/ZR page  - menu  X rescan  + quit",
                   "L/R onglet  ZL/ZR page  - menu  X rescanner  + quitter",
                   "L/R вкладка  ZL/ZR стр.  - меню  X скан  + выход")
X(HINT_TAB,        "L/R tab  - menu  X rescan  + quit",
                   "L/R onglet  - menu  X rescanner  + quitter",
                   "L/R вкладка  - меню  X скан  + выход")
X(HINT_SCAN,       "B cancel scan  + quit", "B annuler le scan  + quitter", "B отменить скан  + выход")
X(HINT_MESSAGE,    "X rescan  + quit",     "X relancer le scan  + quitter", "X повторить скан  + выход")

// --- Scan ---
X(SCAN_RUNNING,    "Scanning SD card…",    "Analyse de la carte SD…", "Сканирование SD-карты…")
X(SCAN_FINALIZING, "Finalizing…",          "Finalisation…",           "Завершение…")
X(SCAN_COUNTS,     "%s files  ·  %s folders  ·  %s",
                   "%s fichiers  ·  %s dossiers  ·  %s",
                   "файлов: %s  ·  папок: %s  ·  %s")
X(SCAN_TIME,       "Time: %.1f s   ·   Errors: %u",
                   "Durée : %.1f s   ·   Erreurs : %u",
                   "Время: %.1f с   ·   Ошибок: %u")
X(SCAN_SORTING,    "Computing sizes and sorting…", "Calcul des tailles et tri…", "Подсчёт размеров и сортировка…")
X(SCAN_CANCELLED,  "Scan cancelled",       "Scan annulé",             "Сканирование отменено")
X(SD_OPEN_FAIL,    "Unable to open the SD card", "Impossible d'ouvrir la carte SD", "Не удалось открыть SD-карту")
X(RESULT_CODE,     "Result code: 0x%08X (module %u, description %u)",
                   "Code Result : 0x%08X (module %u, description %u)",
                   "Код Result: 0x%08X (модуль %u, описание %u)")

// --- Extensions ---
X(EXT_CONTENTS,    "Nintendo contents",    "Contenus Nintendo",       "Контент Nintendo")
X(EXT_NONE,        "(no extension)",       "(sans extension)",        "(без расширения)")

// --- Jeux installés ---
X(GAMES_LOADING,   "Loading installed games… %d / %d",
                   "Chargement des jeux installés… %d / %d",
                   "Загрузка установленных игр… %d / %d")
X(GAMES_ERROR,     "Unable to list installed games", "Impossible de lister les jeux installés",
                   "Не удалось получить список игр")
X(GAMES_NONE,      "No games installed",   "Aucun jeu installé",      "Нет установленных игр")
X(GAMES_MAP,       "Games breakdown (NAND + SD)", "Répartition des jeux (NAND + SD)", "Распределение игр (NAND + SD)")
X(GAMES_FOOT,      "%s games   —   NAND %s  ·  SD %s  ·  Total %s",
                   "%s jeux   —   NAND %s  ·  SD %s  ·  Total %s",
                   "Игр: %s   —   NAND %s  ·  SD %s  ·  Всего %s")
X(GAME_TOTAL,      "Total size: %s",       "Taille totale : %s",      "Общий размер: %s")
X(GAME_BASE,       "Base game",            "Jeu de base",             "Основная игра")
X(GAME_UPDATE,     "Update",               "Mise à jour",             "Обновление")
X(GAME_DLC,        "Add-on content (DLC)", "Contenus additionnels (DLC)", "Дополнения (DLC)")

// --- Menu (touche -) ---
X(MENU_DEL_DIR,    "Delete folder…",       "Supprimer le dossier…",   "Удалить папку…")
X(MENU_DEL_FILE,   "Delete file…",         "Supprimer le fichier…",   "Удалить файл…")
X(MENU_DEL_GAME,   "Delete game \"%s\"…",  "Supprimer le jeu « %s »…", "Удалить игру «%s»…")
X(MENU_ARCHIVE,    "Archive game (keep icon)…", "Archiver le jeu (garder l'icône)…",
                   "Архивировать игру (оставить значок)…")
X(MENU_ZOOM,       "Zoom treemap into this folder", "Zoomer la treemap sur ce dossier",
                   "Приблизить карту к этой папке")
X(MENU_CLUSTER,    "Cluster size: %s (change)", "Taille de cluster : %s (changer)", "Размер кластера: %s (изменить)")
X(MENU_LANGUAGE,   "Language: %s (change)", "Langue : %s (changer)",  "Язык: %s (изменить)")
X(LANG_AUTO,       "Automatic (%s)",       "Automatique (%s)",        "Автоматически (%s)")
X(MENU_CLOSE,      "Close",                "Fermer",                  "Закрыть")
X(MENU_OPTIONS,    "Options",              "Options",                 "Параметры")
X(MENU_PROTECTED,  "Protected: %s",        "Protégé : %s",            "Защищено: %s")
X(MENU_HINT,       "A select   B close",   "A choisir   B fermer",    "A выбрать   B закрыть")

// --- Confirmation ---
X(CONF_DEL_DIR,    "Permanently delete this folder?", "Supprimer définitivement ce dossier ?",
                   "Удалить эту папку навсегда?")
X(CONF_DEL_FILE,   "Permanently delete this file?", "Supprimer définitivement ce fichier ?",
                   "Удалить этот файл навсегда?")
X(CONF_DIR_INFO,   "%s  ·  %s files  ·  %s folders",
                   "%s  ·  %s fichiers  ·  %s dossiers",
                   "%s  ·  файлов: %s  ·  папок: %s")
X(CONF_IRREVERSIBLE, "This cannot be undone: there is no recycle bin.",
                   "Cette action est irréversible : il n'y a pas de corbeille.",
                   "Это действие необратимо: корзины нет.")
X(CONF_DEL_GAME,   "Delete this game?",    "Supprimer ce jeu ?",      "Удалить эту игру?")
X(CONF_ARCHIVE_GAME, "Archive this game?", "Archiver ce jeu ?",       "Архивировать эту игру?")
X(CONF_GAME_INFO,  "Base game, updates and DLC  —  NAND %s  ·  SD %s",
                   "Jeu de base, mises à jour et DLC  —  NAND %s  ·  SD %s",
                   "Игра, обновления и DLC  —  NAND %s  ·  SD %s")
X(CONF_ARCHIVE_NOTE, "The icon stays on the HOME Menu to redownload the game. Save data is kept.",
                   "L'icône reste sur l'écran d'accueil pour retélécharger le jeu. Sauvegardes conservées.",
                   "Значок останется в меню HOME для повторной загрузки. Сохранения не удаляются.")
X(CONF_DELETE_NOTE, "The game is removed from the HOME Menu. Save data is kept.",
                   "Le jeu disparaît de l'écran d'accueil. Les sauvegardes sont conservées.",
                   "Игра исчезнет из меню HOME. Сохранения не удаляются.")
X(BTN_CANCEL,      "Cancel",               "Annuler",                 "Отмена")
X(BTN_DELETE,      "Delete",               "Supprimer",               "Удалить")
X(CONF_HINT,       "Left / Right choose   A confirm   B back",
                   "Gauche / Droite choisir   A valider   B retour",
                   "Влево / Вправо выбор   A подтвердить   B назад")

// --- Suppression : progression et compte rendu ---
X(PROG_DELETING,   "Deleting…",            "Suppression en cours…",   "Удаление…")
X(PROG_ARCHIVING,  "Archiving…",           "Archivage en cours…",     "Архивирование…")
X(DEL_FAIL,        "Deletion failed",      "Échec de la suppression", "Не удалось удалить")
X(DEL_FAIL_PARTIAL, "Some content may have been deleted: rescan (X).",
                   "Une partie du contenu a pu être supprimée : relancez le scan (X).",
                   "Часть содержимого могла быть удалена: повторите сканирование (X).")
X(DEL_DONE,        "Deletion complete",    "Suppression terminée",    "Удаление завершено")
X(DEL_DONE_DETAIL, "\"%s\" deleted  —  %s freed in %.1f s",
                   "« %s » supprimé  —  %s libérés en %.1f s",
                   "«%s» удалено  —  освобождено %s за %.1f с")
X(GAME_DEL_FAIL,   "Game deletion failed", "Échec de la suppression du jeu", "Не удалось удалить игру")
X(GAME_ARCH_FAIL,  "Archiving failed",     "Échec de l'archivage",    "Не удалось архивировать")
X(GAME_DELETED,    "Game deleted",         "Jeu supprimé",            "Игра удалена")
X(GAME_ARCHIVED,   "Game archived",        "Jeu archivé",             "Игра архивирована")
X(GAME_DONE_DETAIL, "\"%s\"  —  %s freed (NAND + SD) in %.1f s  ·  save data kept",
                   "« %s »  —  %s libérés (NAND + SD) en %.1f s  ·  sauvegardes conservées",
                   "«%s»  —  освобождено %s (NAND + SD) за %.1f с  ·  сохранения не удалены")
X(A_CLOSE,         "A: close",             "A : fermer",              "A: закрыть")

// --- Protections ---
X(PROT_SYSDIR,     "System folder: only its contents can be deleted.",
                   "Dossier système : seul son contenu peut être supprimé.",
                   "Системная папка: удалить можно только её содержимое.")
X(PROT_NINTENDO,   "Console data: to remove a game, use \"Delete game\" (menu or Games tab).",
                   "Données de la console : pour un jeu, utilisez « Supprimer le jeu » (menu ou onglet Jeux).",
                   "Данные консоли: для игры используйте «Удалить игру» (меню или вкладка игр).")
X(PROT_EMUMMC,     "emuMMC: deleting it would erase your emuNAND.",
                   "emuMMC : sa suppression effacerait votre emuNAND.",
                   "emuMMC: удаление сотрёт вашу emuNAND.")
X(PROT_BOOTLOADER, "Bootloader (hekate): required to boot.",
                   "Bootloader (hekate) : nécessaire au démarrage.",
                   "Загрузчик (hekate): нужен для запуска.")
X(PROT_SELF,       "NXTree cannot delete itself.", "NXTree ne peut pas se supprimer lui-même.",
                   "NXTree не может удалить сам себя.")
X(PROT_BOOTFILE,   "File required to boot the CFW.", "Fichier indispensable au démarrage du CFW.",
                   "Файл, необходимый для запуска CFW.")

// --- Erreurs fatales (console texte de libnx : ASCII uniquement, le russe utilise l'anglais) ---
X(FATAL_TITLE,     "NXTree - fatal error", "NXTree - erreur fatale",  "NXTree - fatal error")
X(FATAL_PRESS,     "Press + to exit.",     "Appuyez sur + pour quitter.", "Press + to exit.")
X(FATAL_SDL_INIT,  "SDL_Init failed.",     "Echec de SDL_Init.",      "SDL_Init failed.")
X(FATAL_WINDOW,    "Unable to create the SDL window or renderer.",
                   "Impossible de creer la fenetre ou le rendu SDL.",
                   "Unable to create the SDL window or renderer.")
X(FATAL_FONT,      "Unable to load the system font (pl service).",
                   "Impossible de charger la police systeme (service pl).",
                   "Unable to load the system font (pl service).")
