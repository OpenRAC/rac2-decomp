#include "common.h"
#include "pvars/spark_pod.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern void moby_set_state();
extern void FastVecAdd(void *, void *, void *);
extern void *moby_get_hit(void *, int, int);
extern u8 g_unlock_flag_c __attribute__((sda));
extern u8 g_message_sequence_flags[];
extern u8 g_message_queue[];
extern s32 req_push_queue(u8 *, s32);
extern s32 req_launch_queued(u8 *);
extern void DeleteMoby(u8 *);
extern s32 g_current_map_index __attribute__((sda));
extern u8 g_moby_group_flags[];
extern void *moby_get_hit(void *, int, int);
extern void matrix_mul_vec3(void *, void *, void *);
typedef struct Pair {
    float size_a;
    float size_b;
} Pair;
extern const Pair g_spark_pod_sizes_a;
extern const Pair g_spark_pod_sizes_b;
extern const VecQuad g_spark_pod_colors[2];
extern s32 g_hovering_object_count __attribute__((sda));
extern void part_explode_object_into_pieces_pal(void *, void *, void *, void *, s32, s32, s32, s32, s32, unsigned char, s32);
extern void *part_spawn_object_following_effect(void *, void *, int, int, int, int, int, int, float, float);
extern void part_spawn_scaled_bolts_pal(void *, int, float);
extern void *cam_moby_create_pal(void *, int, int, int, void *, void *, void *, int, float, float);
extern void part_spawn_glow_fade_effects_pal(void *,void *,int,int,void *,u32,void *,float,float,float,float);
extern void part_throw_spark_fan_pal(u8 *, float, float);
extern u8 g_moby_nibble_table[];
extern int g_current_map_index __attribute__((sda));

/* Updates a spark pod: spawns its glow effects, then on destruction explodes into pieces, bolts and sparks. */
void spark_pod_update_pal(Moby *moby) {
    SparkPodVars *vars = moby->pvars;
    Pair size_a = g_spark_pod_sizes_a;
    Pair size_b = g_spark_pod_sizes_b;
    VecQuad colors[2];
    float offset[4] __attribute__((aligned(16)));
    float flare_pos[4] __attribute__((aligned(16)));
    float flare_dir[4] __attribute__((aligned(16)));

    colors[0] = g_spark_pod_colors[0];
    colors[1] = g_spark_pod_colors[1];
    switch (moby->state) {
    case 0:
        *(VecQuad *)offset = 0;
        offset[2] = 4.0f;
        part_spawn_object_following_effect(offset, moby, 0x28208080, -1, 0, -1, 0, 0x60, 409500.0f, 0.0f);
        part_spawn_object_following_effect(offset, moby, 0x20208080, -1, 1, -1, 0, 0x60, 367500.0f, 0.75f);
        if (vars->unbreakable != 0)
            g_hovering_object_count = g_hovering_object_count - 1;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (moby_get_hit(moby, 0x4010000, 0) != 0 && vars->unbreakable == 0) {
            g_hovering_object_count = g_hovering_object_count - 1;
            moby_set_state(moby, 2, -1);
        }
        moby->hit_slot = MOBY_NO_HIT;
        break;
    case 2:
        part_explode_object_into_pieces_pal(moby, colors, &size_b, &size_a, 0xB, 0, 1, 5, 0xFFFF, 0xFF, 0);
        part_spawn_scaled_bolts_pal(moby, 1, 4.0f);
        *(VecQuad *)offset = 0;
        offset[1] = -0.120000005f;
        offset[2] = 0.060000002f;
        matrix_mul_vec3(offset, offset, moby->rot_rows);
        cam_moby_create_pal(moby, 1, moby->oclass, 1, moby->position, moby->rot, offset, 0xFF, 0.0f, 15.0f);
        *(VecQuad *)flare_pos = 0;
        flare_pos[1] = 0.2f;
        flare_pos[2] = 4.3f;
        matrix_mul_vec3(flare_pos, flare_pos, moby->rot_rows);
        FastVecAdd(flare_pos, flare_pos, moby->position);
        *(VecQuad *)flare_dir = 0;
        flare_dir[1] = 0.060000002f;
        flare_dir[2] = 0.030000001f;
        matrix_mul_vec3(flare_dir, flare_dir, moby->rot_rows);
        part_spawn_glow_fade_effects_pal(moby,flare_pos,4,1,flare_dir,0x50404040,0,0.25f,5.0f,0.5f,1.0f);
        part_throw_spark_fan_pal(moby, 0.020000001f, 0.28000003f);
        DeleteMoby(moby);
        break;
    }
}



