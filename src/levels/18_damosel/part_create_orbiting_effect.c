#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "enums/item_id.h"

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

/* The private data of the object, as far as this file uses it. */
typedef struct TwoVars {
    /* 0x00 */ u32 cuboid_index_00;
    /* 0x04 */ u32 cuboid_index_04;
    /* 0x08 */ u32 unk_08;
    /* 0x0C */ u16 unk_0C;
    /* 0x0E */ u16 timer;
} TwoVars;

extern s32 FastDecTimer(s16 *timer);
extern s32 subtitle_request_voice_line(s32 key, s32 selection);
extern s32 IsPointInCuboid(void *point, s32 index);
extern s32 snd_play_from_global_bank(s32 index, s32 value, void *object);
extern void value_set_entry_by_index(s32 first, s32 second);

extern u16 g_two_step_trigger_flag;
extern u8 g_map_overlay_flag[] __attribute__((sda));
extern u8 g_item_enabled_flags[] MACRO_ADDR;
extern u32 g_two_step_trigger_step[] __attribute__((sda));


extern char *moby_get_hit(char *, int, int);
extern int moby_apply_damage_to_object(char *, char *, int);
extern void SetDeathBits(char *, int, int);
extern void DeleteMoby(char *);
extern void FastVecAdd(void *, void *, void *);
extern int coll_sweep_from_object(char *, void *, float, float, float, int, int, int, int);
extern void gfx_add_draw_callback_third(void *, char *);
extern char g_robot_draw_callback[];

extern void func_3F7CD8(s32);
extern void func_3F7EF8(s32);
extern void func_3F80A0(s32);
extern void func_3F8A98(s32);
extern void func_3F8C08(s32);

extern float func_309900(float, float);
extern float func_308EE8(float);
extern float func_308F00(float);
extern float func_3099E8(float, float);
extern float func_308860(float);
extern void func_34B1D0(s32);

extern char *part_alloc(s32);
extern s32 func_001163B0(void);
extern s32 FloatToInt(float);
extern float FastCos(float);
extern float FastSin(float);
extern u8 *g_orbiting_effect_type_table;

/* func_L18_002E68B0 is in the sibling file L18_002E68B0-decider.c (its own profile). */

/* func_L18_003170F8 is in the sibling file L18_002E68B0-movables.c (its own profile). */


/* Fills the record with the requested fields and derived coordinates. */
/* Creates a short-lived effect that circles a point, at a set distance and angle from it. */
char *part_create_orbiting_effect(char *center, float radius, float angle, float angle_step, float scale_a, float scale_b, s16 frame_step,
                         char *owner, s32 type_index, char *flag)
{
    char *record = part_alloc(0x65);
    char *orbit = record + 0x20;

    if (record != 0) {
        *(u8 *)(record + 3) = (flag != 0) ? 0x48 : 0x44;
        *(u8 *)(record + 1) = 0;
        *(u8 *)(record + 2) = g_orbiting_effect_type_table[type_index];
        *(u8 *)(record + 8) = func_001163B0();
        *(u8 *)(record + 9) = FloatToInt(1.0f) + 0x40;
        *(u32 *)(record + 4) = owner;
        *(float *)(record + 0xC) = scale_a * 210000.0f;
        *(u32 *)(orbit + 0) = center;
        *(float *)(orbit + 4) = radius;
        *(float *)(orbit + 8) = angle;
        *(float *)(orbit + 0xC) = angle_step;
        *(u16 *)(orbit + 0x14) = frame_step;
        *(float *)(orbit + 0x10) = scale_b * 210000.0f;
        *(float *)(record + 0x10) = *(float *)(*(char **)(orbit + 0)) +
                                *(float *)(orbit + 4) * FastCos(angle);
        *(float *)(record + 0x18) = *(float *)(*(char **)(orbit + 0) + 8) +
                                *(float *)(orbit + 4) * FastSin(*(float *)(orbit + 8));
        *(float *)(record + 0x14) = *(float *)(*(char **)(orbit + 0) + 4);
    }
    return record;
}

