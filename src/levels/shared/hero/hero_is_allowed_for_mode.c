#include "common.h"
#include "enums/hero_state.h"
#include "structs/hero.h"

extern unsigned char g_hero_l03[];
extern int g_hero_allowed_mode MACRO_ADDR;

/* Returns 1 when the level mode matches the given one and the hero is in a state that allows it, otherwise 0. */
int hero_is_allowed_for_mode(int mode)
{
    Hero *hero;

    if (g_hero_allowed_mode != mode)
        return 0;
    hero = g_hero_l03;
    if (hero->items[0].thrown != 0)
        return 0;
    if (hero->health.hp == 0 || hero->state.control_mode == HERO_MODE_DYING)
        return 0;
    return 1;
}
