#ifndef ENUMS_MESSAGE_MODE_H
#define ENUMS_MESSAGE_MODE_H

/* g_modal_state.mode: what GAME_MODE_MESSAGE shows. It is the third argument of game_mode_begin (UpdateModalState). */
enum MessageMode {
    MESSAGE_MEMORY_CARD = 1, /* the text depends on g_save_menu_screen */
    MESSAGE_SAVING = 2, /* what the save icon means */
    MESSAGE_60HZ = 3, /* the test of the 60 Hz picture (PAL) */
    MESSAGE_CARD_REMOVED = 4,
    MESSAGE_SAVE_FAILED = 5,
    MESSAGE_LOOK_AROUND = 6, /* no text: the player turns the camera around the small planet */
    MESSAGE_WEAPON_SELECT = 7, /* no text: the quick select is open */
    MESSAGE_OPENS_MENU = 8, /* no text: a menu opens two frames later */
    MESSAGE_QUESTION = 9, /* yes or no; without a text of its own it asks if the player wants to quit */
    MESSAGE_NOTICE = 10,
    MESSAGE_PROGRESSIVE = 11 /* the test of progressive scan */
};

#endif /* ENUMS_MESSAGE_MODE_H */
