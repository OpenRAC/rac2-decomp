#include "common.h"

typedef int Quad __attribute__((mode(TI)));
typedef union Vec {
    Quad q;
    float f[4];
} Vec;
#define FIELD(t, p, o) (*(t *)((char *)(p) + (o)))

typedef struct Stage {
    char pad[0x30];
    int busy, frame;
    char pad38[12];
    short count;
    char pad46[0x146];
    char *objects[4];
} Stage;

extern Stage g_gorn_stage_state;
extern int g_current_map_index;
extern float g_effect_row_table[][8];
extern char g_cutscene_particle_vel_a[16] SDATA(D_L15_001A9420);
extern char g_cutscene_particle_vel_b[16] SDATA(D_L15_001A9430);
extern char g_cutscene_particle_vel_c[16] SDATA(D_L15_001A9440);
extern void anim_start_startup_animations(void);
extern void UpdateEquipmentPieces(void *);
extern void math_store_angle_update_result(void *, void *, int, int, float);
extern void vec_fast_to_int_helper(void *, void *);
extern void quaternion_to_rotation_basis(void *, void *);
extern void moby_compute_local_point(void *, void *, float, float, float);
extern char *part_spawn_shockwave_burst(void *, int, int, int, int, int, int, int, int, int, int, float);
extern int math_random_int_below(int);
extern float math_random_signed_float_range(float, float);
extern float math_random_float_range(float, float);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern char *moby_spawn_shot_effect(void *, void *, void *, int, int, int, int, int, float);
extern void moby_transform_joint_point(void *, int, void *);
extern void copy_matrix3x4(void *, void *);
extern void matrix_mul_vec3(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void vec_add_random_offset(void *, float);
extern void *part_spawn_object_relative_particle(void *, void *, void *, void *, int);

/* Updates the stage objects and emits effects at the scripted frame counts. */
void UpdateGornStageEffects(void)
{
    /* The joint transform reuses the earlier effect vectors and writes 64 bytes. */
    union {
        struct { Vec a, b, c; } effect;
        Vec joint[4];
    } scratch;
    Vec nozzle_rotation[3], nozzle_offset, velocity, particle_pos_1, particle_pos_2, particle_pos_3, particle_pos_4;
    char *obj;
    int i;
    float sign;
    float *emitter_points;

    anim_start_startup_animations();
    for (i = 0; i < g_gorn_stage_state.count; i++) {
        char *obj = g_gorn_stage_state.objects[i];
        if (obj && FIELD(short, obj, 0xAA) == 0xE29) {
            FIELD(unsigned short, obj, 0x34) |= 0x800;
        }
        if (FIELD(short, obj, 0xAA) == 0xD54) {
            UpdateEquipmentPieces(obj);
        }
        if (obj && FIELD(short, obj, 0xAA) == MOBY_CLASS_TV_SCREENS) {
            if (FIELD(char *, obj, 0x68)) {
                math_store_angle_update_result(obj, FIELD(char *, obj, 0x68) + 0xC,
                                 0x80AAAAD2, 0x80396464, 0.061086535f);
            }
        }
    }
    if (g_current_map_index != 15 || g_gorn_stage_state.busy) {
        return;
    }

    obj = g_gorn_stage_state.objects[2];
    if (g_gorn_stage_state.frame == 13) {
        vec_fast_to_int_helper(FIELD(char *, obj, 0x58) + 0x10, &scratch.effect.b);
        quaternion_to_rotation_basis(&scratch.effect.b, obj + 0xC0);
        moby_compute_local_point(obj, &scratch.effect.a, 4, 3, 5);
        part_spawn_shockwave_burst(&scratch.effect.a, 1, 25, 20, 20, 20, 45, 1, 1, 1, 0, 1.5f);
    }
    if ((unsigned)(g_gorn_stage_state.frame - 20) >= 31 && !math_random_int_below(3)) {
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
        vec_scale_to_length(&scratch.effect.c, &scratch.effect.c, 1.1666667f);
        moby_spawn_shot_effect(obj, &scratch.effect.a, &scratch.effect.c, 0xbe4620, 0x783214, 1, 0, 1, sign);
    }
    if (g_gorn_stage_state.frame < 140) {
        char *obj = g_gorn_stage_state.objects[3];
        float speed_scale = .4f;
        moby_transform_joint_point(obj, 0, scratch.joint);
        /* Only the three rotation rows are needed by the following transforms. */
        copy_matrix3x4(nozzle_rotation, scratch.joint);
        nozzle_offset.q = 0;
        nozzle_offset.f[0] = -.3f;
        nozzle_offset.f[3] = 1;
        velocity.q = 0;
        matrix_mul_vec3(&particle_pos_1, &nozzle_offset, nozzle_rotation);
        FastVecAdd(&particle_pos_1, &particle_pos_1, obj + 0x10);
        particle_pos_1.f[3] = 0;
        particle_pos_2.q = particle_pos_1.q;
        particle_pos_3.q = particle_pos_1.q;
        particle_pos_4.q = particle_pos_1.q;
        vec_add_random_offset(&particle_pos_1, .3f);
        vec_add_random_offset(&particle_pos_2, .3f);
        vec_add_random_offset(&particle_pos_3, .3f);
        vec_add_random_offset(&particle_pos_4, .3f);
        velocity.f[0] = -(math_random_float_range(30, 40) * 0.016666668f) * speed_scale;
        matrix_mul_vec3(&velocity, &velocity, nozzle_rotation);
        part_spawn_object_relative_particle(obj, &particle_pos_1, &velocity, g_cutscene_particle_vel_a, 1);
        velocity.f[0] = -(math_random_float_range(30, 40) * 0.016666668f) * speed_scale;
        matrix_mul_vec3(&velocity, &velocity, nozzle_rotation);
        part_spawn_object_relative_particle(obj, &particle_pos_2, &velocity, g_cutscene_particle_vel_a, 1);
        velocity.f[0] = -(math_random_float_range(30, 40) * 0.016666668f) * speed_scale;
        matrix_mul_vec3(&velocity, &velocity, nozzle_rotation);
        part_spawn_object_relative_particle(obj, &particle_pos_3, &velocity, g_cutscene_particle_vel_b, 1);
        velocity.f[0] = -(math_random_float_range(30, 40) * 0.016666668f) * speed_scale;
        matrix_mul_vec3(&velocity, &velocity, nozzle_rotation);
        part_spawn_object_relative_particle(obj, &particle_pos_4, &velocity, g_cutscene_particle_vel_c, 1);
    }
}