/* Turns the circling effect a little each frame, moves it, and removes it when it has turned far enough. */
void part_update_orbiting_effect(char *effect)
{
    char *record = effect;
    char *orbit = record + 0x20;
    float angle_diff;

    *(u8 *)(record + 8) = *(u8 *)(record + 8) + *(u8 *)(orbit + 0x14);
    *(float *)(orbit + 8) = func_309900(*(float *)(orbit + 8), *(float *)(orbit + 0xC));
    *(float *)(record + 0xC) = *(float *)(record + 0xC) + *(float *)(orbit + 0x10);
    *(float *)(record + 0x10) = *(float *)(*(char **)(record + 0x20)) +
                            *(float *)(orbit + 4) * func_308EE8(*(float *)(orbit + 8));
    *(float *)(record + 0x18) = *(float *)(*(char **)(record + 0x20) + 8) +
                            *(float *)(orbit + 4) * func_308F00(*(float *)(orbit + 8));
    angle_diff = func_3099E8(*(float *)(orbit + 8), *(float *)(*(char **)(record + 0x20) + 0x10));
    if (angle_diff < func_308860(*(float *)(orbit + 0xC) + *(float *)(orbit + 0xC)))
        func_34B1D0(record);
}

/* Watches the hero in two steps, first for one action and then for another, and then triggers an event with a sound. */
void two_step_hero_trigger_update(Moby *moby) {
    TwoVars *vars;
    u32 step;
    u8 state_byte;

    vars = moby->pvars;
    if (moby->state == 0) {
        moby->update_dist = 0xFF;
        vars->timer = 0x28;
        vars->unk_0C = 0;
        moby->state = 1;
    }
    if (g_two_step_trigger_flag != 0)
        goto after;
    if (g_map_overlay_flag[0] != 0) {
        if (FastDecTimer((s16 *)&vars->timer) != 0)
            subtitle_request_voice_line(0xA27, 0x7E);
    }
after:
    state_byte = moby->state;
    if (state_byte != 1)
        goto end;
    step = vars->unk_08;
    switch (step) {
    case 0: {
        u8 *hero = &g_hero.motion;
        if (IsPointInCuboid(hero, vars->cuboid_index_00) != 0) {
            if (*(u32 *)(hero + 0x221C) == 15)
                vars->unk_08 = state_byte;
        }
        break;
    }
    case 1: {
        Hero *hero = &g_hero;
        if ((u32)hero->state.current == 0x3E) {
            vars->unk_08 = 0;
        } else if (IsPointInCuboid(hero->motion.pos, vars->cuboid_index_04) != 0) {
            if (g_item_enabled_flags[ITEM_ARMOR_MAGNETIZER] == 0) {
                g_item_enabled_flags[ITEM_ARMOR_MAGNETIZER] = step;
                snd_play_from_global_bank(1, 0, 0);
                value_set_entry_by_index(0x1233, -1);
                g_two_step_trigger_step[0] = step;
            }
        }
        break;
    }
    }
end:
    return;
}


/* Per-frame update of a small flying robot enemy: sets it up on the first frame, then runs its movement, attack and hit checks. */
void robot_l18_update(Moby *moby)
{
    u8 state_byte = moby->state;

    if (state_byte == 0) {
        func_3F7CD8(moby);
        return;
    }
    if (state_byte == 1)
        return;
    func_3F7EF8(moby);
    func_3F80A0(moby);
    func_3F8A98(moby);
    func_3F8C08(moby);
}

extern void moby_set_controller_speed_limits(u8 *, float, float, float, float);
extern float math_random_float_range(float, float);
extern int math_random_int_below(int);
extern int path_build_route_nodes(u8 *, int, u8 *, int);
extern void protopet_reset_to_start_anim(u8 *);
extern void moby_set_state(u8 *, int, int);

