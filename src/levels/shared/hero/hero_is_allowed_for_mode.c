#include "common.h"
#include "enums/hero_state.h"
#include "structs/hero.h"

extern int g_notice_owner_l03 MACRO_ADDR;

/* Returns 1 when the level mode matches the given one and the hero is in a state that allows it, otherwise 0. */
int hero_is_allowed_for_mode(int mode)
{
    Hero *hero;

    if (g_notice_owner_l03 != mode)
        return 0;
    hero = (unsigned char *)&g_hero;
    if (hero->items[0].thrown != 0)
        return 0;
    if (hero->health.hp == 0 || hero->state.control_mode == HERO_MODE_DYING)
        return 0;
    return 1;
}
