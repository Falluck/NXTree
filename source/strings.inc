// strings.inc — UI text table: X(identifier, en, fr, ru, de, es, it, nl, pt, ja, zh-Hans, zh-Hant, ko)
// Included by i18n.h (enumeration) and i18n.cpp (table): the macro has one argument per
// language, so a missing translation is a compile error. The "%s", "%d"… are printf
// formats: they must be identical and in the same order in every language.

// --- Tabs ---
X(TAB_TREE,
  "Tree",  // en
  "Arborescence",  // fr
  "Дерево",  // ru
  "Baum",  // de
  "Árbol",  // es
  "Albero",  // it
  "Mappen",  // nl
  "Árvore",  // pt
  "ツリー",  // ja
  "目录树",  // zh-Hans
  "目錄樹",  // zh-Hant
  "트리")  // ko
X(TAB_EXT,
  "Extensions",  // en
  "Extensions",  // fr
  "Расширения",  // ru
  "Endungen",  // de
  "Extensiones",  // es
  "Estensioni",  // it
  "Extensies",  // nl
  "Extensões",  // pt
  "拡張子",  // ja
  "扩展名",  // zh-Hans
  "副檔名",  // zh-Hant
  "확장자")  // ko
X(TAB_GAMES,
  "Installed games",  // en
  "Jeux installés",  // fr
  "Установленные игры",  // ru
  "Installierte Spiele",  // de
  "Juegos instalados",  // es
  "Giochi installati",  // it
  "Geïnstalleerde games",  // nl
  "Jogos instalados",  // pt
  "インストール済みゲーム",  // ja
  "已安装的游戏",  // zh-Hans
  "已安裝的遊戲",  // zh-Hant
  "설치된 게임")  // ko
// --- Top bar ---
X(HDR_SPACE,
  "sdmc:/  ·  Used %s  ·  Free %s  ·  Total %s",  // en
  "sdmc:/  ·  Utilisé %s  ·  Libre %s  ·  Total %s",  // fr
  "sdmc:/  ·  Занято %s  ·  Свободно %s  ·  Всего %s",  // ru
  "sdmc:/  ·  Belegt %s  ·  Frei %s  ·  Gesamt %s",  // de
  "sdmc:/  ·  Usado %s  ·  Libre %s  ·  Total %s",  // es
  "sdmc:/  ·  Usato %s  ·  Libero %s  ·  Totale %s",  // it
  "sdmc:/  ·  Gebruikt %s  ·  Vrij %s  ·  Totaal %s",  // nl
  "sdmc:/  ·  Usado %s  ·  Livre %s  ·  Total %s",  // pt
  "sdmc:/  ·  使用済み %s  ·  空き %s  ·  合計 %s",  // ja
  "sdmc:/  ·  已用 %s  ·  可用 %s  ·  总计 %s",  // zh-Hans
  "sdmc:/  ·  已用 %s  ·  可用 %s  ·  總計 %s",  // zh-Hant
  "sdmc:/  ·  사용 %s  ·  여유 %s  ·  전체 %s")  // ko
X(HDR_APPLET,
  "Applet mode",  // en
  "Mode applet",  // fr
  "Режим апплета",  // ru
  "Applet-Modus",  // de
  "Modo applet",  // es
  "Modalità applet",  // it
  "Appletmodus",  // nl
  "Modo applet",  // pt
  "アプレットモード",  // ja
  "Applet 模式",  // zh-Hans
  "Applet 模式",  // zh-Hant
  "애플릿 모드")  // ko
X(HDR_TRUNCATED,
  "Incomplete scan: not enough memory",  // en
  "Scan incomplet : mémoire insuffisante",  // fr
  "Сканирование неполное: мало памяти",  // ru
  "Scan unvollständig: zu wenig Speicher",  // de
  "Escaneo incompleto: memoria insuficiente",  // es
  "Scansione incompleta: memoria insufficiente",  // it
  "Scan onvolledig: te weinig geheugen",  // nl
  "Verificação incompleta: memória insuficiente",  // pt
  "スキャン未完了：メモリ不足",  // ja
  "扫描不完整：内存不足",  // zh-Hans
  "掃描不完整：記憶體不足",  // zh-Hant
  "스캔 미완료: 메모리 부족")  // ko
X(HDR_SUMMARY,
  "Scan %.1f s  ·  %s files  ·  %s folders  ·  %u error(s)  ·  cluster %s",  // en
  "Scan %.1f s  ·  %s fichiers  ·  %s dossiers  ·  %u erreur(s)  ·  cluster %s",  // fr
  "Скан %.1f с  ·  файлов: %s  ·  папок: %s  ·  ошибок: %u  ·  кластер %s",  // ru
  "Scan %.1f s  ·  %s Dateien  ·  %s Ordner  ·  %u Fehler  ·  Cluster %s",  // de
  "Escaneo %.1f s  ·  %s archivos  ·  %s carpetas  ·  %u error(es)  ·  clúster %s",  // es
  "Scansione %.1f s  ·  %s file  ·  %s cartelle  ·  %u errori  ·  cluster %s",  // it
  "Scan %.1f s  ·  %s bestanden  ·  %s mappen  ·  %u fout(en)  ·  cluster %s",  // nl
  "Verificação %.1f s  ·  %s arquivos  ·  %s pastas  ·  %u erro(s)  ·  cluster %s",  // pt
  "スキャン %.1f 秒  ·  ファイル %s  ·  フォルダ %s  ·  エラー %u  ·  クラスタ %s",  // ja
  "扫描 %.1f 秒  ·  %s 个文件  ·  %s 个文件夹  ·  %u 个错误  ·  簇 %s",  // zh-Hans
  "掃描 %.1f 秒  ·  %s 個檔案  ·  %s 個資料夾  ·  %u 個錯誤  ·  叢集 %s",  // zh-Hant
  "스캔 %.1f초  ·  파일 %s개  ·  폴더 %s개  ·  오류 %u개  ·  클러스터 %s")  // ko
// --- "Applet mode" window ---
X(NOTICE_TITLE,
  "Applet mode detected",  // en
  "Mode applet détecté",  // fr
  "Обнаружен режим апплета",  // ru
  "Applet-Modus erkannt",  // de
  "Modo applet detectado",  // es
  "Modalità applet rilevata",  // it
  "Appletmodus gedetecteerd",  // nl
  "Modo applet detectado",  // pt
  "アプレットモードを検出しました",  // ja
  "检测到 Applet 模式",  // zh-Hans
  "偵測到 Applet 模式",  // zh-Hant
  "애플릿 모드 감지됨")  // ko
X(NOTICE_L1,
  "NXTree was launched from the Album: available memory is limited.",  // en
  "NXTree a été lancé depuis l'Album : la mémoire disponible est limitée.",  // fr
  "NXTree запущен из Альбома: доступная память ограничена.",  // ru
  "NXTree wurde über das Album gestartet: Der verfügbare Speicher ist begrenzt.",  // de
  "NXTree se ha iniciado desde el Álbum: la memoria disponible es limitada.",  // es
  "NXTree è stato avviato dall'Album: la memoria disponibile è limitata.",  // it
  "NXTree is gestart vanuit het Album: het beschikbare geheugen is beperkt.",  // nl
  "O NXTree foi iniciado pelo Álbum: a memória disponível é limitada.",  // pt
  "NXTreeはアルバムから起動されたため、使用できるメモリが限られています。",  // ja
  "NXTree 是从相册启动的：可用内存有限。",  // zh-Hans
  "NXTree 是從相簿啟動的：可用記憶體有限。",  // zh-Hant
  "NXTree가 앨범에서 실행되어 사용 가능한 메모리가 제한됩니다.")  // ko
X(NOTICE_L2,
  "On a very full SD card, the scan may be incomplete.",  // en
  "Sur une carte SD très remplie, le scan pourra être incomplet.",  // fr
  "На сильно заполненной SD-карте сканирование может быть неполным.",  // ru
  "Auf einer sehr vollen SD-Karte kann der Scan unvollständig sein.",  // de
  "En una tarjeta SD muy llena, el escaneo puede quedar incompleto.",  // es
  "Su una scheda SD molto piena, la scansione potrebbe essere incompleta.",  // it
  "Op een erg volle SD-kaart kan de scan onvolledig zijn.",  // nl
  "Em um cartão SD muito cheio, a verificação pode ficar incompleta.",  // pt
  "空き容量の少ないSDカードでは、スキャンが完了しない場合があります。",  // ja
  "SD 卡文件很多时，扫描可能不完整。",  // zh-Hans
  "SD 卡檔案很多時，掃描可能不完整。",  // zh-Hant
  "SD 카드가 매우 가득 찬 경우 스캔이 완료되지 않을 수 있습니다.")  // ko
