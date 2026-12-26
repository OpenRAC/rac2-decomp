#include "common.h"
#include "structs/hero.h"

extern unsigned char g_hero_l03_state_block[];
extern float func_2EF158(void *, void *);
extern void func_2B8300(int, int, void *);

/* Fires a trigger on the object when the hero is standing close to it. */
void moby_trigger_when_hero_near_pal(unsigned char *object) {
    Hero *hero = g_hero_l03_state_block;

    if (hero->vehicle_mode == 0)
        if (func_2EF158(&hero->motion, object + 0x10) < 1.7f)
            func_2B8300(1, 0x3F, object);
}

