#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct YeedilHomingShotVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10[4];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ u8 pad_24[0x4];
    /* 0x28 */ f32 speed;
    /* 0x2C */ u8 pad_2C[0x4];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
} YeedilHomingShotVars;

/* func_L20_0044AE58: mode 0 steers the velocity (0xF0..0xF8), moves by an interpolated
 * step with a contact test and emits particles; mode 1 calls func_002A8C28 and
 * func_0032C700 at the position and removes the object (func_0029F338).  Every other
 * mode, mode 0 included, ends with the common callback.
 * Built -G8: the body reaches level data through $gp.
 *
 * The position is the expression arg0 + 0x10 at its later uses, not a variable: gcse's
 * PRE then keeps a copy of the first computation for them (retail's $s1 and $s4).
 * The contact vector is an array, so its address is a constant that reload
 * rematerialises at every use (addiu ...,$sp,0x20), and it takes the first stack slot. */

extern int g_hero_vehicle_mode;

extern int g_hit_l20_result NOT_SDA;

extern float g_homing_shot_radius __attribute__((sda));

extern int g_homing_shot_trail_param __attribute__((sda));

extern void DeleteMoby(void *object);

extern float FastAddRotations(float, float);

extern void lerp_vector(float *out, char *a, char *b, float k);

extern float ApproachValue(float *p, float v, float w);

extern void FastVecAdd(void *, void *, void *);

extern int coll_test_point(void *, int, void *, float);

extern void moby_set_state(char *object, int a1, int a2);

extern void FastVecScale(void *dst, void *src, float value);

extern void vec_clear_128(void *target);

extern float math_random_float_range(float lo, float hi);

extern void *part_spawn_gravity_fade(void *, void *, float, float, float, int, int, int, int, int,
                           int);

extern int coll_sweep_from_object(char *, char *, int, int, float, float, float, int, int);

extern char *SpawnExplosion(void *a0, int a1, int a2, int a3, int a4, int a5, int a6,
                          int a7, float f12, float f13, int s1, int s2, int s3,
                          int s4);

extern void gfx_add_draw_callback_third(void (*)(void *), void *);

extern void part_spawn_two_glow_effects(void *);

/* Update handler for moby class 4855, a homing shot: it steers and moves each frame, leaves a particle trail, and explodes when it hits something. */
void homing_l20_shot_update(Moby *moby) {
    YeedilHomingShotVars *state = moby->pvars;
    float new_pos[4] __attribute__((aligned(16)));
    float step[4] __attribute__((aligned(16)));
    float spark_velocity[4] __attribute__((aligned(16)));
    float spark_scratch[4] __attribute__((aligned(16)));
    u8 mode;

    if (g_hero_vehicle_mode == 2) {
        DeleteMoby(moby);
        return;
    }
    mode = moby->state;
    switch (mode) {
    case 0: {
        char *base;
        float speed = state->speed;
        float start_size;
        float end_size;

        base = moby->position;
        moby->rot[0] =
            FastAddRotations(moby->rot[0], speed * 0.7f);
        moby->rot[1] = FastAddRotations(
            moby->rot[1], state->speed * 0.5f);
        moby->rot[2] = FastAddRotations(
            moby->rot[2], state->speed);
        lerp_vector(step, state, state->unk_10,
                      state->unk_30);
        ApproachValue(&state->unk_30, 1.0f, state->unk_34);
        FastVecAdd(new_pos, base, step);
        if (coll_test_point(new_pos, 0, moby, g_homing_shot_radius) != 0) {
            int id = g_hit_l20_result;

            if (id != 0 && id != (int)moby->parent) {
                moby_set_state(moby, 1, -1);
                break;
            }
        }
        qcopy(moby->position, new_pos);
        FastVecScale(spark_velocity, state, -0.5f);
        vec_clear_128(spark_scratch);
        start_size = math_random_float_range(2.5f, 3.0f) * 210000.0f;
        end_size = math_random_float_range(0.2f, 0.4f) * 210000.0f;
        part_spawn_gravity_fade(moby->position, spark_velocity, start_size, end_size, 0.0f, 0xF,
                      g_homing_shot_trail_param, 3, 0x50, 0, 0);
    } break;
    case 1: {
        char *base;
        base = moby->position;
        coll_sweep_from_object(moby, base, 0x10001, 0, 3.0f, state->unk_20,
                      1.0f, 1, 0);
        SpawnExplosion(base, 1, 0xA, 0xA, 0xA, 0xA, 0xA, 0, 2.0f, 20.0f, mode,
                      mode, 0, 0);
        DeleteMoby(moby);
        return;
    }
    }
    gfx_add_draw_callback_third(&part_spawn_two_glow_effects, moby);
}
