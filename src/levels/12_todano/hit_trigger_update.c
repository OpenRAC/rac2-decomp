#include "common.h"
#include "pvars/hit_trigger.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "game/particles.h"
#include "game/audio.h"

extern double g_hit_trigger_param_a __attribute__((sda));
extern double g_hit_trigger_param_b __attribute__((sda));
extern double g_hit_trigger_param_c __attribute__((sda));
extern int g_hit_trigger_value __attribute__((sda));

/* Moby class 4871 update. Waits for a hit, then plays its effect and sound. */
void hit_trigger_update(Moby *moby) {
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
        part_explode_object_into_pieces(moby, &g_hit_trigger_param_c, &g_hit_trigger_param_b, &g_hit_trigger_param_a, 0xFFFF, 0, g_hit_trigger_value, 0,
                    0xFFFF, 0xFF, 0);
        moby_spawn_child_l00(moby, 0x1308, 0);
        DeleteMoby(moby);
        break;
    }
}