X(NOTICE_L3,
  "Tip: launch NXTree by holding R while starting a game.",  // en
  "Conseil : lancez NXTree en maintenant R au démarrage d'un jeu.",  // fr
  "Совет: запускайте NXTree, удерживая R при запуске игры.",  // ru
  "Tipp: Starte NXTree, indem du beim Starten eines Spiels R gedrückt hältst.",  // de
  "Consejo: inicia NXTree manteniendo pulsado R al abrir un juego.",  // es
  "Suggerimento: avvia NXTree tenendo premuto R mentre avvii un gioco.",  // it
  "Tip: start NXTree door R ingedrukt te houden bij het starten van een game.",  // nl
  "Dica: inicie o NXTree segurando R ao abrir um jogo.",  // pt
  "ヒント：ゲームの起動時にRを押し続けてNXTreeを起動してください。",  // ja
  "提示：启动游戏时按住 R 来启动 NXTree。",  // zh-Hans
  "提示：啟動遊戲時按住 R 來啟動 NXTree。",  // zh-Hant
  "팁: 게임을 실행할 때 R을 누른 채로 NXTree를 실행하세요.")  // ko
X(NOTICE_CONTINUE,
  "A: continue",  // en
  "A : continuer",  // fr
  "A: продолжить",  // ru
  "A: weiter",  // de
  "A: continuar",  // es
  "A: continua",  // it
  "A: doorgaan",  // nl
  "A: continuar",  // pt
  "A：続ける",  // ja
  "A：继续",  // zh-Hans
  "A：繼續",  // zh-Hant
  "A: 계속")  // ko
// --- Columns ---
X(COL_NAME,
  "Name",  // en
  "Nom",  // fr
  "Имя",  // ru
  "Name",  // de
  "Nombre",  // es
  "Nome",  // it
  "Naam",  // nl
  "Nome",  // pt
  "名前",  // ja
  "名称",  // zh-Hans
  "名稱",  // zh-Hant
  "이름")  // ko
X(COL_PCT_PARENT,
  "% parent",  // en
  "% parent",  // fr
  "% род.",  // ru
  "% übergeord.",  // de
  "% padre",  // es
  "% padre",  // it
  "% bovenl.",  // nl
  "% pai",  // pt
  "% 親",  // ja
  "% 上级",  // zh-Hans
  "% 上層",  // zh-Hant
  "% 상위")  // ko
X(COL_SIZE,
  "Size",  // en
  "Taille",  // fr
  "Размер",  // ru
  "Größe",  // de
  "Tamaño",  // es
  "Dimens.",  // it
  "Grootte",  // nl
  "Tamanho",  // pt
  "サイズ",  // ja
  "大小",  // zh-Hans
  "大小",  // zh-Hant
  "크기")  // ko
X(COL_ALLOC,
  "Allocated",  // en
  "Allouée",  // fr
  "Выдел.",  // ru
  "Belegt",  // de
  "Asignado",  // es
  "Allocato",  // it
  "Toegewez.",  // nl
  "Alocado",  // pt
  "割当",  // ja
  "占用",  // zh-Hans
  "佔用",  // zh-Hant
  "할당")  // ko
X(COL_FILES_SHORT,
  "Files",  // en
  "Fich.",  // fr
  "Файл.",  // ru
  "Dat.",  // de
  "Arch.",  // es
  "File",  // it
  "Best.",  // nl
  "Arq.",  // pt
  "ファイル",  // ja
  "文件",  // zh-Hans
  "檔案",  // zh-Hant
  "파일")  // ko
X(COL_DIRS_SHORT,
  "Dirs",  // en
  "Doss.",  // fr
  "Папк.",  // ru
  "Ordn.",  // de
  "Carp.",  // es
  "Cart.",  // it
  "Map.",  // nl
  "Past.",  // pt
  "フォルダ",  // ja
  "文件夹",  // zh-Hans
  "資料夾",  // zh-Hant
  "폴더")  // ko
X(COL_EXT,
  "Extension",  // en
  "Extension",  // fr
  "Расширение",  // ru
  "Endung",  // de
  "Extensión",  // es
  "Estensione",  // it
  "Extensie",  // nl
  "Extensão",  // pt
  "拡張子",  // ja
  "扩展名",  // zh-Hans
  "副檔名",  // zh-Hant
  "확장자")  // ko
X(COL_PCT_TOTAL,
  "% total",  // en
  "% total",  // fr
  "% всего",  // ru
  "% gesamt",  // de
  "% total",  // es
  "% totale",  // it
  "% totaal",  // nl
  "% total",  // pt
  "% 全体",  // ja
  "% 总计",  // zh-Hans
  "% 總計",  // zh-Hant
  "% 전체")  // ko
X(COL_FILES,
  "Files",  // en
  "Fichiers",  // fr
  "Файлы",  // ru
  "Dateien",  // de
  "Archivos",  // es
  "File",  // it
  "Bestanden",  // nl
  "Arquivos",  // pt
  "ファイル",  // ja
  "文件",  // zh-Hans
  "檔案",  // zh-Hant
  "파일")  // ko
X(COL_GAME,
  "Game",  // en
  "Jeu",  // fr
  "Игра",  // ru
  "Spiel",  // de
  "Juego",  // es
  "Gioco",  // it
  "Game",  // nl
  "Jogo",  // pt
  "ゲーム",  // ja
  "游戏",  // zh-Hans
  "遊戲",  // zh-Hant
  "게임")  // ko
X(COL_TOTAL,
  "Total",  // en
  "Total",  // fr
  "Всего",  // ru
  "Gesamt",  // de
  "Total",  // es
  "Totale",  // it
  "Totaal",  // nl
  "Total",  // pt
  "合計",  // ja
  "总计",  // zh-Hans
  "總計",  // zh-Hant
  "합계")  // ko
// --- Treemap ---
X(MAP_TITLE,
  "Treemap: %s",  // en
  "Treemap : %s",  // fr
  "Карта: %s",  // ru
  "Treemap: %s",  // de
  "Mapa: %s",  // es
  "Mappa: %s",  // it
  "Treemap: %s",  // nl
  "Mapa: %s",  // pt
  "ツリーマップ：%s",  // ja
  "树状图：%s",  // zh-Hans
  "樹狀圖：%s",  // zh-Hant
  "트리맵: %s")  // ko
X(MAP_HIGHLIGHT,
  "%s highlighted",  // en
  "%s en surbrillance",  // fr
  "выделено: %s",  // ru
  "%s hervorgehoben",  // de
  "%s resaltado",  // es
  "%s evidenziato",  // it
  "%s gemarkeerd",  // nl
  "%s destacado",  // pt
  "%s を強調表示",  // ja
  "已突出显示 %s",  // zh-Hans
  "已突顯 %s",  // zh-Hant
  "%s 강조 표시")  // ko
X(MAP_ZOOM,
  "Y zoom in",  // en
  "Y zoomer",  // fr
  "Y приблизить",  // ru
  "Y vergrößern",  // de
  "Y acercar",  // es
  "Y ingrandisci",  // it
  "Y inzoomen",  // nl
  "Y aproximar",  // pt
  "Y ズームイン",  // ja
  "Y 放大",  // zh-Hans
  "Y 放大",  // zh-Hant
  "Y 확대")  // ko
X(MAP_ZOOM_OUT,
  "Y zoom in / out",  // en
  "Y zoomer / dézoomer",  // fr
  "Y приблизить / отдалить",  // ru
  "Y vergrößern / verkleinern",  // de
  "Y acercar / alejar",  // es
  "Y ingrandisci / riduci",  // it
  "Y in- / uitzoomen",  // nl
  "Y aproximar / afastar",  // pt
  "Y ズームイン / アウト",  // ja
  "Y 放大 / 缩小",  // zh-Hans
  "Y 放大 / 縮小",  // zh-Hant
  "Y 확대 / 축소")  // ko
// --- Bottom bar ---
X(FOOT_FILES,
  "%s files",  // en
  "%s fichiers",  // fr
  "файлов: %s",  // ru
  "%s Dateien",  // de
  "%s archivos",  // es
  "%s file",  // it
  "%s bestanden",  // nl
  "%s arquivos",  // pt
  "ファイル %s 件",  // ja
  "%s 个文件",  // zh-Hans
  "%s 個檔案",  // zh-Hant
  "파일 %s개")  // ko
X(FOOT_GAME,
  "Game: %s",  // en
  "Jeu : %s",  // fr
  "Игра: %s",  // ru
  "Spiel: %s",  // de
  "Juego: %s",  // es
  "Gioco: %s",  // it
  "Game: %s",  // nl
  "Jogo: %s",  // pt
  "ゲーム：%s",  // ja
  "游戏：%s",  // zh-Hans
  "遊戲：%s",  // zh-Hant
  "게임: %s")  // ko
X(FOOT_EXT,
  "%s   —   %s  ·  %s files  ·  %s",  // en
  "%s   —   %s  ·  %s fichiers  ·  %s",  // fr
  "%s   —   %s  ·  файлов: %s  ·  %s",  // ru
  "%s   —   %s  ·  %s Dateien  ·  %s",  // de
  "%s   —   %s  ·  %s archivos  ·  %s",  // es
  "%s   —   %s  ·  %s file  ·  %s",  // it
  "%s   —   %s  ·  %s bestanden  ·  %s",  // nl
  "%s   —   %s  ·  %s arquivos  ·  %s",  // pt
  "%s   —   %s  ·  ファイル %s 件  ·  %s",  // ja
  "%s   —   %s  ·  %s 个文件  ·  %s",  // zh-Hans
  "%s   —   %s  ·  %s 個檔案  ·  %s",  // zh-Hant
  "%s   —   %s  ·  파일 %s개  ·  %s")  // ko
