#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct DamoselRobotVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ u8 pad_26[0x6A];
    /* 0x90 */ f32 unk_90;
    /* 0x94 */ f32 unk_94;
    /* 0x98 */ u8 pad_98[0x4];
    /* 0x9C */ f32 unk_9C;
    /* 0xA0 */ u8 pad_A0[0x8];
    /* 0xA8 */ s32 unk_A8;
    /* 0xAC */ u8 pad_AC[0x64];
    /* 0x110 */ f32 unk_110;
    /* 0x114 */ f32 unk_114;
    /* 0x118 */ f32 unk_118;
    /* 0x11C */ f32 unk_11C;
    /* 0x120 */ f32 unk_120;
    /* 0x124 */ u8 pad_124[0x18];
    /* 0x13C */ f32 unk_13C;
    /* 0x140 */ u8 pad_140[0x4];
    /* 0x144 */ f32 unk_144;
    /* 0x148 */ u8 pad_148[0x4];
    /* 0x14C */ s32 unk_14C;
    /* 0x150 */ u8 pad_150[0x8];
    /* 0x158 */ void *unk_158;
    /* 0x15C */ void *unk_15C;
    /* 0x160 */ u8 pad_160[0x5B8];
    /* 0x718 */ s32 unk_718;
    /* 0x71C */ s32 unk_71C;
    /* 0x720 */ f32 turn_speed;
    /* 0x724 */ u8 pad_724[0x8];
    /* 0x72C */ f32 unk_72C;
    /* 0x730 */ s32 unk_730;
    /* 0x734 */ u8 pad_734[0x30];
    /* 0x764 */ s16 unk_764;
    /* 0x766 */ u8 pad_766[0x6];
    /* 0x76C */ s16 unk_76C;
} DamoselRobotVars;

extern void func_3F7CD8(s32);
extern void func_3F7EF8(s32);
extern void func_3F80A0(s32);
extern void func_3F8A98(s32);
extern void func_3F8C08(s32);
extern s32 func_001163B0(void);
extern s32 FloatToInt(float);
extern u8 *g_orbiting_effect_type_table;

/* Per-frame update of a small flying robot enemy: sets it up on the first frame, then runs its movement, attack and hit checks. (PAL version) */
void robot_l18_update_pal(s32 moby)
{
    u8 mode = *(u8 *)(moby + 0x20);

    if (mode == 0) {
        func_3F7CD8(moby);
        return;
    }
    if (mode == 1)
        return;
    func_3F7EF8(moby);
    func_3F80A0(moby);
    func_3F8A98(moby);
    func_3F8C08(moby);
}

extern u16 g_two_step_trigger_flag;
extern u8 g_map_overlay_flag[] __attribute__((sda));
extern u8 g_item_enabled_flags[] MACRO_ADDR;
extern void moby_set_controller_speed_limits(u8 *, float, float, float, float);
extern float math_random_float_range(float, float);
extern int math_random_int_below(int);
extern int path_build_route_nodes(u8 *, int, u8 *, int);
extern void protopet_reset_to_start_anim(u8 *);
extern void moby_set_state(u8 *, int, int);

/* Sets up the robot enemy: its speeds, turning and bounce values, a random spin direction and its starting behaviour. (PAL version) */
void robot_init_pal(Moby *object) {
    DamoselRobotVars *state = object->pvars;
    float rate, spin;

    ((u8 *)state)[0x70] = 9;
    state->unk_A8 = 4;
    state->unk_90 = 0.8f;
    state->unk_94 = 0.9f;
    state->unk_9C = 0.4f;
    if (state->unk_24 == 0) {
        state->unk_24 = 16;
        state->unk_20 = 16;
    }
    ((u8 *)state)[0x28] = 3;
    state->unk_144 = 0.25f;
    state->unk_110 = 0.8f;
    state->unk_13C = 0.008f;
    state->unk_114 = 0.5f;
    state->unk_118 = 0.5f;
    state->unk_11C = 2.0f;
    state->unk_120 = 1.5707964897155762f;
    moby_set_controller_speed_limits(object, 0.0048f, 0.120000005f,
                  0.005026549f, 0.25132746f);
    state->unk_158 = (u8 *)state + 0x680;
    state->unk_15C = (u8 *)state + 0x600;
    rate = math_random_float_range(5.0f, 20.0f);
    if (math_random_int_below(2) != 0)
        spin = rate * -0.01745329424738884f;
    else
        spin = rate * 0.01745329424738884f;
    state->turn_speed = spin;
    state->unk_14C = state->unk_718;
    if (state->unk_71C != -1)
        state->unk_730 = path_build_route_nodes(object,
            state->unk_71C, (u8 *)state + 0x200, 0x20);
    state->unk_76C = math_random_int_below(2);
    state->unk_72C = math_random_float_range(5.0f, 7.0f);
    object->parts_left |= 1 << math_random_int_below(6);
    switch (state->unk_764) {
    case 1:
        protopet_reset_to_start_anim(object);
        break;
    case 2:
        moby_set_state(object, 2, 1);
        break;
    }
}


typedef int u128 __attribute__((mode(TI)));
extern char *moby_get_hit(char *, int, int);
extern int moby_apply_damage_to_object_pal(char *, char *, int);
extern void SetDeathBits_pal(char *, int, int);
extern void DeleteMoby(char *);
extern void FastVecAdd(void *, void *, void *);
extern int coll_sweep_from_object(char *, void *, float, float, float, int, int, int, int);
extern void gfx_add_draw_callback_third(void *, char *);
extern char g_robot_draw_callback[];

/* Handles hits on the robot enemy: damages or ignores the thing it touched, destroys it if it falls too low, and draws its shadow. (PAL version) */
void robot_handle_hits_pal(Moby *moby)
{
    DamoselRobotVars *vars = moby->pvars;
    char *hit = moby_get_hit(moby, 0x10000, 1);
    int old_state;
    float position[4] __attribute__((aligned(16)));
    float temp[4] __attribute__((aligned(16)));
    float zero[4] __attribute__((aligned(16)));
    if (hit && *(char **)(hit + 0x20)) {
        int class_id = *(short *)(*(char **)(hit + 0x20) + 0xAA);
        if (class_id == MOBY_CLASS_PROTOPET) {
            if (moby->in_view) *(float *)(hit + 0x2C) = 4.0f;
            else *(float *)(hit + 0x2C) = 0;
        } else if (class_id == MOBY_CLASS_EXTERMIBOT_LEGS || class_id == 0xF9E) *(float *)(hit + 0x2C) = 0;
    }
    old_state = moby->prev_state;
    moby_apply_damage_to_object_pal(moby, (char *)vars + 0x60, 0);
    if (moby->state == 9 &&
        (moby->prev_state == 9 || moby->prev_state == 4 || moby->prev_state == 3))
        moby->prev_state = old_state;
    if (moby->position[2] < 90.0f) {
        SetDeathBits_pal(moby, 0, 3);
        DeleteMoby(moby);
        return;
    }
    *(u128 *)zero = 0;
    zero[2] = vars->unk_114 + vars->unk_110;
    *(u128 *)temp = *(u128 *)zero;
    FastVecAdd(position, moby->position, temp);
    coll_sweep_from_object(moby, position, vars->unk_110 + 0.2f, 10.0f, 1.0f, 0x4000000, 0, 1, 0);
    if (moby->state >= 2) gfx_add_draw_callback_third(g_robot_draw_callback, moby);
}
