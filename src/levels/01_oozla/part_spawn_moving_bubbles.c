#include "common.h"
#include "pvars/muckdweller.h"
#include "structs/moby.h"
#include "structs/vector.h"


extern float coll_probe_ground_height_below(void *a0, int a1, float f12);
extern int GetCollHitMaterial(void);
extern void vec_add_random_offset(float *v, float f);
extern float level_get_water_height(void);
extern float math_random_float_range(float a, float b);
extern int math_random_int_below(int a);
extern void *part_spawn_ripple(char *a0, int a1, int a2, float f12, float f13);
extern float FastVecLength(void *a0);
extern f32 g_water_l01_height[];

/* Same body as func_L01_003B4480, with this function's own callees. */
/* Makes bubbles while the object moves and spawns a splash when it is fast enough. */
void part_spawn_moving_bubbles(Moby *moby)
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
        u8 *velocity_vec = (u8 *)state->reaction.velocity;
        i = 0;
        while (i >= 0) {
            *(VecQuad *)bubble_pos = *(VecQuad *)obj_pos;
            vec_add_random_offset(bubble_pos, 0.1f);
            bubble_pos[2] = level_get_water_height();
            size = math_random_float_range(0.2f, 2.0f);
            part_spawn_ripple((char *)bubble_pos, (int)g_water_l01_height,
                          (int)((((u32)math_random_int_below(6) + 0x14) << 24) | 0x5060), size, 10000.0f);
            i--;
        }
        if (0.0333333333f < FastVecLength(velocity_vec))
            part_spawn_water_splash_bubbles(moby, 3, 10, 1);
    }
}