X(HINT_TREE,
  "L/R tab  A expand  B parent  Y zoom  - menu  X rescan  + quit",  // en
  "L/R onglet  A déplier  B parent  Y zoom  - menu  X rescanner  + quitter",  // fr
  "L/R вкладка  A раскрыть  B вверх  Y масштаб  - меню  X скан  + выход",  // ru
  "L/R Tab  A aufklappen  B zurück  Y Zoom  - Menü  X neu scannen  + Ende",  // de
  "L/R pestaña  A desplegar  B subir  Y zoom  - menú  X reescanear  + salir",  // es
  "L/R scheda  A espandi  B su  Y zoom  - menu  X riscansiona  + esci",  // it
  "L/R tab  A uitklappen  B omhoog  Y zoom  - menu  X opnieuw  + stoppen",  // nl
  "L/R aba  A expandir  B voltar  Y zoom  - menu  X verificar  + sair",  // pt
  "L/R タブ  A 展開  B 上へ  Y ズーム  - メニュー  X 再スキャン  + 終了",  // ja
  "L/R 标签  A 展开  B 上级  Y 缩放  - 菜单  X 重新扫描  + 退出",  // zh-Hans
  "L/R 分頁  A 展開  B 上層  Y 縮放  - 選單  X 重新掃描  + 離開",  // zh-Hant
  "L/R 탭  A 펼치기  B 상위  Y 확대  - 메뉴  X 다시 스캔  + 종료")  // ko
X(HINT_EXT,
  "L/R tab  ZL/ZR page  Y zoom  - menu  X rescan  + quit",  // en
  "L/R onglet  ZL/ZR page  Y zoom  - menu  X rescanner  + quitter",  // fr
  "L/R вкладка  ZL/ZR стр.  Y масштаб  - меню  X скан  + выход",  // ru
  "L/R Tab  ZL/ZR Seite  Y Zoom  - Menü  X neu scannen  + Ende",  // de
  "L/R pestaña  ZL/ZR página  Y zoom  - menú  X reescanear  + salir",  // es
  "L/R scheda  ZL/ZR pagina  Y zoom  - menu  X riscansiona  + esci",  // it
  "L/R tab  ZL/ZR pagina  Y zoom  - menu  X opnieuw  + stoppen",  // nl
  "L/R aba  ZL/ZR página  Y zoom  - menu  X verificar  + sair",  // pt
  "L/R タブ  ZL/ZR ページ  Y ズーム  - メニュー  X 再スキャン  + 終了",  // ja
  "L/R 标签  ZL/ZR 翻页  Y 缩放  - 菜单  X 重新扫描  + 退出",  // zh-Hans
  "L/R 分頁  ZL/ZR 翻頁  Y 縮放  - 選單  X 重新掃描  + 離開",  // zh-Hant
  "L/R 탭  ZL/ZR 페이지  Y 확대  - 메뉴  X 다시 스캔  + 종료")  // ko
X(HINT_GAMES,
  "L/R tab  ZL/ZR page  - menu  X rescan  + quit",  // en
  "L/R onglet  ZL/ZR page  - menu  X rescanner  + quitter",  // fr
  "L/R вкладка  ZL/ZR стр.  - меню  X скан  + выход",  // ru
  "L/R Tab  ZL/ZR Seite  - Menü  X neu scannen  + Ende",  // de
  "L/R pestaña  ZL/ZR página  - menú  X reescanear  + salir",  // es
  "L/R scheda  ZL/ZR pagina  - menu  X riscansiona  + esci",  // it
  "L/R tab  ZL/ZR pagina  - menu  X opnieuw  + stoppen",  // nl
  "L/R aba  ZL/ZR página  - menu  X verificar  + sair",  // pt
  "L/R タブ  ZL/ZR ページ  - メニュー  X 再スキャン  + 終了",  // ja
  "L/R 标签  ZL/ZR 翻页  - 菜单  X 重新扫描  + 退出",  // zh-Hans
  "L/R 分頁  ZL/ZR 翻頁  - 選單  X 重新掃描  + 離開",  // zh-Hant
  "L/R 탭  ZL/ZR 페이지  - 메뉴  X 다시 스캔  + 종료")  // ko
X(HINT_TAB,
  "L/R tab  - menu  X rescan  + quit",  // en
  "L/R onglet  - menu  X rescanner  + quitter",  // fr
  "L/R вкладка  - меню  X скан  + выход",  // ru
  "L/R Tab  - Menü  X neu scannen  + Ende",  // de
  "L/R pestaña  - menú  X reescanear  + salir",  // es
  "L/R scheda  - menu  X riscansiona  + esci",  // it
  "L/R tab  - menu  X opnieuw  + stoppen",  // nl
  "L/R aba  - menu  X verificar  + sair",  // pt
  "L/R タブ  - メニュー  X 再スキャン  + 終了",  // ja
  "L/R 标签  - 菜单  X 重新扫描  + 退出",  // zh-Hans
  "L/R 分頁  - 選單  X 重新掃描  + 離開",  // zh-Hant
  "L/R 탭  - 메뉴  X 다시 스캔  + 종료")  // ko
X(HINT_SCAN,
  "B cancel scan  + quit",  // en
  "B annuler le scan  + quitter",  // fr
  "B отменить скан  + выход",  // ru
  "B Scan abbrechen  + Ende",  // de
  "B cancelar escaneo  + salir",  // es
  "B annulla scansione  + esci",  // it
  "B scan annuleren  + stoppen",  // nl
  "B cancelar verificação  + sair",  // pt
  "B スキャン中止  + 終了",  // ja
  "B 取消扫描  + 退出",  // zh-Hans
  "B 取消掃描  + 離開",  // zh-Hant
  "B 스캔 취소  + 종료")  // ko
X(HINT_MESSAGE,
  "X rescan  + quit",  // en
  "X relancer le scan  + quitter",  // fr
  "X повторить скан  + выход",  // ru
  "X neu scannen  + Ende",  // de
  "X reescanear  + salir",  // es
  "X riscansiona  + esci",  // it
  "X opnieuw scannen  + stoppen",  // nl
  "X verificar de novo  + sair",  // pt
  "X 再スキャン  + 終了",  // ja
  "X 重新扫描  + 退出",  // zh-Hans
  "X 重新掃描  + 離開",  // zh-Hant
  "X 다시 스캔  + 종료")  // ko
// --- Scan ---
X(SCAN_RUNNING,
  "Scanning SD card…",  // en
  "Analyse de la carte SD…",  // fr
  "Сканирование SD-карты…",  // ru
  "SD-Karte wird gescannt…",  // de
  "Escaneando la tarjeta SD…",  // es
  "Scansione della scheda SD…",  // it
  "SD-kaart scannen…",  // nl
  "Verificando o cartão SD…",  // pt
  "SDカードをスキャン中…",  // ja
  "正在扫描 SD 卡…",  // zh-Hans
  "正在掃描 SD 卡…",  // zh-Hant
  "SD 카드 스캔 중…")  // ko
X(SCAN_FINALIZING,
  "Finalizing…",  // en
  "Finalisation…",  // fr
  "Завершение…",  // ru
  "Abschließen…",  // de
  "Finalizando…",  // es
  "Completamento…",  // it
  "Afronden…",  // nl
  "Finalizando…",  // pt
  "仕上げ中…",  // ja
  "正在完成…",  // zh-Hans
  "正在完成…",  // zh-Hant
  "마무리 중…")  // ko
X(SCAN_COUNTS,
  "%s files  ·  %s folders  ·  %s",  // en
  "%s fichiers  ·  %s dossiers  ·  %s",  // fr
  "файлов: %s  ·  папок: %s  ·  %s",  // ru
  "%s Dateien  ·  %s Ordner  ·  %s",  // de
  "%s archivos  ·  %s carpetas  ·  %s",  // es
  "%s file  ·  %s cartelle  ·  %s",  // it
  "%s bestanden  ·  %s mappen  ·  %s",  // nl
  "%s arquivos  ·  %s pastas  ·  %s",  // pt
  "ファイル %s  ·  フォルダ %s  ·  %s",  // ja
  "%s 个文件  ·  %s 个文件夹  ·  %s",  // zh-Hans
  "%s 個檔案  ·  %s 個資料夾  ·  %s",  // zh-Hant
  "파일 %s개  ·  폴더 %s개  ·  %s")  // ko
