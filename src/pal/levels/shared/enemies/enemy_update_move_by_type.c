#include "names.h"
/* func_PAL_L18_003FAD60, the PAL copy of func_L18_003F6CA8: the same C, where rename func_L01_00321178 becomes func_PAL_L01_00323068; rename func_002B5278 becomes func_PAL_002B5E30; rename func_002B5258 becomes func_PAL_002B5E10; rename func_002B4FF0 becomes func_PAL_002B5BA8. */
/* func_PAL_L18_003FAD60 from L18_002C4000.c: dispatches on the object's byte at +0x42.
 * Its own unit: the velocity snapshot needs -frac2-qcopy -frac2-qcopy-barrier, and the
 * selector switch's jump table is this unit's only .rodata.
 */
#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct EnemyVars {
    /* 0x00 */ u8 pad_00[0x100];
    /* 0x100 */ f32 unk_100;
    /* 0x104 */ u8 pad_104[0x10];
    /* 0x114 */ f32 accel;
    /* 0x118 */ f32 brake;
    /* 0x11C */ f32 max_speed;
    /* 0x120 */ u8 pad_120[0xC];
    /* 0x12C */ f32 unk_12C;
    /* 0x130 */ u8 pad_130[0x8];
    /* 0x138 */ s32 unk_138;
    /* 0x13C */ u8 pad_13C[0x34];
    /* 0x170 */ f32 unk_170[4];
    /* 0x180 */ s32 unk_180;
    /* 0x184 */ s32 unk_184;
    /* 0x188 */ u8 pad_188[0x8];
    /* 0x190 */ f32 unk_190;
    /* 0x194 */ u32 unk_194;
    /* 0x198 */ u8 pad_198[0x10];
    /* 0x1A8 */ f32 unk_1A8;
    /* 0x1AC */ u8 pad_1AC[0x16];
    /* 0x1C2 */ s16 unk_1C2;
    /* 0x1C4 */ u8 pad_1C4[0x6C];
    /* 0x230 */ f32 target[4];
    /* 0x240 */ u8 pad_240[0xC];
    /* 0x24C */ f32 unk_24C;
    /* 0x250 */ u8 pad_250[0x14];
    /* 0x264 */ f32 unk_264;
    /* 0x268 */ f32 unk_268;
    /* 0x26C */ u8 pad_26C[0x8];
    /* 0x274 */ f32 unk_274;
    /* 0x278 */ u8 pad_278[0x18];
    /* 0x290 */ s16 unk_290;
    /* 0x292 */ u8 pad_292[0x2];
    /* 0x294 */ s16 unk_294;
    /* 0x296 */ u8 pad_296[0x10];
    /* 0x2A6 */ s16 unk_2A6;
} EnemyVars;

typedef int Vector128 __attribute__((mode(TI)));

