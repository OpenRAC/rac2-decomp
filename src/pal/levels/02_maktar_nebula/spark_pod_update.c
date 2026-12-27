#include "common.h"
#include "globals/request_queue.h"
#include "pal_units.h"
#include "pvars/spark_pod.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/gameplay.h"

extern s32 g_current_map_index __attribute__((sda));
typedef struct SparkPodPair {
    float size_a;
    float size_b;
} SparkPodPair;
extern const SparkPodPair g_spark_pod_sizes_a;
extern const SparkPodPair g_spark_pod_sizes_b;
extern const VecQuad g_spark_pod_colors[2];
extern s32 g_hovering_object_count __attribute__((sda));
extern void part_explode_object_into_pieces_pal(void *, void *, void *, void *, s32, s32, s32, s32, s32, unsigned char, s32);
extern void *part_spawn_object_following_effect(void *, void *, int, int, int, int, int, int, float, float);
extern void part_spawn_scaled_bolts_pal(void *, int, float);
extern Moby *cam_moby_create_pal(void *, int, int, int, void *, void *, void *, int, float, float);
extern void part_spawn_glow_fade_effects_pal(void *,void *,int,int,void *,u32,void *,float,float,float,float);
extern void part_throw_spark_fan_pal(u8 *, float, float);
extern int g_current_map_index __attribute__((sda));

/* Updates a spark pod: spawns its glow effects, then on destruction explodes into pieces, bolts and sparks. */
void spark_pod_update_pal(Moby *moby) {
    SparkPodVars *vars = moby->pvars;
    SparkPodPair sizesA = g_spark_pod_sizes_a;
    SparkPodPair sizesB = g_spark_pod_sizes_b;
    VecQuad colors[2];
    float localOffset[4] __attribute__((aligned(16)));
    float flashPoint[4] __attribute__((aligned(16)));
    float flashStep[4] __attribute__((aligned(16)));

    colors[0] = g_spark_pod_colors[0];
    colors[1] = g_spark_pod_colors[1];
    switch (moby->state) {
    case 0:
        *(VecQuad *)localOffset = 0;
        localOffset[2] = 4.0f;
        part_spawn_object_following_effect(localOffset, moby, 0x28208080, -1, 0, -1, 0, 0x60, 409500.0f, 0.0f);
        part_spawn_object_following_effect(localOffset, moby, 0x20208080, -1, 1, -1, 0, 0x60, 367500.0f, 0.75f);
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
        part_explode_object_into_pieces_pal(moby, colors, &sizesB, &sizesA, 0xB, 0, 1, 5, 0xFFFF, 0xFF, 0);
        part_spawn_scaled_bolts_pal(moby, 1, 4.0f);
        *(VecQuad *)localOffset = 0;
        localOffset[1] = -0.120000005f;
        localOffset[2] = 0.060000002f;
        matrix_mul_vec3(localOffset, localOffset, moby->rot_rows);
        cam_moby_create_pal(moby, 1, moby->oclass, 1, moby->position, moby->rot, localOffset, 0xFF, 0.0f, 15.0f);
        *(VecQuad *)flashPoint = 0;
        flashPoint[1] = 0.2f;
        flashPoint[2] = 4.3f;
        matrix_mul_vec3(flashPoint, flashPoint, moby->rot_rows);
        FastVecAdd(flashPoint, flashPoint, moby->position);
        *(VecQuad *)flashStep = 0;
        flashStep[1] = 0.060000002f;
        flashStep[2] = 0.030000001f;
        matrix_mul_vec3(flashStep, flashStep, moby->rot_rows);
        part_spawn_glow_fade_effects_pal(moby,flashPoint,4,1,flashStep,0x50404040,0,0.25f,5.0f,0.5f,1.0f);
        part_throw_spark_fan_pal(moby, PAL_SPEED(PER_SEC(1)), PAL_SPEED(PER_SEC(14)));
        DeleteMoby(moby);
        break;
    }
}