X(SCAN_TIME,
  "Time: %.1f s   ·   Errors: %u",  // en
  "Durée : %.1f s   ·   Erreurs : %u",  // fr
  "Время: %.1f с   ·   Ошибок: %u",  // ru
  "Dauer: %.1f s   ·   Fehler: %u",  // de
  "Tiempo: %.1f s   ·   Errores: %u",  // es
  "Tempo: %.1f s   ·   Errori: %u",  // it
  "Tijd: %.1f s   ·   Fouten: %u",  // nl
  "Tempo: %.1f s   ·   Erros: %u",  // pt
  "経過時間：%.1f 秒   ·   エラー：%u",  // ja
  "用时：%.1f 秒   ·   错误：%u",  // zh-Hans
  "用時：%.1f 秒   ·   錯誤：%u",  // zh-Hant
  "시간: %.1f초   ·   오류: %u")  // ko
X(SCAN_SORTING,
  "Computing sizes and sorting…",  // en
  "Calcul des tailles et tri…",  // fr
  "Подсчёт размеров и сортировка…",  // ru
  "Größen werden berechnet und sortiert…",  // de
  "Calculando tamaños y ordenando…",  // es
  "Calcolo delle dimensioni e ordinamento…",  // it
  "Groottes berekenen en sorteren…",  // nl
  "Calculando tamanhos e ordenando…",  // pt
  "サイズを計算して並べ替え中…",  // ja
  "正在计算大小并排序…",  // zh-Hans
  "正在計算大小並排序…",  // zh-Hant
  "크기 계산 및 정렬 중…")  // ko
X(SCAN_CANCELLED,
  "Scan cancelled",  // en
  "Scan annulé",  // fr
  "Сканирование отменено",  // ru
  "Scan abgebrochen",  // de
  "Escaneo cancelado",  // es
  "Scansione annullata",  // it
  "Scan geannuleerd",  // nl
  "Verificação cancelada",  // pt
  "スキャンを中止しました",  // ja
  "扫描已取消",  // zh-Hans
  "掃描已取消",  // zh-Hant
  "스캔이 취소됨")  // ko
X(SD_OPEN_FAIL,
  "Unable to open the SD card",  // en
  "Impossible d'ouvrir la carte SD",  // fr
  "Не удалось открыть SD-карту",  // ru
  "SD-Karte kann nicht geöffnet werden",  // de
  "No se puede abrir la tarjeta SD",  // es
  "Impossibile aprire la scheda SD",  // it
  "Kan de SD-kaart niet openen",  // nl
  "Não foi possível abrir o cartão SD",  // pt
  "SDカードを開けません",  // ja
  "无法打开 SD 卡",  // zh-Hans
  "無法開啟 SD 卡",  // zh-Hant
  "SD 카드를 열 수 없습니다")  // ko
X(RESULT_CODE,
  "Result code: 0x%08X (module %u, description %u)",  // en
  "Code Result : 0x%08X (module %u, description %u)",  // fr
  "Код Result: 0x%08X (модуль %u, описание %u)",  // ru
  "Result-Code: 0x%08X (Modul %u, Beschreibung %u)",  // de
  "Código Result: 0x%08X (módulo %u, descripción %u)",  // es
  "Codice Result: 0x%08X (modulo %u, descrizione %u)",  // it
  "Result-code: 0x%08X (module %u, beschrijving %u)",  // nl
  "Código Result: 0x%08X (módulo %u, descrição %u)",  // pt
  "Resultコード：0x%08X（モジュール %u、説明 %u）",  // ja
  "Result 代码：0x%08X（模块 %u，描述 %u）",  // zh-Hans
  "Result 代碼：0x%08X（模組 %u，描述 %u）",  // zh-Hant
  "Result 코드: 0x%08X (모듈 %u, 설명 %u)")  // ko
// --- Extensions ---
X(EXT_CONTENTS,
  "Nintendo contents",  // en
  "Contenus Nintendo",  // fr
  "Контент Nintendo",  // ru
  "Nintendo-Inhalte",  // de
  "Contenido de Nintendo",  // es
  "Contenuti Nintendo",  // it
  "Nintendo-content",  // nl
  "Conteúdo da Nintendo",  // pt
  "Nintendoコンテンツ",  // ja
  "Nintendo 内容",  // zh-Hans
  "Nintendo 內容",  // zh-Hant
  "Nintendo 콘텐츠")  // ko
X(EXT_NONE,
  "(no extension)",  // en
  "(sans extension)",  // fr
  "(без расширения)",  // ru
  "(keine Endung)",  // de
  "(sin extensión)",  // es
  "(senza estensione)",  // it
  "(geen extensie)",  // nl
  "(sem extensão)",  // pt
  "（拡張子なし）",  // ja
  "（无扩展名）",  // zh-Hans
  "（無副檔名）",  // zh-Hant
  "(확장자 없음)")  // ko
// --- Installed games ---
X(GAMES_LOADING,
  "Loading installed games… %d / %d",  // en
  "Chargement des jeux installés… %d / %d",  // fr
  "Загрузка установленных игр… %d / %d",  // ru
  "Installierte Spiele werden geladen… %d / %d",  // de
  "Cargando juegos instalados… %d / %d",  // es
  "Caricamento dei giochi installati… %d / %d",  // it
  "Geïnstalleerde games laden… %d / %d",  // nl
  "Carregando jogos instalados… %d / %d",  // pt
  "インストール済みのゲームを読み込み中… %d / %d",  // ja
  "正在加载已安装的游戏… %d / %d",  // zh-Hans
  "正在載入已安裝的遊戲… %d / %d",  // zh-Hant
  "설치된 게임 불러오는 중… %d / %d")  // ko
X(GAMES_ERROR,
  "Unable to list installed games",  // en
  "Impossible de lister les jeux installés",  // fr
  "Не удалось получить список игр",  // ru
  "Installierte Spiele können nicht aufgelistet werden",  // de
  "No se pueden listar los juegos instalados",  // es
  "Impossibile elencare i giochi installati",  // it
  "Kan geïnstalleerde games niet weergeven",  // nl
  "Não foi possível listar os jogos instalados",  // pt
  "インストール済みのゲームを取得できません",  // ja
  "无法列出已安装的游戏",  // zh-Hans
  "無法列出已安裝的遊戲",  // zh-Hant
  "설치된 게임 목록을 가져올 수 없습니다")  // ko
X(GAMES_NONE,
  "No games installed",  // en
  "Aucun jeu installé",  // fr
  "Нет установленных игр",  // ru
  "Keine Spiele installiert",  // de
  "No hay juegos instalados",  // es
  "Nessun gioco installato",  // it
  "Geen games geïnstalleerd",  // nl
  "Nenhum jogo instalado",  // pt
  "インストールされたゲームはありません",  // ja
  "未安装任何游戏",  // zh-Hans
  "未安裝任何遊戲",  // zh-Hant
  "설치된 게임이 없습니다")  // ko
X(GAMES_MAP,
  "Games breakdown (NAND + SD)",  // en
  "Répartition des jeux (NAND + SD)",  // fr
  "Распределение игр (NAND + SD)",  // ru
  "Spiele-Aufteilung (NAND + SD)",  // de
  "Reparto de juegos (NAND + SD)",  // es
  "Ripartizione dei giochi (NAND + SD)",  // it
  "Verdeling van games (NAND + SD)",  // nl
  "Distribuição dos jogos (NAND + SD)",  // pt
  "ゲームの内訳（NAND + SD）",  // ja
  "游戏占用分布（NAND + SD）",  // zh-Hans
  "遊戲佔用分布（NAND + SD）",  // zh-Hant
  "게임 분포 (NAND + SD)")  // ko
X(GAMES_FOOT,
  "%s games   —   NAND %s  ·  SD %s  ·  Total %s",  // en
  "%s jeux   —   NAND %s  ·  SD %s  ·  Total %s",  // fr
  "Игр: %s   —   NAND %s  ·  SD %s  ·  Всего %s",  // ru
  "%s Spiele   —   NAND %s  ·  SD %s  ·  Gesamt %s",  // de
  "%s juegos   —   NAND %s  ·  SD %s  ·  Total %s",  // es
  "%s giochi   —   NAND %s  ·  SD %s  ·  Totale %s",  // it
  "%s games   —   NAND %s  ·  SD %s  ·  Totaal %s",  // nl
  "%s jogos   —   NAND %s  ·  SD %s  ·  Total %s",  // pt
  "ゲーム %s 本   —   NAND %s  ·  SD %s  ·  合計 %s",  // ja
  "%s 个游戏   —   NAND %s  ·  SD %s  ·  总计 %s",  // zh-Hans
  "%s 個遊戲   —   NAND %s  ·  SD %s  ·  總計 %s",  // zh-Hant
  "게임 %s개   —   NAND %s  ·  SD %s  ·  합계 %s")  // ko
X(GAME_TOTAL,
  "Total size: %s",  // en
  "Taille totale : %s",  // fr
  "Общий размер: %s",  // ru
  "Gesamtgröße: %s",  // de
  "Tamaño total: %s",  // es
  "Dimensione totale: %s",  // it
  "Totale grootte: %s",  // nl
  "Tamanho total: %s",  // pt
  "合計サイズ：%s",  // ja
  "总大小：%s",  // zh-Hans
  "總大小：%s",  // zh-Hant
  "전체 크기: %s")  // ko