extern float moby_get_anim_value(char *);
extern int hero_set_control_motion_and_step(char *, void *);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern float fast_arc_tan(float, float);
extern float math_approach_target_with_direction_mode(float *, float *, int, float, float, float, float);
extern void FastVecScale(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern int moby_l01_turn_toward_target_pal(char *, char *);
extern int moby_step_at_own_position_factor_pal(unsigned char *, float);
extern int moby_step_at_own_position_pal(char *);
extern int moby_turn_toward_target_and_step_pal(char *, float *, float);
extern void moby_set_state(unsigned char *, int, int);
extern float func_L00_002EE290(void *);
extern void reflect_vector(void *, void *, void *);
extern Vector128 g_normalize_scratch_vec;

/* Moves an enemy for one frame by what its current animation is doing: walking, turning, jumping or flying (PAL: 50 Hz timings). */
void enemy_update_move_by_type_pal(Moby *object)
{
    Vector128 local[1];
    EnemyVars *state = object->pvars;
    int mode;
    float scale, heading;

    state->unk_138 &= ~2;
    mode = object->seq;
    if (mode == -1) mode = object->next_seq;
    switch (mode) {
    case 0: case 1: case 2: case 3: case 6: case 7: case 8: case 10:
        if (object->state == 16 && object->seq == 2) {
            float phase = moby_get_anim_value(object);
            if (phase > 4.0f && phase < 22.0f) {
                hero_set_control_motion_and_step(object, (char *)state + 0x1a0);
                state->unk_1A8 -= state->unk_12C;
                return;
            }
            if (!(object->anim_speed == -1.0f && phase <= 4.0f)) return;
            moby_step_at_own_position_pal(object);
            return;
        }
        if (object->state == 14) {
            float *rotation;
            if (object->unk_BC == 0) return;
            FastVecSub(local, state->target, object->position);
            rotation = &object->rot[2];
            vec_scale_to_length(local, local, state->unk_274 * 0.020000001f);
            heading = fast_arc_tan(state->target[0] - object->position[0],
                                    state->target[1] - object->position[1]);
            math_approach_target_with_direction_mode(rotation, (float *)((char *)state + 0x1b4), 0, heading, state->accel,
                          state->brake, state->max_speed);
            hero_set_control_motion_and_step(object, local);
            return;
        }
        if (object->state == 9) return;
        if (state->unk_290 != 0) moby_step_at_own_position_factor_pal((unsigned char *)object, state->unk_264);
        else moby_step_at_own_position_pal(object);
        return;
    case 5: {
        float phase = moby_get_anim_value(object);
        if (phase > 10.0f && phase < 17.0f && (state->unk_194 & 15) == 0 &&
            state->unk_180 == 0 && state->unk_1C2 == 0) {
            FastVecScale(local, object->rot_rows, 10.0f);
            FastVecAdd(local, object->position, local);
            moby_l01_turn_toward_target_pal(object, (char *)local);
            if (!(state->unk_190 <= object->position[2])) return;
            if (state->unk_1A8 > 0.004f) state->unk_1A8 = 0.004f;
            return;
        }
        if (state->unk_290 != 0) moby_step_at_own_position_factor_pal((unsigned char *)object, state->unk_264);
        else moby_step_at_own_position_pal(object);
        return;
    }
    case 4:
        moby_turn_toward_target_and_step_pal(object, state->target, state->unk_24C);
        if (object->position[2] >= state->unk_190 && state->unk_1A8 > 0.004f)
            state->unk_1A8 = 0.004f;
        if ((unsigned int)(object->state - 11) > 1) return;
        if (state->unk_180 < 16) return;
        if (state->unk_1A8 < 0.001f && state->unk_184 == 0)
            moby_set_state((unsigned char *)object, 16, -1);
        return;
    case 9: {
        char *velocity;
        char *position;
        if (object->state == 2) return;
        scale = state->unk_100;
        local[0] = *(Vector128 *)((char *)state + 0x1A0);
        if (state->unk_2A6 == 0) {
            state->unk_138 |= 2;
            state->unk_100 = (scale * object->scale) / state->unk_268;
        } else {
            state->unk_100 = (scale * object->scale) / state->unk_268;
        }
        velocity = (char *)state + 0x1a0;
        hero_set_control_motion_and_step(object, velocity);
        state->unk_100 = scale;
        if (func_L00_002EE290((char *)state + 0x170) > 0.0f && state->unk_184 == 0) {
            (state->unk_294)++;
            position = object->position;
            FastVecAdd(position, position, state->unk_170);
            reflect_vector(velocity, local, &g_normalize_scratch_vec);
            FastVecScale(velocity, velocity, 0.8f);
            FastVecAdd(position, position, velocity);
        }
        state->unk_1A8 -= state->unk_12C;
        return;
    }
    case 13:
        if (object->state != 15) return;
        state->unk_1A8 -= state->unk_12C;
        hero_set_control_motion_and_step(object, (char *)state + 0x1a0);
        return;
    }
}
