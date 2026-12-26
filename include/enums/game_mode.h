#ifndef ENUMS_GAME_MODE_H
#define ENUMS_GAME_MODE_H

/*
 * What the game does now: g_current_game_mode, which RunLevelLoop looks at once a frame. The numbers up to
 * GAME_MODE_SPACE are rac1-decomp's; the names after it come from the prototype's strings
 * (docs/research/prototype-engine-symbols.md), where every mode is two
 * higher and one for the menu on the hoverbike stood before the last two.
 */
enum GameMode {
    GAME_MODE_NONE = -2, /* g_requested_game_mode: no change is waiting */
    GAME_MODE_DEBUG_MENU = -1,
    GAME_MODE_PLAY = 0,
    GAME_MODE_MOVIE = 1,
    GAME_MODE_CUTSCENE = 2,
    GAME_MODE_MENU = 3,
    GAME_MODE_MESSAGE = 4, /* stopped, with a message or a question on the screen */
    GAME_MODE_VENDOR = 5,
    GAME_MODE_SPACE = 6, /* the flight between two planets */
    GAME_MODE_PUZZLE = 7, /* only the moby of the puzzle is updated */
    GAME_MODE_WEAPON_UPGRADE = 8, /* shows the new form of the weapon */
    GAME_MODE_CREDITS = 9
};

/* game_mode_begin: whether game_mode_end comes back to the mode before */
enum GameModeReturn {
    GAME_MODE_COMES_BACK = 1,
    GAME_MODE_STAYS = 2
};

#endif /* ENUMS_GAME_MODE_H */
