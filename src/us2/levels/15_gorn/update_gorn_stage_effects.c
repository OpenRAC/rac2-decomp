/* UpdateGornStageEffects_us2, the USA v2.00 copy of UpdateGornStageEffects: the same C, plus a level test (0x33) before the
 * 0xFA0 effect. */
#include "common.h"
#include "moby_classes.h"
#include "globals/scene_playback_state.h"
#include "units.h"
#include "enums/level.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/animation.h"
#include "game/gameplay.h"
#include "game/particles.h"
#include "globals/gorn_stage_state.h"

extern ScenePlaybackState g_scene_playback_state_l15;
extern int g_current_map_index;
extern float g_effect_row_table[][8];
extern char g_cutscene_particle_vel_a[16] SDATA(D_L15_001A9420);
extern char g_cutscene_particle_vel_b[16] SDATA(D_L15_001A9430);
extern char g_cutscene_particle_vel_c[16] SDATA(D_L15_001A9440);
extern void ship_update_parts_us2(void *);

/* Updates the Gorn stage objects and emits the scripted effects (USA v2.00: skips the 0xFA0 effect on map 0x33). */
void UpdateGornStageEffects_us2(void)
{
    /* The joint transform reuses the earlier effect vectors and writes 64 bytes. */
    union {
        struct { Vec4 a, b, c; } effect;
        Vec4 joint[4];
    } scratch;
    Vec4 matrix[3], offset, velocity, first, second, third, fourth;
    Moby *moby;
    int i;
    float sign;
    float *row;

    anim_start_startup_animations();
    for (i = 0; i < g_scene_playback_state_l15.count; i++) {
        /* Stage.objects[i], word 99 of the stage. */
        char **slot = (char * *)((u8 *)&g_scene_playback_state_l15 + (i) * 4);
        Moby *moby = slot[99];
        if (moby && moby->oclass == MOBY_CLASS_SCENE_ACTOR) {
            moby->flags |= 0x800;
        }
        if (moby->oclass == MOBY_CLASS_PLAYER_SHIP) {
            ship_update_parts_us2(moby);
        }
        if (moby && moby->oclass == MOBY_CLASS_TV_SCREENS && g_current_map_index != 0x33) {
            if (moby->pvars) {
                moby_pulse_glow(moby, moby->pvars + 0xC,
                                 0x80AAAAD2, 0x80396464, PER_SEC(DEG(210)));
            }
        }
    }
    if (g_current_map_index != LEVEL_GORN || g_scene_playback_state_l15.selected) {
        return;
    }

    moby = g_scene_playback_state_l15.objects[2];
    if (g_scene_playback_state_l15.frame == 13) {
        vec_fast_to_int_helper((moby->cur_frame_data) + 0x10, &scratch.effect.b);
        quaternion_to_rotation_basis(&scratch.effect.b, moby->rot_rows[0]);
        moby_compute_local_point(moby, &scratch.effect.a, 4, 3, 5);
        part_spawn_shockwave_burst(&scratch.effect.a, 1, 25, 20, 20, 20, 45, 1, 1, 1, 0, 1.5f);
    }
    if ((unsigned)(g_scene_playback_state_l15.frame - 20) >= 31 && !math_random_int_below(3)) {
        sign = 1;
        if (math_random_int_below(2)) {
            sign = -1;
        }
        row = g_effect_row_table[math_random_int_below(3)];
        moby_compute_local_point(moby, &scratch.effect.a, row[0], row[1], row[2]);
        moby_compute_local_point(moby, &scratch.effect.b, row[4], row[5], row[6]);
        scratch.effect.b.f[0] += math_random_signed_float_range(.5f, 1.5f);
        scratch.effect.b.f[1] += math_random_signed_float_range(.5f, 1.5f);
        scratch.effect.b.f[2] += math_random_signed_float_range(.5f, 1.5f);
        FastVecSub(&scratch.effect.c, &scratch.effect.b, &scratch.effect.a);
        vec_scale_to_length(&scratch.effect.c, &scratch.effect.c, PER_SEC(70));
        moby_spawn_shot_effect(moby, &scratch.effect.a, &scratch.effect.c, 0xbe4620, 0x783214, 1, 0, 1, sign);
    }
    if (g_scene_playback_state_l15.frame < 140) {
        Moby *moby = g_scene_playback_state_l15.objects[3];
        float strength = .4f;
        moby_transform_joint_point(moby, 0, scratch.joint);
        /* Only the three rotation rows are needed by the following transforms. */
        copy_matrix3x4(matrix, scratch.joint);
        offset.q = 0;
        offset.f[0] = -.3f;
        offset.f[3] = 1;
        velocity.q = 0;
        matrix_mul_vec3(&first, &offset, matrix);
        FastVecAdd(&first, &first, moby->position);
        first.f[3] = 0;
        second.q = (VecQuad)first.q;
        third.q = (VecQuad)first.q;
        fourth.q = (VecQuad)first.q;
        vec_add_random_offset(&first, .3f);
        vec_add_random_offset(&second, .3f);
        vec_add_random_offset(&third, .3f);
        vec_add_random_offset(&fourth, .3f);
        velocity.f[0] = -(math_random_float_range(30, 40) * PER_SEC(1)) * strength;
        matrix_mul_vec3(&velocity, &velocity, matrix);
        part_spawn_object_relative_particle(moby, &first, &velocity, g_cutscene_particle_vel_a, 1);
        velocity.f[0] = -(math_random_float_range(30, 40) * PER_SEC(1)) * strength;
        matrix_mul_vec3(&velocity, &velocity, matrix);
        part_spawn_object_relative_particle(moby, &second, &velocity, g_cutscene_particle_vel_a, 1);
        velocity.f[0] = -(math_random_float_range(30, 40) * PER_SEC(1)) * strength;
        matrix_mul_vec3(&velocity, &velocity, matrix);
        part_spawn_object_relative_particle(moby, &third, &velocity, g_cutscene_particle_vel_b, 1);
        velocity.f[0] = -(math_random_float_range(30, 40) * PER_SEC(1)) * strength;
        matrix_mul_vec3(&velocity, &velocity, matrix);
        part_spawn_object_relative_particle(moby, &fourth, &velocity, g_cutscene_particle_vel_c, 1);
    }
}
