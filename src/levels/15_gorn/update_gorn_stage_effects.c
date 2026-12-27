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
#include "game/gameplay.h"
#include "game/animation.h"
#include "game/particles.h"
#include "globals/gorn_stage_state.h"

extern ScenePlaybackState g_scene_playback_state_l15;
extern int g_current_map_index;
extern float g_effect_row_table[][8];
extern char g_cutscene_particle_vel_a[16] SDATA(D_L15_001A9420);
extern char g_cutscene_particle_vel_b[16] SDATA(D_L15_001A9430);
extern char g_cutscene_particle_vel_c[16] SDATA(D_L15_001A9440);

/* Updates the stage objects and emits effects at the scripted frame counts. */
void UpdateGornStageEffects(void)
{
    /* The joint transform reuses the earlier effect vectors and writes 64 bytes. */
    union {
        struct { Vec4 a, b, c; } effect;
        Vec4 joint[4];
    } scratch;
    Vec4 nozzle_rotation[3], nozzle_offset, velocity, particle_pos_1, particle_pos_2, particle_pos_3, particle_pos_4;
    Moby *obj;
    int i;
    float sign;
    float *emitter_points;

    anim_start_startup_animations();
    for (i = 0; i < g_scene_playback_state_l15.count; i++) {
        Moby *obj = g_scene_playback_state_l15.objects[i];
        if (obj && obj->oclass == MOBY_CLASS_SCENE_ACTOR) {
            obj->flags |= 0x800;
        }
        if (obj->oclass == MOBY_CLASS_PLAYER_SHIP) {
            ship_update_parts(obj);
        }
        if (obj && obj->oclass == MOBY_CLASS_TV_SCREENS) {
            if (obj->pvars) {
                moby_pulse_glow(obj, obj->pvars + 0xC,
                                 0x80AAAAD2, 0x80396464, PER_SEC(DEG(210)));
            }
        }
    }
    if (g_current_map_index != LEVEL_GORN || g_scene_playback_state_l15.selected) {
        return;
    }

    obj = g_scene_playback_state_l15.objects[2];
    if (g_scene_playback_state_l15.frame == 13) {
        vec_fast_to_int_helper((obj->cur_frame_data) + 0x10, &scratch.effect.b);
        quaternion_to_rotation_basis(&scratch.effect.b, obj->rot_rows[0]);
        moby_compute_local_point(obj, &scratch.effect.a, 4, 3, 5);
        part_spawn_shockwave_burst(&scratch.effect.a, 1, 25, 20, 20, 20, 45, 1, 1, 1, 0, 1.5f);
    }
    if ((unsigned)(g_scene_playback_state_l15.frame - 20) >= 31 && !math_random_int_below(3)) {
        sign = 1;
        if (math_random_int_below(2)) {
            sign = -1;
        }
        emitter_points = g_effect_row_table[math_random_int_below(3)];
        moby_compute_local_point(obj, &scratch.effect.a, emitter_points[0], emitter_points[1], emitter_points[2]);
        moby_compute_local_point(obj, &scratch.effect.b, emitter_points[4], emitter_points[5], emitter_points[6]);
        scratch.effect.b.f[0] += math_random_signed_float_range(.5f, 1.5f);
        scratch.effect.b.f[1] += math_random_signed_float_range(.5f, 1.5f);
        scratch.effect.b.f[2] += math_random_signed_float_range(.5f, 1.5f);
        FastVecSub(&scratch.effect.c, &scratch.effect.b, &scratch.effect.a);
        vec_scale_to_length(&scratch.effect.c, &scratch.effect.c, PER_SEC(70));
        moby_spawn_shot_effect(obj, &scratch.effect.a, &scratch.effect.c, 0xbe4620, 0x783214, 1, 0, 1, sign);
    }
    if (g_scene_playback_state_l15.frame < 140) {
        Moby *obj = g_scene_playback_state_l15.objects[3];
        float speed_scale = .4f;
        moby_transform_joint_point(obj, 0, scratch.joint);
        /* Only the three rotation rows are needed by the following transforms. */
        copy_matrix3x4(nozzle_rotation, scratch.joint);
        nozzle_offset.q = 0;
        nozzle_offset.f[0] = -.3f;
        nozzle_offset.f[3] = 1;
        velocity.q = 0;
        matrix_mul_vec3(&particle_pos_1, &nozzle_offset, nozzle_rotation);
        FastVecAdd(&particle_pos_1, &particle_pos_1, obj->position);
        particle_pos_1.f[3] = 0;
        particle_pos_2.q = (VecQuad)particle_pos_1.q;
        particle_pos_3.q = (VecQuad)particle_pos_1.q;
        particle_pos_4.q = (VecQuad)particle_pos_1.q;
        vec_add_random_offset(&particle_pos_1, .3f);
        vec_add_random_offset(&particle_pos_2, .3f);
        vec_add_random_offset(&particle_pos_3, .3f);
        vec_add_random_offset(&particle_pos_4, .3f);
        velocity.f[0] = -(math_random_float_range(30, 40) * PER_SEC(1)) * speed_scale;
        matrix_mul_vec3(&velocity, &velocity, nozzle_rotation);
        part_spawn_object_relative_particle(obj, &particle_pos_1, &velocity, g_cutscene_particle_vel_a, 1);
        velocity.f[0] = -(math_random_float_range(30, 40) * PER_SEC(1)) * speed_scale;
        matrix_mul_vec3(&velocity, &velocity, nozzle_rotation);
        part_spawn_object_relative_particle(obj, &particle_pos_2, &velocity, g_cutscene_particle_vel_a, 1);
        velocity.f[0] = -(math_random_float_range(30, 40) * PER_SEC(1)) * speed_scale;
        matrix_mul_vec3(&velocity, &velocity, nozzle_rotation);
        part_spawn_object_relative_particle(obj, &particle_pos_3, &velocity, g_cutscene_particle_vel_b, 1);
        velocity.f[0] = -(math_random_float_range(30, 40) * PER_SEC(1)) * speed_scale;
        matrix_mul_vec3(&velocity, &velocity, nozzle_rotation);
        part_spawn_object_relative_particle(obj, &particle_pos_4, &velocity, g_cutscene_particle_vel_c, 1);
    }
}
