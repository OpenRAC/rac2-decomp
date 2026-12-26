#include "common.h"
#include "pvars/three_effect.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern void moby_set_state(void *, int, int);
extern void *moby_get_hit(void *, int, int);
extern void DeleteMoby(void *);
extern void *part_spawn_object_following_effect(float *, u8 *, int, int, int, int, int, int, float, float);
extern void part_l00_spawn_spark_burst_pal(u8 *, float *, float *, int, int, float, float, float, float, float);
extern void part_explode_object_into_pieces_pal(void *, void *, void *, void *, int, int, int, int, int, int, int);
extern char *moby_l00_spawn_child(u8 *, int, int);
extern float g_effect_explode_params_c __attribute__((sda));
extern float g_effect_explode_params_b __attribute__((sda));
extern float g_effect_explode_params_a __attribute__((sda));

/* Three-state effect object: spawns its first effect, waits for the hit, then fires the closing effects and retires itself. */
void three_state_effect_update_pal(Moby *moby)
{
    Vec4 offset;
    Vec4 drift;
    ThreeEffectVars *vars = moby->pvars;

    offset.q = 0;
    offset.f[1] = -0.14f;
    offset.f[2] = 0.14f;
    switch (moby->state) {
    case 0:
        part_spawn_object_following_effect(offset.f, moby, 0x50088030, -1, 1, -1, 0, -1, 136500.0f, 0.75f);
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (moby_get_hit(moby, 0x4010000, 0)) {
            if (vars->is_stopped == 0)
                moby_set_state(moby, 2, -1);
        }
        moby->hit_slot = MOBY_NO_HIT;
        break;
    case 2:
        drift.q = 0;
        drift.f[1] = -0.060000002f;
        drift.f[2] = 0.020000001f;
        part_l00_spawn_spark_burst_pal(moby, offset.f, drift.f, 25, 2, 0.2f, 0.10000001f, 1.5f, 6.0f, 0.8f);
        part_explode_object_into_pieces_pal(moby, &g_effect_explode_params_a, &g_effect_explode_params_b, &g_effect_explode_params_c,
                          0xFFFF, 0, -1, 0, 0xFFFF, 0xFF, 0);
        moby_l00_spawn_child(moby, 0x1299, 0);
        DeleteMoby(moby);
        break;
    }
}