X(GAME_BASE,
  "Base game",  // en
  "Jeu de base",  // fr
  "Основная игра",  // ru
  "Hauptspiel",  // de
  "Juego base",  // es
  "Gioco base",  // it
  "Basisgame",  // nl
  "Jogo base",  // pt
  "本編",  // ja
  "游戏本体",  // zh-Hans
  "遊戲本體",  // zh-Hant
  "기본 게임")  // ko
X(GAME_UPDATE,
  "Update",  // en
  "Mise à jour",  // fr
  "Обновление",  // ru
  "Update",  // de
  "Actualización",  // es
  "Aggiornamento",  // it
  "Update",  // nl
  "Atualização",  // pt
  "更新データ",  // ja
  "更新",  // zh-Hans
  "更新",  // zh-Hant
  "업데이트")  // ko
X(GAME_DLC,
  "Add-on content (DLC)",  // en
  "Contenus additionnels (DLC)",  // fr
  "Дополнения (DLC)",  // ru
  "Zusatzinhalte (DLC)",  // de
  "Contenido adicional (DLC)",  // es
  "Contenuti aggiuntivi (DLC)",  // it
  "Extra content (DLC)",  // nl
  "Conteúdo adicional (DLC)",  // pt
  "追加コンテンツ（DLC）",  // ja
  "追加内容（DLC）",  // zh-Hans
  "追加內容（DLC）",  // zh-Hant
  "추가 콘텐츠(DLC)")  // ko
// --- Menu (- button) ---
X(MENU_DEL_DIR,
  "Delete folder…",  // en
  "Supprimer le dossier…",  // fr
  "Удалить папку…",  // ru
  "Ordner löschen…",  // de
  "Eliminar carpeta…",  // es
  "Elimina cartella…",  // it
  "Map verwijderen…",  // nl
  "Excluir pasta…",  // pt
  "フォルダを削除…",  // ja
  "删除文件夹…",  // zh-Hans
  "刪除資料夾…",  // zh-Hant
  "폴더 삭제…")  // ko
X(MENU_DEL_FILE,
  "Delete file…",  // en
  "Supprimer le fichier…",  // fr
  "Удалить файл…",  // ru
  "Datei löschen…",  // de
  "Eliminar archivo…",  // es
  "Elimina file…",  // it
  "Bestand verwijderen…",  // nl
  "Excluir arquivo…",  // pt
  "ファイルを削除…",  // ja
  "删除文件…",  // zh-Hans
  "刪除檔案…",  // zh-Hant
  "파일 삭제…")  // ko
X(MENU_DEL_GAME,
  "Delete game \"%s\"…",  // en
  "Supprimer le jeu « %s »…",  // fr
  "Удалить игру «%s»…",  // ru
  "Spiel „%s“ löschen…",  // de
  "Eliminar el juego «%s»…",  // es
  "Elimina il gioco «%s»…",  // it
  "Game ‘%s’ verwijderen…",  // nl
  "Excluir o jogo “%s”…",  // pt
  "ゲーム「%s」を削除…",  // ja
  "删除游戏“%s”…",  // zh-Hans
  "刪除遊戲「%s」…",  // zh-Hant
  "게임 '%s' 삭제…")  // ko
X(MENU_ARCHIVE,
  "Archive game (keep icon)…",  // en
  "Archiver le jeu (garder l'icône)…",  // fr
  "Архивировать игру (оставить значок)…",  // ru
  "Spiel archivieren (Symbol behalten)…",  // de
  "Archivar el juego (mantener el icono)…",  // es
  "Archivia il gioco (mantieni l'icona)…",  // it
  "Game archiveren (icoon behouden)…",  // nl
  "Arquivar o jogo (manter o ícone)…",  // pt
  "ソフトを整理（アイコンは残す）…",  // ja
  "整理软件（保留图标）…",  // zh-Hans
  "整理軟體（保留圖示）…",  // zh-Hant
  "소프트웨어 정리 (아이콘 유지)…")  // ko
X(MENU_ZOOM,
  "Zoom treemap into this folder",  // en
  "Zoomer la treemap sur ce dossier",  // fr
  "Приблизить карту к этой папке",  // ru
  "Treemap auf diesen Ordner zoomen",  // de
  "Acercar el mapa a esta carpeta",  // es
  "Ingrandisci la mappa su questa cartella",  // it
  "Treemap inzoomen op deze map",  // nl
  "Aproximar o mapa nesta pasta",  // pt
  "このフォルダにズーム",  // ja
  "将树状图缩放到此文件夹",  // zh-Hans
  "將樹狀圖縮放到此資料夾",  // zh-Hant
  "이 폴더로 트리맵 확대")  // ko
X(MENU_CLUSTER,
  "Cluster size: %s (change)",  // en
  "Taille de cluster : %s (changer)",  // fr
  "Размер кластера: %s (изменить)",  // ru
  "Clustergröße: %s (ändern)",  // de
  "Tamaño de clúster: %s (cambiar)",  // es
  "Dimensione cluster: %s (cambia)",  // it
  "Clustergrootte: %s (wijzigen)",  // nl
  "Tamanho do cluster: %s (alterar)",  // pt
  "クラスタサイズ：%s（変更）",  // ja
  "簇大小：%s（更改）",  // zh-Hans
  "叢集大小：%s（變更）",  // zh-Hant
  "클러스터 크기: %s (변경)")  // ko
X(MENU_LANGUAGE,
  "Language: %s (change)",  // en
  "Langue : %s (changer)",  // fr
  "Язык: %s (изменить)",  // ru
  "Sprache: %s (ändern)",  // de
  "Idioma: %s (cambiar)",  // es
  "Lingua: %s (cambia)",  // it
  "Taal: %s (wijzigen)",  // nl
  "Idioma: %s (alterar)",  // pt
  "言語：%s（変更）",  // ja
  "语言：%s（更改）",  // zh-Hans
  "語言：%s（變更）",  // zh-Hant
  "언어: %s (변경)")  // ko
X(LANG_AUTO,
  "Automatic (%s)",  // en
  "Automatique (%s)",  // fr
  "Автоматически (%s)",  // ru
  "Automatisch (%s)",  // de
  "Automático (%s)",  // es
  "Automatica (%s)",  // it
  "Automatisch (%s)",  // nl
  "Automático (%s)",  // pt
  "自動（%s）",  // ja
  "自动（%s）",  // zh-Hans
  "自動（%s）",  // zh-Hant
  "자동 (%s)")  // ko
X(MENU_CLOSE,
  "Close",  // en
  "Fermer",  // fr
  "Закрыть",  // ru
  "Schließen",  // de
  "Cerrar",  // es
  "Chiudi",  // it
  "Sluiten",  // nl
  "Fechar",  // pt
  "閉じる",  // ja
  "关闭",  // zh-Hans
  "關閉",  // zh-Hant
  "닫기")  // ko
X(MENU_OPTIONS,
  "Options",  // en
  "Options",  // fr
  "Параметры",  // ru
  "Optionen",  // de
  "Opciones",  // es
  "Opzioni",  // it
  "Opties",  // nl
  "Opções",  // pt
  "オプション",  // ja
  "选项",  // zh-Hans
  "選項",  // zh-Hant
  "옵션")  // ko
X(MENU_PROTECTED,
  "Protected: %s",  // en
  "Protégé : %s",  // fr
  "Защищено: %s",  // ru
  "Geschützt: %s",  // de
  "Protegido: %s",  // es
  "Protetto: %s",  // it
  "Beveiligd: %s",  // nl
  "Protegido: %s",  // pt
  "保護：%s",  // ja
  "受保护：%s",  // zh-Hans
  "受保護：%s",  // zh-Hant
  "보호됨: %s")  // ko
X(MENU_HINT,
  "A select   B close   Left / Right language",  // en
  "A choisir   B fermer   Gauche / Droite langue",  // fr
  "A выбрать   B закрыть   Влево / Вправо язык",  // ru
  "A auswählen   B schließen   Links / Rechts Sprache",  // de
  "A elegir   B cerrar   Izquierda / Derecha idioma",  // es
  "A scegli   B chiudi   Sinistra / Destra lingua",  // it
  "A kiezen   B sluiten   Links / Rechts taal",  // nl
  "A escolher   B fechar   Esquerda / Direita idioma",  // pt
  "A 決定   B 閉じる   左 / 右 言語",  // ja
  "A 选择   B 关闭   左 / 右 切换语言",  // zh-Hans
  "A 選擇   B 關閉   左 / 右 切換語言",  // zh-Hant
  "A 선택   B 닫기   왼쪽 / 오른쪽 언어")  // ko
