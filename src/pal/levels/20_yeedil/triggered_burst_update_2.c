#include "common.h"
#include "pvars/triggered_burst4713.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "game/particles.h"


extern s32 g_burst_explode_param_c __attribute__((sda));
extern s32 g_burst_explode_param_b __attribute__((sda));
extern s32 g_burst_explode_param_a __attribute__((sda));

extern void *part_spawn_object_following_effect(void *, char *, s32, float, s32, s32, float, s32, s32, s32);
extern char *SpawnExplosion_pal(void *, float, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, float);

/* Three-state effect object: arms its emitter, waits for the trigger, then plays the burst and retires. */
/* Update handler for moby class 4713: it arms itself, waits for a trigger, then plays a burst effect and removes itself. */
void triggered_burst_update_2_l20_pal(Moby *moby)
{
    Vec4 burst_pos;
    TriggeredBurst4713Vars *vars = moby->pvars;

    switch (moby->state) {
    case 0:
        burst_pos.q = 0;
        burst_pos.f[2] = 2.0f;
        part_spawn_object_following_effect(&burst_pos, moby, 0x40204080, 420000.0f, -1, 1, 1.0f, -1, 0, -1);
        moby_set_state(moby, 1, -1);
        return;
    case 1:
        if (moby_get_hit(moby, 0x04010000, 0) != 0 && vars->unbreakable == 0)
            moby_set_state(moby, 2, -1);
        moby->hit_slot = MOBY_NO_HIT;
        return;
    case 2:
        part_explode_object_into_pieces_pal(moby, &g_burst_explode_param_a, &g_burst_explode_param_b, &g_burst_explode_param_c, 0xFFFF, 0, -1, 0, 0xFFFF, 0xFF, 0);
        moby_compute_local_point(moby, &burst_pos, 0.0f, 0.0f, 2.0f);
        SpawnExplosion_pal(&burst_pos, 0.5f, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 1, 1, 1, 0, 0, 20.0f);
        moby_spawn_child_l00(moby, 0x126A, 0);
        DeleteMoby(moby);
        return;
    }
}
