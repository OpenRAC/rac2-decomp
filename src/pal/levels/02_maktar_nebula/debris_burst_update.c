#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/moby.h"

#include "pvars/debris_burst.h"
#include "structs/moby.h"
#include "structs/vector.h"
extern u8 *SpawnExplosion_pal(void *, int, int, int, int, int, int, int, float, float,
                           int, int, int, void *);
typedef struct DebrisBurstPair {
    float size_a;
    float size_b;
} DebrisBurstPair;
extern const DebrisBurstPair g_debris_burst_params_a;
extern const DebrisBurstPair g_debris_burst_params_b;
extern const VecQuad g_debris_burst_colors[2];
extern void part_explode_object_into_pieces_pal(void *, void *, void *, void *, s32, s32, s32, s32, s32, unsigned char, s32);
extern void part_spawn_spark_burst_l00_pal(void *,void *,float,void *,float,int,unsigned char,float,float,float);

/* Updates the debris burst: breaks into pieces, then sets off a chain of explosions and smoke. (PAL: 50 Hz timings) */
void debris_burst_update_pal(Moby *moby) {
    DebrisBurstVars *vars = moby->pvars;
    int state_id = moby->state;
    DebrisBurstPair params_a = g_debris_burst_params_a;
    DebrisBurstPair params_b = g_debris_burst_params_b;
    VecQuad table_copy[2];
    float zero_vec[4] __attribute__((aligned(16)));
    float effect_pos[4] __attribute__((aligned(16)));

    table_copy[0] = g_debris_burst_colors[0];
    table_copy[1] = g_debris_burst_colors[1];
    *(VecQuad *)zero_vec = 0;
    switch (state_id) {
    case 0:
        part_explode_object_into_pieces_pal(moby, table_copy, &params_b, &params_a, 0xFFFF, 0, -1, 0x10, 0xFFFF, 0xFF, 0);
        moby->collision = moby->pclass->collision;
        moby->parts_left = 0;
        vec_local_offset_to_world(moby, effect_pos, zero_vec[0], zero_vec[1], zero_vec[2]);
        SpawnExplosion_pal(effect_pos, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 0, moby->scale * 7.0f,
                      20.0f, 1, 1, 1, 0);
        vars->delay = 0x11;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (fast_dec_word_timer(vars) != 0) {
            vec_local_offset_to_world(moby, effect_pos, zero_vec[0], zero_vec[1], zero_vec[2]);
            SpawnExplosion_pal(effect_pos, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 0,
                          moby->scale * 3.5f, 20.0f, 0, 0, 0, 0);
            vars->burst_delay = 0x64;
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (fast_dec_word_timer(&vars->burst_delay) != 0 || vars->burst_delay >= 0x4C) {
            *(VecQuad *)effect_pos = 0;
            effect_pos[1] = -PAL_SPEED(PER_SEC(1));
            effect_pos[2] = 0.060000002f;
            matrix_mul_vec3(effect_pos, effect_pos, moby->rot_rows);
            part_spawn_spark_burst_l00_pal(moby,zero_vec,0.0f,effect_pos,PAL_SPEED(PER_SEC(2)),math_random_int_range(3,6),0,0.5f,15.0f,2.0f);
            part_spawn_spark_burst_l00_pal(moby,zero_vec,0.0f,effect_pos,PAL_SPEED(PER_SEC(2)),math_random_int_range(3,6),1,0.5f,15.0f,2.0f);
            vars->burst_delay = PAL_FRAMES(math_random_int_range(0x2D, 0x5A));
        }
        break;
    }
}