// --- Confirmation ---
X(CONF_DEL_DIR,
  "Permanently delete this folder?",  // en
  "Supprimer définitivement ce dossier ?",  // fr
  "Удалить эту папку навсегда?",  // ru
  "Diesen Ordner endgültig löschen?",  // de
  "¿Eliminar esta carpeta definitivamente?",  // es
  "Eliminare definitivamente questa cartella?",  // it
  "Deze map definitief verwijderen?",  // nl
  "Excluir esta pasta permanentemente?",  // pt
  "このフォルダを完全に削除しますか？",  // ja
  "要永久删除此文件夹吗？",  // zh-Hans
  "要永久刪除此資料夾嗎？",  // zh-Hant
  "이 폴더를 영구적으로 삭제할까요?")  // ko
X(CONF_DEL_FILE,
  "Permanently delete this file?",  // en
  "Supprimer définitivement ce fichier ?",  // fr
  "Удалить этот файл навсегда?",  // ru
  "Diese Datei endgültig löschen?",  // de
  "¿Eliminar este archivo definitivamente?",  // es
  "Eliminare definitivamente questo file?",  // it
  "Dit bestand definitief verwijderen?",  // nl
  "Excluir este arquivo permanentemente?",  // pt
  "このファイルを完全に削除しますか？",  // ja
  "要永久删除此文件吗？",  // zh-Hans
  "要永久刪除此檔案嗎？",  // zh-Hant
  "이 파일을 영구적으로 삭제할까요?")  // ko
X(CONF_DIR_INFO,
  "%s  ·  %s files  ·  %s folders",  // en
  "%s  ·  %s fichiers  ·  %s dossiers",  // fr
  "%s  ·  файлов: %s  ·  папок: %s",  // ru
  "%s  ·  %s Dateien  ·  %s Ordner",  // de
  "%s  ·  %s archivos  ·  %s carpetas",  // es
  "%s  ·  %s file  ·  %s cartelle",  // it
  "%s  ·  %s bestanden  ·  %s mappen",  // nl
  "%s  ·  %s arquivos  ·  %s pastas",  // pt
  "%s  ·  ファイル %s  ·  フォルダ %s",  // ja
  "%s  ·  %s 个文件  ·  %s 个文件夹",  // zh-Hans
  "%s  ·  %s 個檔案  ·  %s 個資料夾",  // zh-Hant
  "%s  ·  파일 %s개  ·  폴더 %s개")  // ko
X(CONF_IRREVERSIBLE,
  "This cannot be undone: there is no recycle bin.",  // en
  "Cette action est irréversible : il n'y a pas de corbeille.",  // fr
  "Это действие необратимо: корзины нет.",  // ru
  "Dies kann nicht rückgängig gemacht werden: Es gibt keinen Papierkorb.",  // de
  "Esta acción no se puede deshacer: no hay papelera.",  // es
  "Questa azione è irreversibile: non c'è un cestino.",  // it
  "Dit kan niet ongedaan worden gemaakt: er is geen prullenbak.",  // nl
  "Esta ação não pode ser desfeita: não há lixeira.",  // pt
  "この操作は取り消せません（ごみ箱はありません）。",  // ja
  "此操作无法撤销：没有回收站。",  // zh-Hans
  "此操作無法復原：沒有資源回收筒。",  // zh-Hant
  "이 작업은 되돌릴 수 없습니다. 휴지통이 없습니다.")  // ko
X(CONF_DEL_GAME,
  "Delete this game?",  // en
  "Supprimer ce jeu ?",  // fr
  "Удалить эту игру?",  // ru
  "Dieses Spiel löschen?",  // de
  "¿Eliminar este juego?",  // es
  "Eliminare questo gioco?",  // it
  "Deze game verwijderen?",  // nl
  "Excluir este jogo?",  // pt
  "このゲームを削除しますか？",  // ja
  "要删除此游戏吗？",  // zh-Hans
  "要刪除此遊戲嗎？",  // zh-Hant
  "이 게임을 삭제할까요?")  // ko
X(CONF_ARCHIVE_GAME,
  "Archive this game?",  // en
  "Archiver ce jeu ?",  // fr
  "Архивировать эту игру?",  // ru
  "Dieses Spiel archivieren?",  // de
  "¿Archivar este juego?",  // es
  "Archiviare questo gioco?",  // it
  "Deze game archiveren?",  // nl
  "Arquivar este jogo?",  // pt
  "このソフトを整理しますか？",  // ja
  "要整理此软件吗？",  // zh-Hans
  "要整理此軟體嗎？",  // zh-Hant
  "이 소프트웨어를 정리할까요?")  // ko
X(CONF_GAME_INFO,
  "Base game, updates and DLC  —  NAND %s  ·  SD %s",  // en
  "Jeu de base, mises à jour et DLC  —  NAND %s  ·  SD %s",  // fr
  "Игра, обновления и DLC  —  NAND %s  ·  SD %s",  // ru
  "Hauptspiel, Updates und DLC  —  NAND %s  ·  SD %s",  // de
  "Juego base, actualizaciones y DLC  —  NAND %s  ·  SD %s",  // es
  "Gioco base, aggiornamenti e DLC  —  NAND %s  ·  SD %s",  // it
  "Basisgame, updates en DLC  —  NAND %s  ·  SD %s",  // nl
  "Jogo base, atualizações e DLC  —  NAND %s  ·  SD %s",  // pt
  "本編・更新データ・DLC  —  NAND %s  ·  SD %s",  // ja
  "游戏本体、更新和 DLC  —  NAND %s  ·  SD %s",  // zh-Hans
  "遊戲本體、更新和 DLC  —  NAND %s  ·  SD %s",  // zh-Hant
  "기본 게임, 업데이트, DLC  —  NAND %s  ·  SD %s")  // ko
X(CONF_ARCHIVE_NOTE,
  "The icon stays on the HOME Menu to redownload the game. Save data is kept.",  // en
  "L'icône reste sur l'écran d'accueil pour retélécharger le jeu. Sauvegardes conservées.",  // fr
  "Значок останется в меню HOME для повторной загрузки. Сохранения не удаляются.",  // ru
  "Das Symbol bleibt im HOME-Menü, um das Spiel erneut herunterzuladen. Spielstände bleiben erhalten.",  // de
  "El icono permanece en el menú HOME para volver a descargar el juego. Se conservan los datos de guardado.",  // es
  "L'icona resta nel menu HOME per riscaricare il gioco. I dati di salvataggio vengono mantenuti.",  // it
  "Het icoon blijft in het HOME-menu om de game opnieuw te downloaden. Opgeslagen gegevens blijven behouden.",  // nl
  "O ícone permanece no menu HOME para baixar o jogo novamente. Os dados salvos são mantidos.",  // pt
  "アイコンはHOMEメニューに残り、再ダウンロードできます。セーブデータは残ります。",  // ja
  "图标会保留在 HOME 菜单中，可重新下载游戏。存档会保留。",  // zh-Hans
  "圖示會保留在 HOME 選單中，可重新下載遊戲。存檔會保留。",  // zh-Hant
  "아이콘은 HOME 메뉴에 남아 게임을 다시 다운로드할 수 있습니다. 세이브 데이터는 유지됩니다.")  // ko
X(CONF_DELETE_NOTE,
  "The game is removed from the HOME Menu. Save data is kept.",  // en
  "Le jeu disparaît de l'écran d'accueil. Les sauvegardes sont conservées.",  // fr
  "Игра исчезнет из меню HOME. Сохранения не удаляются.",  // ru
  "Das Spiel wird aus dem HOME-Menü entfernt. Spielstände bleiben erhalten.",  // de
  "El juego desaparece del menú HOME. Se conservan los datos de guardado.",  // es
  "Il gioco viene rimosso dal menu HOME. I dati di salvataggio vengono mantenuti.",  // it
  "De game verdwijnt uit het HOME-menu. Opgeslagen gegevens blijven behouden.",  // nl
  "O jogo some do menu HOME. Os dados salvos são mantidos.",  // pt
  "ゲームはHOMEメニューから消えます。セーブデータは残ります。",  // ja
  "游戏将从 HOME 菜单中移除。存档会保留。",  // zh-Hans
  "遊戲將從 HOME 選單中移除。存檔會保留。",  // zh-Hant
  "게임이 HOME 메뉴에서 사라집니다. 세이브 데이터는 유지됩니다.")  // ko
X(BTN_CANCEL,
  "Cancel",  // en
  "Annuler",  // fr
  "Отмена",  // ru
  "Abbrechen",  // de
  "Cancelar",  // es
  "Annulla",  // it
  "Annuleren",  // nl
  "Cancelar",  // pt
  "キャンセル",  // ja
  "取消",  // zh-Hans
  "取消",  // zh-Hant
  "취소")  // ko
X(BTN_DELETE,
  "Delete",  // en
  "Supprimer",  // fr
  "Удалить",  // ru
  "Löschen",  // de
  "Eliminar",  // es
  "Elimina",  // it
  "Verwijderen",  // nl
  "Excluir",  // pt
  "削除",  // ja
  "删除",  // zh-Hans
  "刪除",  // zh-Hant
  "삭제")  // ko
