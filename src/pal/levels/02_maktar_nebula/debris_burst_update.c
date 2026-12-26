#include "include_asm.h"


#include "common.h"
#include "pvars/debris_burst.h"
#include "structs/moby.h"
#include "structs/vector.h"
extern void moby_set_state(u8 *,s32,s32);
extern u8 *SpawnExplosion_pal(void *, int, int, int, int, int, int, int, float, float,
                           int, int, int, void *);
typedef struct Pair {
    float size_a;
    float size_b;
} Pair;
extern const Pair g_debris_burst_params_a;
extern const Pair g_debris_burst_params_b;
extern const VecQuad g_debris_burst_colors[2];
extern void part_explode_object_into_pieces_pal(void *, void *, void *, void *, s32, s32, s32, s32, s32, unsigned char, s32);
extern void vec_local_offset_to_world(char *, char *, float, float, float);
extern int fast_dec_word_timer(void *);
extern void matrix_mul_vec3(void *, void *, void *);
extern int math_random_int_range(int, int);
extern void part_l00_spawn_spark_burst_pal(void *,void *,float,void *,float,int,unsigned char,float,float,float);

/* Updates the debris burst: breaks into pieces, then sets off a chain of explosions and smoke. (PAL: 50 Hz timings) */
void debris_burst_update_pal(Moby *moby) {
    DebrisBurstVars *vars = moby->pvars;
    int state_id = moby->state;
    Pair size_a = g_debris_burst_params_a;
    Pair size_b = g_debris_burst_params_b;
    VecQuad colors[2];
    float origin[4] __attribute__((aligned(16)));
    float world_pos[4] __attribute__((aligned(16)));

    colors[0] = g_debris_burst_colors[0];
    colors[1] = g_debris_burst_colors[1];
    *(VecQuad *)origin = 0;
    switch (state_id) {
    case 0:
        part_explode_object_into_pieces_pal(moby, colors, &size_b, &size_a, 0xFFFF, 0, -1, 0x10, 0xFFFF, 0xFF, 0);
        moby->collision = moby->pclass->collision;
        moby->parts_left = 0;
        vec_local_offset_to_world((char *)moby, (char *)world_pos, origin[0], origin[1], origin[2]);
        SpawnExplosion_pal(world_pos, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 0, moby->scale * 7.0f,
                      20.0f, 1, 1, 1, 0);
        vars->delay = 0x11;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (fast_dec_word_timer(vars) != 0) {
            vec_local_offset_to_world((char *)moby, (char *)world_pos, origin[0], origin[1], origin[2]);
            SpawnExplosion_pal(world_pos, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 0,
                          moby->scale * 3.5f, 20.0f, 0, 0, 0, 0);
            vars->burst_delay = 0x64;
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (fast_dec_word_timer(&vars->burst_delay) != 0 || vars->burst_delay >= 0x4C) {
            *(VecQuad *)world_pos = 0;
            world_pos[1] = -0.020000001f;
            world_pos[2] = 0.060000002f;
            matrix_mul_vec3(world_pos, world_pos, moby->rot_rows);
            part_l00_spawn_spark_burst_pal(moby,origin,0.0f,world_pos,0.040000003f,math_random_int_range(3,6),0,0.5f,15.0f,2.0f);
            part_l00_spawn_spark_burst_pal(moby,origin,0.0f,world_pos,0.040000003f,math_random_int_range(3,6),1,0.5f,15.0f,2.0f);
            vars->burst_delay = ((s32)(math_random_int_range(0x2D, 0x5A)) * 5 + 2) / 6;
        }
        break;
    }
}

