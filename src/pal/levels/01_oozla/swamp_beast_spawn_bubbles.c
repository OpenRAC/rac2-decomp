#include "common.h"
#include "pal_units.h"
#include "game/collision.h"
#include "game/gameplay.h"
#include "vector_math.h"
#include "game/particles.h"

#include "pvars/oozla_swamp_beast.h"
#include "structs/moby.h"
#include "structs/vector.h"
extern float level_get_water_height_pal(void);
extern void part_spawn_water_splash_effects_pal(void *a0, int a1, int a2, int a3);
extern f32 g_water_height_l01[];

/* Makes bubbles rise from the object when it is over water, and a splash when it is moving fast (PAL version). */
void swamp_beast_spawn_bubbles_pal(Moby *object)
{
    OozlaSwampBeastVars *state = object->pvars;
    float bubble_pos[4];
    float value;
    int i;

    coll_probe_ground_height_below(object->position, 0, 0.5f);
    if (GetCollHitMaterial() != 3)
        return;
    {
        u8 *src_pos = object->position;
        u8 *speed_vec = (u8 *)state->reaction.velocity;
        i = 0;
        while (i >= 0) {
            vec_copy(bubble_pos, src_pos);
            vec_add_random_offset(bubble_pos, 0.15f);
            bubble_pos[2] = level_get_water_height_pal();
            value = math_random_float_range(0.3f, 2.5f);
            part_spawn_ripple(bubble_pos, (int)g_water_height_l01,
                          (int)((((u32)math_random_int_below(6) + 0x14) << 24) | 0x5060), value, PAL_SPEED(11000.0f));
            i--;
        }
        value = PAL_SPEED(PER_SEC(2));
        if (value < FastVecLength(speed_vec) || value < FastVecLength(state->last_step))
            part_spawn_water_splash_effects_pal(object, 3, 10, 1);
    }
}