/* Sets up the robot enemy: its speeds, turning and bounce values, a random spin direction and its starting behaviour. */
void robot_init(Moby *object) {
    DamoselRobotVars *vars = object->pvars;
    float turn_degrees, turn_speed;

    ((u8 *)vars)[0x70] = 9;
    vars->unk_A8 = 4;
    vars->unk_90 = 0.8f;
    vars->unk_94 = 0.9f;
    vars->unk_9C = 0.4f;
    if (vars->unk_24 == 0) {
        vars->unk_24 = 16;
        vars->unk_20 = 16;
    }
    ((u8 *)vars)[0x28] = 3;
    vars->unk_144 = 0.25f;
    vars->unk_110 = 0.8f;
    vars->unk_13C = 0.0055555556900799274f;
    vars->unk_114 = 0.5f;
    vars->unk_118 = 0.5f;
    vars->unk_11C = 2.0f;
    vars->unk_120 = 1.5707964897155762f;
    moby_set_controller_speed_limits(object, 0.0033333334140479565f, 0.10000000894069672f,
                  0.0034906589426100254f, 0.20943954586982727f);
    vars->unk_158 = (u8 *)vars + 0x680;
    vars->unk_15C = (u8 *)vars + 0x600;
    turn_degrees = math_random_float_range(5.0f, 20.0f);
    if (math_random_int_below(2) != 0)
        turn_speed = turn_degrees * -0.01745329424738884f;
    else
        turn_speed = turn_degrees * 0.01745329424738884f;
    vars->turn_speed = turn_speed;
    vars->unk_14C = vars->unk_718;
    if (vars->unk_71C != -1)
        vars->unk_730 = path_build_route_nodes(object,
            vars->unk_71C, (u8 *)vars + 0x200, 0x20);
    vars->unk_76C = math_random_int_below(2);
    vars->unk_72C = math_random_float_range(5.0f, 7.0f);
    object->parts_left |= 1 << math_random_int_below(6);
    switch (vars->unk_764) {
    case 1:
        protopet_reset_to_start_anim(object);
        break;
    case 2:
        moby_set_state(object, 2, 1);
        break;
    }
}

/* Handles hits on the robot enemy: damages or ignores the thing it touched, destroys it if it falls too low, and draws its shadow. */
void robot_handle_hits(Moby *moby)
{
    DamoselRobotVars *vars = moby->pvars;
    char *hit_info = moby_get_hit(moby, 0x10000, 1);
    int old_anim;
    float world_pos[4] __attribute__((aligned(16)));
    float offset_temp[4] __attribute__((aligned(16)));
    float offset[4] __attribute__((aligned(16)));
    if (hit_info && *(char **)(hit_info + 0x20)) {
        int hit_class = *(short *)(*(char **)(hit_info + 0x20) + 0xAA);
        if (hit_class == MOBY_CLASS_PROTOPET) {
            if (moby->in_view) *(float *)(hit_info + 0x2C) = 4.0f;
            else *(float *)(hit_info + 0x2C) = 0;
        } else if (hit_class == MOBY_CLASS_EXTERMIBOT_LEGS || hit_class == 0xF9E /* moby class 3998 */) *(float *)(hit_info + 0x2C) = 0;
    }
    old_anim = moby->prev_state;
    moby_apply_damage_to_object(moby, (char *)vars + 0x60, 0);
    if (moby->state == 9 &&
        (moby->prev_state == 9 || moby->prev_state == 4 || moby->prev_state == 3))
        moby->prev_state = old_anim;
    if (moby->position[2] < 90.0f) {
        SetDeathBits(moby, 0, 3);
        DeleteMoby(moby);
        return;
    }
    *(VecQuad *)offset = 0;
    offset[2] = vars->unk_114 + vars->unk_110;
    *(VecQuad *)offset_temp = *(VecQuad *)offset;
    FastVecAdd(world_pos, moby->position, offset_temp);
    coll_sweep_from_object(moby, world_pos, vars->unk_110 + 0.2f, 10.0f, 1.0f, 0x4000000, 0, 1, 0);
    if (moby->state >= 2) gfx_add_draw_callback_third(g_robot_draw_callback, moby);
}
