#ifndef ENUMS_CHEAT_H
#define ENUMS_CHEAT_H

/* Index of g_cheats, one byte each: 1 while the cheat is on. The same numbers as in rac1-decomp. */
enum Cheat {
    CHEAT_BIG_HEAD_NPCS = 0,
    CHEAT_BIG_HEAD_RATCHET = 1, /* g_cheat_big_head_ratchet */
    CHEAT_2 = 2, /* rac1-decomp: long trails of ships */
    CHEAT_BIG_HEAD_CLANK = 3, /* g_cheat_big_head_clank */
    CHEAT_MIRRORED_LEVELS = 4, /* g_cheat_mirrored_levels */
    CHEAT_MIRRORED_HERO = 5, /* g_cheat_mirrored_hero; swaps left and right in the animations */
    CHEAT_HEALTH_INVINCIBLE = 6, /* Nanotech makes the hero invincible for a while */
    CHEAT_BIG_HEAD_ENEMIES = 7 /* g_cheat_big_head_enemies */
};

#endif /* ENUMS_CHEAT_H */
