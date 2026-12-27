#include "common.h"
#include "pal_units.h"
#include "game/collision.h"
#include "game/gameplay.h"
#include "vector_math.h"
#include "game/particles.h"

#include "pvars/muckdweller.h"
#include "structs/moby.h"
#include "structs/vector.h"
extern float level_get_water_height_pal(void);
extern f32 g_water_height_l01[];

/* Same body as swamp_beast_spawn_bubbles, with this function's own callees. */
void part_spawn_moving_bubbles_pal(Moby *moby)
{
    MuckdwellerVars *state = moby->pvars;
    float bubble_pos[4];
    float size;
    int i;

    coll_probe_ground_height_below(moby->position, 0, 0.5f);
    if (GetCollHitMaterial() != 3)
        return;
    {
        u8 *obj_pos = moby->position;
        u8 *velocity = (u8 *)state->reaction.velocity;
        i = 0;
        while (i >= 0) {
            vec_copy(bubble_pos, obj_pos);
            vec_add_random_offset(bubble_pos, 0.1f);
            bubble_pos[2] = level_get_water_height_pal();
            size = math_random_float_range(0.2f, 2.0f);
            part_spawn_ripple(bubble_pos, (int)g_water_height_l01,
                          (int)((((u32)math_random_int_below(6) + 0x14) << 24) | 0x5060), size, PAL_SPEED(10000.0f));
            i--;
        }
        if (PAL_SPEED(PER_SEC(2)) < FastVecLength(velocity))
            part_spawn_water_splash_bubbles_pal(moby, 3, 10, 1);
    }
}