X(CONF_HINT,
  "Left / Right choose   A confirm   B back",  // en
  "Gauche / Droite choisir   A valider   B retour",  // fr
  "Влево / Вправо выбор   A подтвердить   B назад",  // ru
  "Links / Rechts wählen   A bestätigen   B zurück",  // de
  "Izquierda / Derecha elegir   A confirmar   B volver",  // es
  "Sinistra / Destra scegli   A conferma   B indietro",  // it
  "Links / Rechts kiezen   A bevestigen   B terug",  // nl
  "Esquerda / Direita escolher   A confirmar   B voltar",  // pt
  "左 / 右 選択   A 決定   B 戻る",  // ja
  "左 / 右 选择   A 确认   B 返回",  // zh-Hans
  "左 / 右 選擇   A 確認   B 返回",  // zh-Hant
  "왼쪽 / 오른쪽 선택   A 확인   B 뒤로")  // ko
// --- Deletion: progress and report ---
X(PROG_DELETING,
  "Deleting…",  // en
  "Suppression en cours…",  // fr
  "Удаление…",  // ru
  "Wird gelöscht…",  // de
  "Eliminando…",  // es
  "Eliminazione in corso…",  // it
  "Verwijderen…",  // nl
  "Excluindo…",  // pt
  "削除中…",  // ja
  "正在删除…",  // zh-Hans
  "正在刪除…",  // zh-Hant
  "삭제 중…")  // ko
X(PROG_ARCHIVING,
  "Archiving…",  // en
  "Archivage en cours…",  // fr
  "Архивирование…",  // ru
  "Wird archiviert…",  // de
  "Archivando…",  // es
  "Archiviazione in corso…",  // it
  "Archiveren…",  // nl
  "Arquivando…",  // pt
  "整理中…",  // ja
  "正在整理…",  // zh-Hans
  "正在整理…",  // zh-Hant
  "정리 중…")  // ko
X(DEL_FAIL,
  "Deletion failed",  // en
  "Échec de la suppression",  // fr
  "Не удалось удалить",  // ru
  "Löschen fehlgeschlagen",  // de
  "Error al eliminar",  // es
  "Eliminazione non riuscita",  // it
  "Verwijderen mislukt",  // nl
  "Falha ao excluir",  // pt
  "削除できませんでした",  // ja
  "删除失败",  // zh-Hans
  "刪除失敗",  // zh-Hant
  "삭제 실패")  // ko
X(DEL_FAIL_PARTIAL,
  "Some content may have been deleted: rescan (X).",  // en
  "Une partie du contenu a pu être supprimée : relancez le scan (X).",  // fr
  "Часть содержимого могла быть удалена: повторите сканирование (X).",  // ru
  "Ein Teil des Inhalts wurde eventuell gelöscht: neu scannen (X).",  // de
  "Puede que se haya eliminado parte del contenido: reescanea (X).",  // es
  "Parte del contenuto potrebbe essere stata eliminata: riscansiona (X).",  // it
  "Een deel van de inhoud is mogelijk verwijderd: scan opnieuw (X).",  // nl
  "Parte do conteúdo pode ter sido excluída: verifique de novo (X).",  // pt
  "一部が削除された可能性があります。再スキャンしてください（X）。",  // ja
  "部分内容可能已被删除：请重新扫描（X）。",  // zh-Hans
  "部分內容可能已被刪除：請重新掃描（X）。",  // zh-Hant
  "일부 콘텐츠가 삭제되었을 수 있습니다. 다시 스캔하세요 (X).")  // ko
X(DEL_DONE,
  "Deletion complete",  // en
  "Suppression terminée",  // fr
  "Удаление завершено",  // ru
  "Löschen abgeschlossen",  // de
  "Eliminación completada",  // es
  "Eliminazione completata",  // it
  "Verwijderen voltooid",  // nl
  "Exclusão concluída",  // pt
  "削除しました",  // ja
  "删除完成",  // zh-Hans
  "刪除完成",  // zh-Hant
  "삭제 완료")  // ko
X(DEL_DONE_DETAIL,
  "\"%s\" deleted  —  %s freed in %.1f s",  // en
  "« %s » supprimé  —  %s libérés en %.1f s",  // fr
  "«%s» удалено  —  освобождено %s за %.1f с",  // ru
  "„%s“ gelöscht  —  %s freigegeben in %.1f s",  // de
  "«%s» eliminado  —  %s liberados en %.1f s",  // es
  "«%s» eliminato  —  %s liberati in %.1f s",  // it
  "‘%s’ verwijderd  —  %s vrijgemaakt in %.1f s",  // nl
  "“%s” excluído  —  %s liberados em %.1f s",  // pt
  "「%s」を削除  —  %s を解放（%.1f 秒）",  // ja
  "已删除“%s”  —  释放 %s，用时 %.1f 秒",  // zh-Hans
  "已刪除「%s」  —  釋放 %s，用時 %.1f 秒",  // zh-Hant
  "'%s' 삭제됨  —  %s 확보 (%.1f초)")  // ko
X(GAME_DEL_FAIL,
  "Game deletion failed",  // en
  "Échec de la suppression du jeu",  // fr
  "Не удалось удалить игру",  // ru
  "Löschen des Spiels fehlgeschlagen",  // de
  "Error al eliminar el juego",  // es
  "Eliminazione del gioco non riuscita",  // it
  "Verwijderen van de game mislukt",  // nl
  "Falha ao excluir o jogo",  // pt
  "ゲームを削除できませんでした",  // ja
  "游戏删除失败",  // zh-Hans
  "遊戲刪除失敗",  // zh-Hant
  "게임 삭제 실패")  // ko
X(GAME_ARCH_FAIL,
  "Archiving failed",  // en
  "Échec de l'archivage",  // fr
  "Не удалось архивировать",  // ru
  "Archivieren fehlgeschlagen",  // de
  "Error al archivar",  // es
  "Archiviazione non riuscita",  // it
  "Archiveren mislukt",  // nl
  "Falha ao arquivar",  // pt
  "整理できませんでした",  // ja
  "整理失败",  // zh-Hans
  "整理失敗",  // zh-Hant
  "정리 실패")  // ko
X(GAME_DELETED,
  "Game deleted",  // en
  "Jeu supprimé",  // fr
  "Игра удалена",  // ru
  "Spiel gelöscht",  // de
  "Juego eliminado",  // es
  "Gioco eliminato",  // it
  "Game verwijderd",  // nl
  "Jogo excluído",  // pt
  "ゲームを削除しました",  // ja
  "游戏已删除",  // zh-Hans
  "遊戲已刪除",  // zh-Hant
  "게임 삭제됨")  // ko
X(GAME_ARCHIVED,
  "Game archived",  // en
  "Jeu archivé",  // fr
  "Игра архивирована",  // ru
  "Spiel archiviert",  // de
  "Juego archivado",  // es
  "Gioco archiviato",  // it
  "Game gearchiveerd",  // nl
  "Jogo arquivado",  // pt
  "ソフトを整理しました",  // ja
  "软件已整理",  // zh-Hans
  "軟體已整理",  // zh-Hant
  "소프트웨어 정리됨")  // ko
X(GAME_DONE_DETAIL,
  "\"%s\"  —  %s freed (NAND + SD) in %.1f s  ·  save data kept",  // en
  "« %s »  —  %s libérés (NAND + SD) en %.1f s  ·  sauvegardes conservées",  // fr
  "«%s»  —  освобождено %s (NAND + SD) за %.1f с  ·  сохранения не удалены",  // ru
  "„%s“  —  %s freigegeben (NAND + SD) in %.1f s  ·  Spielstände erhalten",  // de
  "«%s»  —  %s liberados (NAND + SD) en %.1f s  ·  datos de guardado conservados",  // es
  "«%s»  —  %s liberati (NAND + SD) in %.1f s  ·  salvataggi mantenuti",  // it
  "‘%s’  —  %s vrijgemaakt (NAND + SD) in %.1f s  ·  opgeslagen gegevens behouden",  // nl
  "“%s”  —  %s liberados (NAND + SD) em %.1f s  ·  dados salvos mantidos",  // pt
  "「%s」  —  %s を解放（NAND + SD、%.1f 秒）  ·  セーブデータは残ります",  // ja
  "“%s”  —  释放 %s（NAND + SD），用时 %.1f 秒  ·  存档已保留",  // zh-Hans
  "「%s」  —  釋放 %s（NAND + SD），用時 %.1f 秒  ·  存檔已保留",  // zh-Hant
  "'%s'  —  %s 확보 (NAND + SD, %.1f초)  ·  세이브 데이터 유지")  // ko
X(A_CLOSE,
  "A: close",  // en
  "A : fermer",  // fr
  "A: закрыть",  // ru
  "A: schließen",  // de
  "A: cerrar",  // es
  "A: chiudi",  // it
  "A: sluiten",  // nl
  "A: fechar",  // pt
  "A：閉じる",  // ja
  "A：关闭",  // zh-Hans
  "A：關閉",  // zh-Hant
  "A: 닫기")  // ko
