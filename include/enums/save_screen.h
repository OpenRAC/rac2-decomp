#ifndef ENUMS_SAVE_SCREEN_H
#define ENUMS_SAVE_SCREEN_H

/* g_save_menu_screen: what the game does with the memory card. Most steps have a message, and the names
 * follow its text (menu_draw_message_panel). g_map_state_handlers has a function for each. */
enum SaveScreen {
    SAVE_SCREEN_AUTO_SAVES = 1, /* all is well: the game may save */
    SAVE_SCREEN_CARD_REMOVED = 2,
    SAVE_SCREEN_NO_CARD = 3, /* where it starts again */
    SAVE_SCREEN_LOOKS_FOR_CARD = 4,
    SAVE_SCREEN_INSERT_GAME_CARD = 5,
    SAVE_SCREEN_ASK_FORMAT = 6,
    SAVE_SCREEN_START_FORMAT = 7,
    SAVE_SCREEN_FORMATS = 8,
    SAVE_SCREEN_CARD_FOUND = 9,
    SAVE_SCREEN_START_CHECK = 10,
    SAVE_SCREEN_CHECKS = 11,
    SAVE_SCREEN_NO_SAVE_FILE = 12,
    SAVE_SCREEN_ASK_CREATE = 13,
    SAVE_SCREEN_START_CREATE = 14,
    SAVE_SCREEN_CREATES = 15,
    SAVE_SCREEN_READY = 16,
    SAVE_SCREEN_FORMAT_FAILED = 17,
    SAVE_SCREEN_CREATE_FAILED = 18,
    SAVE_SCREEN_NO_SPACE = 19,
    SAVE_SCREEN_LOAD_FAILED = 20,
    SAVE_SCREEN_SAVE_FAILED = 21,
    SAVE_SCREEN_CREATED = 22, /* reads the saves again */
    SAVE_SCREEN_ASK_NO_FORMAT = 23, /* go on without a save? */
    SAVE_SCREEN_ASK_NO_CREATE = 24,
    SAVE_SCREEN_SAVES = 25 /* the game was saved (memcard_save); then AUTO_SAVES or SAVE_FAILED */
};

/* g_save_menu_flags */
#define SAVE_FLAG_CARD_REMOVED 0x1 /* shows SAVE_SCREEN_CARD_REMOVED as soon as the game can stop */
#define SAVE_FLAG_SAVE_PAGE 0x2 /* a page that makes a save file if there is none */
#define SAVE_FLAG_LOAD_PAGE 0x4 /* a page that loads */
#define SAVE_FLAG_SAID_FORMAT 0x8 /* the answers of the player */
#define SAVE_FLAG_SAID_CREATE 0x10
#define SAVE_FLAG_SAID_NO 0x20
#define SAVE_FLAG_ERROR_SHOWN 0x40 /* a text about a failed save or load is up */
#define SAVE_FLAG_SAVE_FAILED 0x80
#define SAVE_FLAG_LOAD_FAILED 0x100
#define SAVE_FLAG_SAVED 0x200 /* memcard_save was called */
#define SAVE_FLAG_AUTO_SAVE_OFF 0x400

#endif /* ENUMS_SAVE_SCREEN_H */
