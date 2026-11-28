/* minios: every layout, timing and device number lives here.
 * Values marked VERIFY come from community docs, not this unit; confirm
 * them with `minios keys` / scripts/discover.sh and record in NOTES.md. */
#ifndef CONFIG_H
#define CONFIG_H

/* screen */
#define SCREEN_W            600
#define SCREEN_H            800
#define FB_INVERT           1      /* eink_fb: 0x00 = white (verified on device) */

/* home screen */
#define HEADER_TEXT         "All books"
#define HEADER_H            72
#define HEADER_PX           36
#define GRID_COLS           3
#define GRID_ROWS           3
#define GRID_MARGIN         18     /* left/right/bottom page margin */
#define GRID_GAP            14     /* space between cells */
#define BAND_H              46     /* black title band at bottom of cover */
#define BAND_PX             16     /* title font size */
#define BAND_PAD            6
#define SEL_BORDER          5      /* selection frame thickness */
#define FOOTER_H            28     /* "1 / 3" under the grid */
#define FOOTER_PX           16
#define FONT_NAME           "Helvetica"

/* reader */
#define READER_EM           22     /* EPUB body font size, px */
#define READER_MARGIN       24     /* px around reflowed EPUB text */
#define PDF_MARGIN          6      /* px around a PDF page cropped to its content */
#define PDF_OVERLAP         40     /* px repeated between pieces of a tall PDF page */
#define PDF_SQUEEZE         10     /* % too tall that is shrunk to fit instead of split */
#define FULL_REFRESH_EVERY  6      /* page changes between flashing refreshes (PDF halves do not count) */

/* overlay menus (Menu key) */
#define MENU_W              360
#define MENU_ROW            56     /* height of the title and of each entry */
#define MENU_PX             24
#define MENU_BORDER         3

/* games: everything is pure black/white so fast refreshes show it exactly */
#define GAME_TITLE_PX       22     /* "Sudoku - Medium" above the board */
#define GAME_STATUS_PX      22     /* message line under the board */
#define END_PX              44     /* "Solved", "You win" */
#define CURSOR_W            3      /* cursor frame thickness */
#define SDK_CELL            60
#define SDK_THIN            1
#define SDK_THICK           3
#define SDK_PX              36     /* digit size */
#define SDK_CLUES           { 40, 32, 26 }   /* Easy, Medium, Hard */
#define SDK_CLUE_SLACK      2      /* accept this many clues over the target */
#define SDK_GEN_MS          1500   /* give up improving a puzzle after this */
#define CK_SQ               68
#define CK_PIECE_R          26
#define CK_OUTLINE          3      /* white piece outline */
#define CK_KING_R           14     /* king ring: outer radius, CK_OUTLINE thick */
#define CK_DOT_R            7      /* legal destination */
#define CK_SEL_W            7      /* selected piece frame */
#define CK_DEPTH            { 2, 4, 6 }      /* Easy, Normal, Hard */
#define CK_AI_MS            1500   /* iterative deepening stops here */
#define CK_EASY_RANDOM      20     /* % of Easy moves picked at random */
#define CK_UNDO             128    /* positions kept for Undo */
/* chess strength per Elo entry. The Elo numbers are rough guesses: tune
 * depth/random/noise after playing on the device. */
#define CHESS_ELO           { 400, 600, 800, 1000, 1200, 1400, 1600, 1800, 2000 }
#define CHESS_DEPTH         {   1,   1,   2,    2,    3,    3,    4,    5,   64 }
#define CHESS_RANDOM        {  40,  20,  10,    5,    0,    0,    0,    0,    0 }  /* % random moves */
#define CHESS_NOISE         { 300, 200, 150,  100,   60,   30,   10,    0,    0 }  /* root score noise, cp */
#define CHESS_LEVEL         4      /* default: 1200 */
#define CHESS_AI_MS         3000   /* iterative deepening stops here */
#define CHESS_UNDO          128
#define CH_PX               60     /* piece glyph size (board squares are CK_SQ) */