// --- Protections ---
X(PROT_SYSDIR,
  "System folder: only its contents can be deleted.",  // en
  "Dossier système : seul son contenu peut être supprimé.",  // fr
  "Системная папка: удалить можно только её содержимое.",  // ru
  "Systemordner: Nur sein Inhalt kann gelöscht werden.",  // de
  "Carpeta del sistema: solo se puede eliminar su contenido.",  // es
  "Cartella di sistema: si può eliminare solo il suo contenuto.",  // it
  "Systeemmap: alleen de inhoud kan worden verwijderd.",  // nl
  "Pasta do sistema: só o conteúdo dela pode ser excluído.",  // pt
  "システムフォルダ：中身のみ削除できます。",  // ja
  "系统文件夹：只能删除其中的内容。",  // zh-Hans
  "系統資料夾：只能刪除其中的內容。",  // zh-Hant
  "시스템 폴더: 내용만 삭제할 수 있습니다.")  // ko
X(PROT_NINTENDO,
  "Console data: to remove a game, use \"Delete game\" (menu or Games tab).",  // en
  "Données de la console : pour un jeu, utilisez « Supprimer le jeu » (menu ou onglet Jeux).",  // fr
  "Данные консоли: для игры используйте «Удалить игру» (меню или вкладка игр).",  // ru
  "Konsolendaten: Für ein Spiel „Spiel löschen“ verwenden (Menü oder Spiele-Tab).",  // de
  "Datos de la consola: para un juego, usa «Eliminar el juego» (menú o pestaña Juegos).",  // es
  "Dati della console: per un gioco usa «Elimina il gioco» (menu o scheda Giochi).",  // it
  "Consolegegevens: gebruik voor een game ‘Game verwijderen’ (menu of tab Games).",  // nl
  "Dados do console: para um jogo, use “Excluir o jogo” (menu ou aba Jogos).",  // pt
  "本体のデータ：ゲームは「ゲームを削除」で削除してください（メニューまたはゲームタブ）。",  // ja
  "主机数据：要删除游戏，请使用“删除游戏”（菜单或游戏标签）。",  // zh-Hans
  "主機資料：要刪除遊戲，請使用「刪除遊戲」（選單或遊戲分頁）。",  // zh-Hant
  "본체 데이터: 게임은 '게임 삭제'를 사용하세요 (메뉴 또는 게임 탭).")  // ko
X(PROT_EMUMMC,
  "emuMMC: deleting it would erase your emuNAND.",  // en
  "emuMMC : sa suppression effacerait votre emuNAND.",  // fr
  "emuMMC: удаление сотрёт вашу emuNAND.",  // ru
  "emuMMC: Das Löschen würde deine emuNAND entfernen.",  // de
  "emuMMC: eliminarlo borraría tu emuNAND.",  // es
  "emuMMC: eliminarlo cancellerebbe la tua emuNAND.",  // it
  "emuMMC: verwijderen wist je emuNAND.",  // nl
  "emuMMC: excluí-lo apagaria sua emuNAND.",  // pt
  "emuMMC：削除するとemuNANDが消えます。",  // ja
  "emuMMC：删除会清除你的 emuNAND。",  // zh-Hans
  "emuMMC：刪除會清除你的 emuNAND。",  // zh-Hant
  "emuMMC: 삭제하면 emuNAND가 지워집니다.")  // ko
X(PROT_BOOTLOADER,
  "Bootloader (hekate): required to boot.",  // en
  "Bootloader (hekate) : nécessaire au démarrage.",  // fr
  "Загрузчик (hekate): нужен для запуска.",  // ru
  "Bootloader (hekate): zum Starten erforderlich.",  // de
  "Bootloader (hekate): necesario para arrancar.",  // es
  "Bootloader (hekate): necessario per l'avvio.",  // it
  "Bootloader (hekate): nodig om op te starten.",  // nl
  "Bootloader (hekate): necessário para inicializar.",  // pt
  "ブートローダー（hekate）：起動に必要です。",  // ja
  "引导程序（hekate）：启动所必需。",  // zh-Hans
  "開機程式（hekate）：啟動所必需。",  // zh-Hant
  "부트로더 (hekate): 부팅에 필요합니다.")  // ko
X(PROT_SELF,
  "NXTree cannot delete itself.",  // en
  "NXTree ne peut pas se supprimer lui-même.",  // fr
  "NXTree не может удалить сам себя.",  // ru
  "NXTree kann sich nicht selbst löschen.",  // de
  "NXTree no puede eliminarse a sí mismo.",  // es
  "NXTree non può eliminare sé stesso.",  // it
  "NXTree kan zichzelf niet verwijderen.",  // nl
  "O NXTree não pode excluir a si mesmo.",  // pt
  "NXTreeは自分自身を削除できません。",  // ja
  "NXTree 无法删除自身。",  // zh-Hans
  "NXTree 無法刪除自身。",  // zh-Hant
  "NXTree는 자기 자신을 삭제할 수 없습니다.")  // ko
X(PROT_BOOTFILE,
  "File required to boot the CFW.",  // en
  "Fichier indispensable au démarrage du CFW.",  // fr
  "Файл, необходимый для запуска CFW.",  // ru
  "Zum Starten der CFW erforderliche Datei.",  // de
  "Archivo necesario para arrancar el CFW.",  // es
  "File necessario per avviare il CFW.",  // it
  "Bestand nodig om de CFW te starten.",  // nl
  "Arquivo necessário para iniciar o CFW.",  // pt
  "CFWの起動に必要なファイルです。",  // ja
  "启动 CFW 所必需的文件。",  // zh-Hans
  "啟動 CFW 所必需的檔案。",  // zh-Hant
  "CFW 부팅에 필요한 파일입니다.")  // ko
// --- Fatal errors (libnx text console: ASCII only, Russian and CJK languages use English) ---
X(FATAL_TITLE,
  "NXTree - fatal error",  // en
  "NXTree - erreur fatale",  // fr
  "NXTree - fatal error",  // ru
  "NXTree - schwerer Fehler",  // de
  "NXTree - error grave",  // es
  "NXTree - errore irreversibile",  // it
  "NXTree - fatale fout",  // nl
  "NXTree - erro fatal",  // pt
  "NXTree - fatal error",  // ja
  "NXTree - fatal error",  // zh-Hans
  "NXTree - fatal error",  // zh-Hant
  "NXTree - fatal error")  // ko
X(FATAL_PRESS,
  "Press + to exit.",  // en
  "Appuyez sur + pour quitter.",  // fr
  "Press + to exit.",  // ru
  "Druecke + zum Beenden.",  // de
  "Pulsa + para salir.",  // es
  "Premi + per uscire.",  // it
  "Druk op + om af te sluiten.",  // nl
  "Pressione + para sair.",  // pt
  "Press + to exit.",  // ja
  "Press + to exit.",  // zh-Hans
  "Press + to exit.",  // zh-Hant
  "Press + to exit.")  // ko
X(FATAL_SDL_INIT,
  "SDL_Init failed.",  // en
  "Echec de SDL_Init.",  // fr
  "SDL_Init failed.",  // ru
  "SDL_Init fehlgeschlagen.",  // de
  "Error en SDL_Init.",  // es
  "SDL_Init non riuscito.",  // it
  "SDL_Init mislukt.",  // nl
  "Falha no SDL_Init.",  // pt
  "SDL_Init failed.",  // ja
  "SDL_Init failed.",  // zh-Hans
  "SDL_Init failed.",  // zh-Hant
  "SDL_Init failed.")  // ko
X(FATAL_WINDOW,
  "Unable to create the SDL window or renderer.",  // en
  "Impossible de creer la fenetre ou le rendu SDL.",  // fr
  "Unable to create the SDL window or renderer.",  // ru
  "SDL-Fenster oder -Renderer kann nicht erstellt werden.",  // de
  "No se puede crear la ventana o el renderizador SDL.",  // es
  "Impossibile creare la finestra o il renderer SDL.",  // it
  "Kan het SDL-venster of de renderer niet maken.",  // nl
  "Nao foi possivel criar a janela ou o renderizador SDL.",  // pt
  "Unable to create the SDL window or renderer.",  // ja
  "Unable to create the SDL window or renderer.",  // zh-Hans
  "Unable to create the SDL window or renderer.",  // zh-Hant
  "Unable to create the SDL window or renderer.")  // ko
X(FATAL_FONT,
  "Unable to load the system font (pl service).",  // en
  "Impossible de charger la police systeme (service pl).",  // fr
  "Unable to load the system font (pl service).",  // ru
  "Systemschrift kann nicht geladen werden (Dienst pl).",  // de
  "No se puede cargar la fuente del sistema (servicio pl).",  // es
  "Impossibile caricare il font di sistema (servizio pl).",  // it
  "Kan het systeemlettertype niet laden (pl-service).",  // nl
  "Nao foi possivel carregar a fonte do sistema (servico pl).",  // pt
  "Unable to load the system font (pl service).",  // ja
  "Unable to load the system font (pl service).",  // zh-Hans
  "Unable to load the system font (pl service).",  // zh-Hant
  "Unable to load the system font (pl service).")  // ko
