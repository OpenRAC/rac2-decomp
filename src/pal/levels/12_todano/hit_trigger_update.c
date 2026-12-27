#include "common.h"
#include "pvars/hit_trigger.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "game/audio.h"

extern double g_fade_in_param_c __attribute__((sda));
extern double g_fade_in_param_b __attribute__((sda));
extern double g_fade_in_param_a __attribute__((sda));
extern void part_explode_object_into_pieces_pal(void *, void *, void *, void *, int, int, int, int, int, int, int);
extern int g_hit_trigger_value_l13 __attribute__((sda));

/* Moby class 4871 update. Waits for a hit, then plays its effect and sound (PAL: its own object-explode helper). */
void hit_trigger_update_pal(Moby *moby) {
    HitTriggerVars *vars = moby->pvars;

    switch (moby->state) {
    case 0:
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (moby_get_hit(moby, 0x04010000, 0) != 0 && vars->stays_on == 0) {
            moby_set_state(moby, 2, -1);
            PlayMobySound(0, 0, moby);
        }
        moby->hit_slot = MOBY_NO_HIT;
        break;
    case 2:
        part_explode_object_into_pieces_pal(moby, &g_fade_in_param_a, &g_fade_in_param_b, &g_fade_in_param_c, 0xFFFF, 0, g_hit_trigger_value_l13, 0,
                    0xFFFF, 0xFF, 0);
        moby_spawn_child_l00(moby, 0x1308, 0);
        DeleteMoby(moby);
        break;
    }
}
