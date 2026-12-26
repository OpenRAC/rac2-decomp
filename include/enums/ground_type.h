#ifndef ENUMS_GROUND_TYPE_H
#define ENUMS_GROUND_TYPE_H

/*
 * The kind of surface a collision hit, which is also what g_hero.ground_type holds. The names are rac1-decomp's
 * (include/enums/ground_type.h, GPL-3.0) and say what the surface does to the hero: hero_process_action_command turns
 * each of them into the same on_... flag as in RAC1.
 */
enum GroundType {
    GROUND_NONE = -1,
    GROUND_WATER = 0,
    GROUND_BURNING = 1, /* the hero jumps off it, hurt */
    GROUND_MAGNET = 2, /* the hero can walk on it, walls included */
    GROUND_QUICKSAND = 3, /* sinks slowly, and can jump out a few times */
    GROUND_SLIDE = 4, /* carries the hero along */
    GROUND_ICE = 7,
    GROUND_SLIPPERY = 8,
    GROUND_DEADLY = 11, /* the hero goes under in it */
    GROUND_SLIPPERY_NO_LEDGE = 12,
    GROUND_ICE_WATER = 13, /* starts HERO_STATE_FREEZE_IN_WATER */
    GROUND_SHALLOW_WATER = 14 /* always 0.2 deep */
};

#endif /* ENUMS_GROUND_TYPE_H */