/* battery (built-in yoshi_battery gas gauge driver) and screensaver */
#ifdef HOST
#define BATTERY_DIR         "us/.battery"
#else
#define BATTERY_DIR         "/sys/devices/system/*/*"   /* glob; yoshi_battery/yoshi_battery0 */
#endif
#define BATT_W              36     /* battery icon body */
#define BATT_H              20
#define BATT_PX             20     /* "78%" next to it */
#define SAVER_IDLE_MS       60000  /* no key for this long: screensaver (and suspend) */
#ifdef HOST
#define SUSPEND_PATH        "us/.suspend"      /* absent: the PC never suspends */
#else
#define SUSPEND_PATH        "/sys/power/state" /* VERIFY: "mem" sleeps until the power key */
#endif
#define SAVER_FILES         { "screensaver.png", "screensaver.jpg", "screensaver.jpeg" }   /* drive root */

/* timing */
#define POLL_MS             1000   /* how often to check the USB cable */
#define KEY_REPEAT_MS       180    /* ignore repeats faster than this */

/* e-ink: Lab126 eink_fb shim owns /dev/fb0 (linux/einkfb.h) */
#define FBIO_EINK_UPDATE_DISPLAY 0x46db
#define FX_UPDATE_PARTIAL   0
#define FX_UPDATE_FULL      1
#define FX_UPDATE_FAST      2      /* 1-bit: the driver posterizes the area first */
#define FBIO_EINK_UPDATE_DISPLAY_AREA 0x46dd

/* raw evdev key codes, verified on device with `minios keys` */
#define K_UP                103
#define K_DOWN              108
#define K_LEFT              105
#define K_RIGHT             106
#define K_SELECT            194    /* 5-way centre */
#define K_NEXT              191    /* page forward (both sides) */
#define K_PREV              193    /* page back */
#define K_NEXT2             104    /* left-side next page (verified on device) */
#define K_PREV2             109    /* right-side previous page (verified on device) */
#define K_HOME              102
#define K_BACK              158
#define K_MENU              139
#define K_POWER             116
/* The power button is not an evdev key on these Kindles: the kernel sends a
 * uevent "online@/devices/virtual/misc/yoshibutton" for each press (verified on
 * a Kindle 4 NT, fw 4.1.3; stock powerd reads it the same way). input.c turns
 * it into K_POWER. */
#define POWER_UEVENT        "online@/devices/virtual/misc/yoshibutton"

/* paths */
#ifdef HOST
#define USERSTORE_MNT       "us"
#else
#define USERSTORE_MNT       "/mnt/us"
#endif
#define INPUT_DIR           "/dev/input"
#define USERSTORE_DEV       "/dev/mmcblk0p4"   /* exported whole to the PC (verified) */
#define USERSTORE_LOOP      "/dev/loop0"       /* the FAT starts 8 KiB into p4 (verified) */
#define USERSTORE_ATTACH    "losetup -o 8192 " USERSTORE_LOOP " " USERSTORE_DEV
#define USERSTORE_DETACH    "losetup -d " USERSTORE_LOOP
#define BOOKS_DIR           USERSTORE_MNT "/books"
#define STATE_DIR           USERSTORE_MNT "/.minios"
#define POS_FILE            STATE_DIR "/pos"
#define COVER_DIR           STATE_DIR "/covers"
#define SUDOKU_SAVE         STATE_DIR "/sudoku"
#define CHECKERS_SAVE       { STATE_DIR "/checkers-vs", STATE_DIR "/checkers-2p" }
#define CHECKERS_MODE       STATE_DIR "/checkers-mode"
#define CHESS_SAVE          STATE_DIR "/chess"
#define MAX_BOOKS           512
#define SCAN_DEPTH          4      /* folder levels searched for books */

/* USB cable: first readable file starting with '1' means connected (verified) */
#define USB_ONLINE_PATHS    { "/sys/devices/platform/fsl-usb2-udc/connected", 0 }
#define USB_EXPORT_CMD      "insmod /lib/modules/g_file_storage.ko file=" USERSTORE_DEV " removable=1 stall=0"
#define USB_UNEXPORT_CMD    "rmmod g_file_storage"

#endif
