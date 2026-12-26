#include "common.h"
#include "pvars/triggered_burst4713.h"
#include "structs/moby.h"
#include "structs/vector.h"


extern s32 g_burst_explode_param_c __attribute__((sda));
extern s32 g_burst_explode_param_b __attribute__((sda));
extern s32 g_burst_explode_param_a __attribute__((sda));

extern void moby_set_state(char *, s32, s32);
extern void *moby_get_hit(char *, s32, s32);
extern void *part_spawn_object_following_effect(void *, char *, s32, s32, float, float, s32, s32, s32, s32);
extern void part_explode_object_into_pieces(char *, s32 *, s32 *, s32 *, s32, s32, s32, s32, s32, s32, s32);
extern void moby_compute_local_point(char *, void *, float, float, float);
extern char *SpawnExplosion(void *, s32, s32, s32, float, float, s32, s32, s32, s32, s32, s32, s32, s32);
extern char *moby_l00_spawn_child(char *, s32, s32);
extern void DeleteMoby(char *);

/* Three-state effect object: arms its emitter, waits for the trigger, then plays the burst and retires. */
/* Update handler for moby class 4713: it arms itself, waits for a trigger, then plays a burst effect and removes itself. */
void triggered_l20_burst_update_2(Moby *moby)
{
    Vec4 burst_pos;
    TriggeredBurst4713Vars *vars = moby->pvars;

    switch (moby->state) {
    case 0:
        burst_pos.q = 0;
        burst_pos.f[2] = 2.0f;
        part_spawn_object_following_effect(&burst_pos, moby, 0x40204080, -1, 420000.0f, 1.0f, 1, -1, 0, -1);
        moby_set_state(moby, 1, -1);
        return;
    case 1:
        if (moby_get_hit(moby, 0x04010000, 0) != 0 && vars->unbreakable == 0)
            moby_set_state(moby, 2, -1);
        moby->hit_slot = MOBY_NO_HIT;
        return;
    case 2:
        part_explode_object_into_pieces(moby, &g_burst_explode_param_a, &g_burst_explode_param_b, &g_burst_explode_param_c, 0xFFFF, 0, -1, 0, 0xFFFF, 0xFF, 0);
        moby_compute_local_point(moby, &burst_pos, 0.0f, 0.0f, 2.0f);
        SpawnExplosion(&burst_pos, 0, 0x19, 0x14, 0.5f, 20.0f, 0x14, 0x14, 0x2D, 1, 1, 1, 0, 0);
        moby_l00_spawn_child(moby, 0x126A, 0);
        DeleteMoby(moby);
        return;
    }
}
