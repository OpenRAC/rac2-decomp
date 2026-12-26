#include "names.h"
/* func_PAL_L11_00458020, the PAL copy of func_L11_00452450: the same C, where 0.0055555557f
   becomes 0.008f; 0.004444444552063942f becomes 0.0064000003f; 0.13333334028720856f becomes
   0.16000001f; 0.0011635529808700085f becomes 0.0016755164f; 0.10471977293491364f becomes
   0.12566373f; func_L11_00452DF8 becomes func_PAL_L11_004589C8; func_002B0ED8 becomes
   func_PAL_002B1A50; 0.8377582f becomes 1.0053098f. */
#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct JobaTurretEnemyVars {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ void *unk_18;
    /* 0x1C */ u8 pad_1C[0x4];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 pad_24[0x4];
    /* 0x28 */ u8 unk_28;
    /* 0x29 */ u8 pad_29[0x5];
    /* 0x2E */ u8 unk_2E;
    /* 0x2F */ u8 pad_2F[0x19];
    /* 0x48 */ u8 unk_48;
    /* 0x49 */ u8 pad_49[0x1];
    /* 0x4A */ u8 unk_4A;
    /* 0x4B */ u8 pad_4B[0x15];
    /* 0x60 */ u8 unk_60;
    /* 0x61 */ u8 pad_61[0x1F];
    /* 0x80 */ f32 unk_80;
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ u8 pad_88[0x4];
    /* 0x8C */ f32 unk_8C;
    /* 0x90 */ u8 pad_90[0x8];
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ u8 pad_9C[0x44];
    /* 0xE0 */ s32 unk_E0;
    /* 0xE4 */ f32 unk_E4;
    /* 0xE8 */ u8 pad_E8[0x18];
    /* 0x100 */ f32 unk_100;
    /* 0x104 */ f32 unk_104;
    /* 0x108 */ f32 unk_108;
    /* 0x10C */ f32 unk_10C;
    /* 0x110 */ f32 unk_110;
    /* 0x114 */ u8 pad_114[0x18];
    /* 0x12C */ f32 unk_12C;
    /* 0x130 */ f32 unk_130;
    /* 0x134 */ f32 unk_134;
    /* 0x138 */ u8 pad_138[0xE8];
    /* 0x220 */ s32 unk_220;
    /* 0x224 */ u8 pad_224[0x6C];
    /* 0x290 */ f32 unk_290;
    /* 0x294 */ u8 pad_294[0x4];
    /* 0x298 */ s32 unk_298;
    /* 0x29C */ u8 pad_29C[0x28];
    /* 0x2C4 */ s32 unk_2C4;
    /* 0x2C8 */ f32 unk_2C8;
    /* 0x2CC */ s32 unk_2CC;
    /* 0x2D0 */ s16 unk_2D0;
    /* 0x2D2 */ u8 pad_2D2[0x6];
    /* 0x2D8 */ s16 unk_2D8;
} JobaTurretEnemyVars;

extern float math_random_float_range(float, float);
extern s32 math_random_int_below(s32);
extern void FastVecAdd(void *, void *, void *);

typedef Moby JobObject;



extern s32 FloatToInt(float);
extern float fast_vec_dist(void *, void *);
extern void moby_update_ground_check(void *);
extern void *moby_get_hit(void *, s32, s32);
extern s32 moby_apply_damage_to_object_pal(void *, void *, s32);
extern void matrix_from_basis_rows(void *, void *);
extern void gravity_get_up_direction(void *, void *, s32);
extern s32 arena_is_point_in_inner_zone(s32, void *);
extern void moby_set_state(void *, s32, s32);
extern char g_camera_l11_position[];
extern s32 g_enemy_ai_frozen;

extern void moby_set_controller_speed_limits(char *, float, float, float, float);
extern void flamethrower_robot_deactivate_pal(void *);
extern void moby_transform_joint_point(void *, int, void *);
extern void vec_clear_128(void *);
extern void transform_vector(void *, void *, void *);
extern s32 weapon_select_aim_target(void *, s32, s32, s32, float, float);

