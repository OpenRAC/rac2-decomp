#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"


extern float math_random_angle(void);
extern float math_random_signed_float_range(float, float);
extern float FastAddRotations(float, float);
extern float FastSin(float);
extern float fast_arc_tan(float, float);
extern float vec_distance_xy(void *, void *);
extern float vec_distance_squared_xy(void *, void *);
extern void moby_set_state(char *, int, int);
extern void euler_rotation_basis(void *, void *);
extern void FastVecScale(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern char *moby_get_hit(char *, int, int);
extern f32 math_approach_target_with_direction_mode(void *, void *, int, float, float, float, float);
extern void update_moby_animation_state(char *);
extern int flag_set_first_pending(char *);
extern int math_random_int_range(int, int);
extern int math_random_int_below(int);
extern void vec_scale_to_length(void *, void *, float);
extern void part_l01_spawn_spark_burst(void *, void *, int, int, int, float, float, float);
extern int PlayMobySound(int, int, char *);
extern char *moby_l00_spawn_child(char *, int, int);
extern void part_explode_object_into_pieces(char *, void *, void *, void *, int, int, int, int, int, int, int);
extern void DeleteMoby(char *);
extern void vec_local_offset_to_world(char *, void *, float, float, float);
extern void SpawnExplosionEffects(void *, void *, void *, float, float, int, int, int, float, float,
                          float, float, int, float, int, int, int, int, int);

/* Paired absolute views of the same small-data floats. */
extern float D_L03_001B0AE0_1[] MACRO_ADDR;
extern float D_L03_001B0AE8_1[] MACRO_ADDR;
extern float D_L03_001B0B30_1[] MACRO_ADDR;
extern float g_floater_sway_range_a __attribute__((sda));
extern float g_floater_sway_range_b __attribute__((sda));
extern float g_floater_tilt_amount_x __attribute__((sda));
extern float g_floater_tilt_amount_y __attribute__((sda));
extern float g_floater_matrix_scale __attribute__((sda));
extern float g_floater_local_offset __attribute__((sda));
extern char D_L03_001B0B10_GP[] SDATA(D_L03_001B0B10);
extern char D_L03_001B0B08_GP[] SDATA(D_L03_001B0B08);
extern char D_L03_001B0B00_GP[] SDATA(D_L03_001B0B00);
extern char g_effect_descriptor_default[] __attribute__((sda));
extern int g_floater_effect_arg __attribute__((sda));

/* Updates a floating object that sways in the air, drifts toward something that touches it, then flies off, plays an effect and disappears. */
void swaying_floater_update(Moby *obj)
{
    float tmp_vec[4] __attribute__((aligned(16)));
    float angles[4] __attribute__((aligned(16)));
    char matrix[0x30] __attribute__((aligned(16)));
    char *vars = obj->pvars;
    float angle;
    int state_id;

    state_id = obj->state;
    switch (state_id) {
    case 0:
        qcopy(vars, obj->position);
        *(int *)&obj->anim_speed = 0;
        obj->seq = 0;
        *(int *)&obj->anim_time = 0;
        obj->next_seq = 1;
        *(float *)(vars + 0x10) = math_random_angle();
        *(float *)(vars + 0x14) = math_random_angle();
        *(float *)(vars + 0x18) =
            math_random_signed_float_range(g_floater_sway_range_a, D_L03_001B0AE0_1[1]) * 0.0002908882452175021f;
        *(float *)(vars + 0x1C) =
            math_random_signed_float_range(g_floater_sway_range_b, D_L03_001B0AE8_1[1]) * 0.0002908882452175021f;
        *(float *)(vars + 0x3C) = 0.10471977f;
        *(float *)(vars + 0x38) = 0.0017453294713050127f;
        moby_set_state(obj, 1, -1);
        break;

    case 1:
        if (!obj->in_view)
            break;
        *(float *)(vars + 0x10) = FastAddRotations(*(float *)(vars + 0x10), *(float *)(vars + 0x18));
        *(float *)(vars + 0x14) = FastAddRotations(*(float *)(vars + 0x14), *(float *)(vars + 0x1C));
        obj->rot[0] = g_floater_tilt_amount_x * FastSin(*(float *)(vars + 0x10));
        obj->rot[1] = g_floater_tilt_amount_y * FastSin(*(float *)(vars + 0x14));
        *(VecQuad *)angles = 0;
        angles[0] = *(float *)(vars + 0x10);
        angles[2] = *(float *)(vars + 0x14);
        *(VecQuad *)tmp_vec = *(VecQuad *)angles;
        euler_rotation_basis(matrix, tmp_vec);
        FastVecScale(obj->position, matrix + 0x10, g_floater_matrix_scale);
        FastVecAdd(obj->position, obj->position, vars);
        if (!*(int *)(vars + 0x30)) {
            char *hit = moby_get_hit(obj, 0x4010000, 0);
            if (hit) {
                qcopy(vars + 0x20, hit + 0x10);
                moby_set_state(obj, 2, -1);
            }
        }
        if (vec_distance_squared_xy(obj->position, g_hero.motion.pos) < 200.0f) {
            char *hero = ((char *)&g_hero + 0x80) - 0x80;
            angle = FastAddRotations(fast_arc_tan(*(float *)(hero + 0x80) - obj->position[0],
                                            *(float *)(hero + 0x84) - obj->position[1]),
                              1.5707964f);
            math_approach_target_with_direction_mode(&obj->rot[2], vars + 0x34, 0, angle, *(float *)(vars + 0x38),
                          *(float *)(vars + 0x38), *(float *)(vars + 0x3C));
            angle = fast_arc_tan(vec_distance_xy(g_hero.motion.pos, obj->position),
                              obj->position[2] - *(float *)(hero + 0x88)) * 0.63661975f;
            if (angle > 1.0f)
                angle = 1.0f;
            else if (angle < 0.0f)
                angle = 0.0f;
            obj->anim_time = 1.0f - angle;
            update_moby_animation_state(obj);
        }
        break;

    case 2:
        if (flag_set_first_pending(obj)) {
            obj->state_time = math_random_int_range(20, 30);
            obj->rot[0] *= 4.0f;
            obj->rot[1] *= 4.0f;
            vec_scale_to_length(vars + 0x20, vars + 0x20, 1.0f / 6.0f);
        }
        *(VecQuad *)tmp_vec = 0;
        tmp_vec[2] = 1.0f / 15.0f;
        if (!math_random_int_below(2))
            part_l01_spawn_spark_burst(obj->position, tmp_vec, 1, 0x40202020, 1, 0.0066666672937572f, 0.9f, 1.02f);
        obj->rot[2] = FastAddRotations(obj->rot[2], 0.20943954586982727f);
        FastVecAdd(obj->position, obj->position, vars + 0x20);
        {
            int timer = obj->state_time;

            state_id = timer - 1;
            obj->state_time = state_id;
            if (!timer)
                moby_set_state(obj, 3, -1);
        }
        break;

    case 3: {
        char *effect;

        PlayMobySound(0, 0, obj);
        effect = moby_l00_spawn_child(obj, 0x113D, obj->update_dist);
        if (effect) {
            part_explode_object_into_pieces(effect, D_L03_001B0B10_GP, D_L03_001B0B08_GP, D_L03_001B0B00_GP, 65535, 1,
                              g_floater_effect_arg, 6, 65535, 255, 0);
            DeleteMoby(effect);
        }
        vec_local_offset_to_world(obj, tmp_vec, g_floater_local_offset, D_L03_001B0B30_1[1], D_L03_001B0B30_1[2]);
        SpawnExplosionEffects(obj, g_effect_descriptor_default, tmp_vec, 0.0f, 0.0f, 10, 5, 15, 0.0f, 0.0f, 9.0f,
                      obj->scale * 30.0f, -1, 0.0f, 0, 0, -1, 0, 0x810001);
        DeleteMoby(obj);
        break;
    }
    }
}
