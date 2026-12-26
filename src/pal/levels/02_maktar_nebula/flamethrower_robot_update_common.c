#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct FlamethrowerRobotPalVars {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ void *unk_18;
    /* 0x1C */ u8 pad_1C[0x64];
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
    /* 0x134 */ u8 pad_134[0xCC];
    /* 0x200 */ s32 unk_200;
    /* 0x204 */ u8 pad_204[0xAC];
    /* 0x2B0 */ f32 unk_2B0;
    /* 0x2B4 */ u8 pad_2B4[0x4];
    /* 0x2B8 */ s32 unk_2B8;
    /* 0x2BC */ u8 pad_2BC[0x18];
    /* 0x2D4 */ s32 unk_2D4;
    /* 0x2D8 */ f32 unk_2D8;
    /* 0x2DC */ u32 unk_2DC;
    /* 0x2E0 */ s16 unk_2E0;
} FlamethrowerRobotPalVars;

extern float math_random_float_range(float, float);
extern void FastVecAdd(void *, void *, void *);
extern int weapon_select_aim_target(void *, u32, float, float, int, int);
extern int FloatToInt(float);
extern int math_random_int_below(int);
extern float fast_vec_dist(void *, void *);
extern void moby_update_ground_check(void *);
extern void moby_transform_joint_point(void *, int, void *);
extern void vec_clear_128(void *);
extern void transform_vector(void *, void *, void *);
extern void *moby_get_hit(void *, int, int);
extern int moby_apply_damage_to_object_pal(void *, void *, int);
extern char g_camera_l02_position[];
extern void flamethrower_robot_knock_out_pal(u8 *);
extern void moby_set_controller_speed_limits(void *, float, float, float, float);
extern u8 g_unlock_flag_c __attribute__((sda));
extern u8 g_message_sequence_flags[];
extern u8 g_message_queue[];
extern u8 g_moby_group_flags[];
extern u16 g_beam_emitter_id;
extern int math_random_int_below(int);
extern float fast_vec_dist(void *, void *);
extern void *moby_get_hit(void *, int, int);
extern int math_random_int_below(int);
extern void vec_clear_128(void *);
extern u8 g_moby_nibble_table[];

/* Sets up the actor and refreshes its three effect tracks. In state 0 it points the sub-object's
   record at +0x100, draws two byte values and a turn rate (15 to 40 degrees, negated half of the
   time) for +0x2D8, may set bit 0x8000 of the halfword at +0x34, fills the sub-object's tuning
   floats and arms it (func_PAL_L02_00410598). In every state it then, when the actor is shown (+0x31)
   and within 24.0 of D_L02_001BA500, starts func_002A93B0, rebuilds the tracks at +0x290, +0x2A0
   and +0x2B0 from the matrix func_0029FC20 returns, and, from state 3 on, clears the carried
   record's word at +0x2C filtering by class, tests func_PAL_002B1A50 against 5 and refreshes the
   +0x2E0 handle. Retail passes the actor to func_002B60B0 (a0 is reloaded before the call), which
   the four-float declaration at the top of the file leaves out: the second name carries the
   five-argument prototype. */
void flamethrower_robot_update_common_pal(Moby *moby) {
    FlamethrowerRobotPalVars *vars = moby->pvars;
    float matrix[16];
    float turn_rate;
    u8 *track;
    u8 *hit;
    Moby *target;
    short target_class;

    if (moby->state == 0) {
        vars->unk_18 = &vars->unk_100;
        ((u8 *)vars)[0x48] = FloatToInt(15.0f);
        ((u8 *)vars)[0x4A] = FloatToInt(12.0f);
        turn_rate = math_random_float_range(15.0f, 40.0f) * 0.01745329424738884f;
        if (math_random_int_below(2) != 0)
            turn_rate = -turn_rate;
        vars->unk_2D8 = turn_rate;
        if (math_random_int_below(2) == 1)
            moby->flags = moby->flags | MOBY_MIRRORED;
        ((u8 *)vars)[0x60] = 8;
        vars->unk_80 = 0.5f;
        vars->unk_84 = 0.5f;
        vars->unk_8C = 0.4f;
        vars->unk_98 = 4;
        vars->unk_100 = 0.8f;
        vars->unk_104 = 0.5f;
        vars->unk_108 = 0.4f;
        vars->unk_10C = 0.4f;
        vars->unk_110 = 1.5707965f;
        vars->unk_130 = 0.52359885f;
        vars->unk_12C = 0.008f;
        moby_set_controller_speed_limits(moby, 0.0064000003f, 0.16000001f,
                        0.0016755164f, 0.12566373f);
        ((u8 *)vars)[0x28] = 3;
        flamethrower_robot_knock_out_pal(moby);
    }
    if (moby->in_view != 0) {
        if (fast_vec_dist(moby->position, g_camera_l02_position) < 24.0f) {
            moby_update_ground_check(moby);
            moby->shadow_range = 0x16;
        }
    }
    moby_transform_joint_to_world(moby, 1, (u8 *)vars + 0x290);
    track = &vars->unk_2B0;
    moby_transform_joint_to_world(moby, 2, (u8 *)vars + 0x2A0);
    moby_transform_joint_point(moby, 3, matrix);
    vec_clear_128(track);
    vars->unk_2B0 = 0.25f;
    vars->unk_2B8 = 0;
    transform_vector(track, track, matrix);
    FastVecAdd(track, track, matrix + 12);
    if (moby->in_view != 0 && moby->state >= 3) {
        hit = moby_get_hit(moby, 0x10000, 1);
        if (hit != 0) {
            target = *(u8 **)(hit + 0x20);
            if (target != 0 && moby->in_view == 0) {
                target_class = target->oclass;
                if (target_class == 0xA03 || target_class == 0xB89)
                    *(int *)(hit + 0x2C) = 0;
            }
        }
        if (moby_apply_damage_to_object_pal(moby, (u8 *)vars + 0x50, 0) == 5) {
            vars->unk_E0 = 0;
            vars->unk_E4 = 1.0053098f;
        }
        if (moby->state >= 2 && ((u8 *)vars)[0x2E] == 2)
            flamethrower_robot_knock_out_pal(moby);
        vars->unk_2E0 = weapon_select_aim_target(moby, vars->unk_2DC, 100.0f, 100.0f, 0, 0);
        vars->unk_2D4 = vars->unk_200;
    }
}

