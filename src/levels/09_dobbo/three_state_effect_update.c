#include "common.h"
#include "units.h"
#include "pvars/three_effect.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "game/particles.h"


extern void *part_spawn_object_following_effect(float *, u8 *, int, float, int, int, float, int, int, int);
extern void part_l00_spawn_spark_burst(u8 *, float *, float, float *, float, int, int, float, float, float);
extern float g_effect_explode_params_c __attribute__((sda));
extern float g_effect_explode_params_b __attribute__((sda));
extern float g_effect_explode_params_a __attribute__((sda));

/* Three-state effect object: spawns its first effect, waits for the hit, then fires the closing effects and retires itself. */
void three_state_effect_update(Moby *moby)
{
    Vec4 a;
    Vec4 b;
    ThreeEffectVars *state = moby->pvars;

    a.q = 0;
    a.f[1] = -0.14f;
    a.f[2] = 0.14f;
    switch (moby->state) {
    case 0:
        part_spawn_object_following_effect(a.f, moby, 0x50088030, 136500.0f, -1, 1, 0.75f, -1, 0, -1);
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (moby_get_hit(moby, 0x4010000, 0)) {
            if (state->is_stopped == 0)
                moby_set_state(moby, 2, -1);
        }
        moby->hit_slot = MOBY_NO_HIT;
        break;
    case 2:
        b.q = 0;
        b.f[1] = -PER_SEC(3);
        b.f[2] = PER_SEC(1);
        part_l00_spawn_spark_burst(moby, a.f, 0.2f, b.f, PER_SEC(5), 25, 2, 1.5f, 6.0f, 0.8f);
        part_explode_object_into_pieces(moby, &g_effect_explode_params_a, &g_effect_explode_params_b, &g_effect_explode_params_c,
                          0xFFFF, 0, -1, 0, 0xFFFF, 0xFF, 0);
        moby_l00_spawn_child(moby, 0x1299, 0);
        DeleteMoby(moby);
        break;
    }
}
