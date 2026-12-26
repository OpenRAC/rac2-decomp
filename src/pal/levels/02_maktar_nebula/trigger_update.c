#include "common.h"
#include "pvars/trigger2647.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern unsigned char g_barlow_hint_inside_flag;
extern int IsPointInCuboid(void *, int);
extern void hero_trigger_spawn_effect(void);
extern void moby_set_state(char *, int, int);
extern void moby_set_state();

/* Updates a trigger volume. State 0 marks it and moves to state 1; state 1 spawns the hero effect and, while the hero is inside the cuboid, sets the hero's field at +0x19A to 4 (PAL). */
void trigger_l02_update_pal(Moby *moby) {
    Trigger2647Vars *state = moby->pvars;

    switch (moby->state) {
    case 0:
        moby->update_dist = 0xFF;
        if (g_barlow_hint_inside_flag == 0)
            g_hero.pack_disabled = 1;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        hero_trigger_spawn_effect();
        if (IsPointInCuboid(&g_hero.motion, state->cuboid_index))
            g_hero.ledge_camera_timer = 4;
        break;
    }
}