/* Per-frame update of an L11 object: on its first frame it seeds its state block (a random-sign
   turn rate of 15 to 40 degrees, the 0.5/0.4 constant set) and runs its setup; then it sets the
   proximity flag, rebuilds the frame at state + 0x290 and, from stage 3 on, runs its hit, death
   and tracking checks. */
void turret_enemy_update_b_pal(Moby *object)
{
    JobaTurretEnemyVars *state = object->pvars;
    char *aim;
    char *hit;
    Moby *source;
    float matrix[16];
    float turn_rate;
    s16 kind;

    if (object->state == 0) {
        state->unk_18 = &state->unk_100;
        turn_rate = math_random_float_range(15.0f, 40.0f) * 0.017453294f;
        if (math_random_int_below(2) != 0)
            turn_rate = -turn_rate;
        state->unk_2C8 = turn_rate;
        if (math_random_int_below(2) == 1)
            object->flags |= MOBY_MIRRORED;
        state->unk_48 = FloatToInt(15.0f);
        state->unk_4A = FloatToInt(12.0f);
        state->unk_60 = 0xB;
        state->unk_98 = 4;
        state->unk_100 = 0.8f;
        state->unk_104 = state->unk_84 = state->unk_80 = 0.5f;
        state->unk_10C = state->unk_108 = state->unk_8C = 0.4f;
        state->unk_110 = 1.5707965f;
        state->unk_130 = 0.52359885f;
        state->unk_12C = 0.008f;
        state->unk_134 = 2.8f;
        moby_set_controller_speed_limits(object, 0.0064000003f, 0.16000001f,
                      0.0016755164f, 0.12566373f);
        state->unk_28 = 3;
        flamethrower_robot_deactivate_pal(object);
    }
    if (state->unk_2D8 == 0 && object->state != 0xC && g_enemy_ai_frozen == 0) {
        object->flags |= MOBY_HAS_SHADOW;
        if (object->in_view != 0 && fast_vec_dist(object->position, g_camera_l11_position) < 24.0f) {
            moby_update_ground_check(object);
            object->shadow_range = 0x16;
        }
    } else {
        object->flags &= ~MOBY_HAS_SHADOW;
    }
    aim = &state->unk_290;
    moby_transform_joint_to_world(object, 1, (char *)state + 0x270);
    moby_transform_joint_to_world(object, 2, (char *)state + 0x280);
    moby_transform_joint_point(object, 3, matrix);
    vec_clear_128(aim);
    state->unk_298 = 0;
    state->unk_290 = 0.25f;
    transform_vector(aim, aim, matrix);
    FastVecAdd(aim, aim, matrix + 12);
    if (object->state >= 3) {
        hit = (char *)moby_get_hit(object, 0x10000, 1);
        if (hit != 0) {
            source = *(char **)(hit + 0x20);
            if (source != 0 && object->in_view == 0) {
                kind = source->oclass;
                if (kind == 0xA03 || kind == 0xB89)
                    *(s32 *)(hit + 0x2C) = 0;
            }
        }
        if (moby_apply_damage_to_object_pal(object, (char *)state + 0x50, 0) == 5) {
            state->unk_E0 = 0;
            state->unk_E4 = 1.0053098f;
        }
        if (state->unk_2D8 != 0) {
            char *pos;
            matrix_from_basis_rows((char *)state + 0x230, object->rot_rows);
            pos = object->position;
            gravity_get_up_direction(pos, (char *)state + 0x260, 0);
            if (arena_is_point_in_inner_zone((s32)object->parent, pos) == 0) {
                state->unk_20 = 0;
                moby_set_state(object, 0xC, 4);
            }
        }
        if (object->state >= 2 && state->unk_2E == 2)
            flamethrower_robot_deactivate_pal(object);
        state->unk_2D0 = weapon_select_aim_target(object, state->unk_2CC, 0, 0, 100.0f, 100.0f);
        state->unk_2C4 = state->unk_220;
    }
}
