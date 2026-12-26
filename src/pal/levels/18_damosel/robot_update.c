#include "common.h"
#include "structs/impact.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/render.h"
#include "game/hero.h"
#include "game/math.h"

#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "pvars/damosel_robot.h"

/* The private data of the object, as far as this file uses it. */
typedef struct OldRobot {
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
} OldRobot;

extern void func_3F7CD8(s32);
extern void func_3F7EF8(s32);
extern void robot_update_behavior_pal(s32);
extern void enemy_update_movement_pal(s32);
extern void enemy_update_body_parts_pal(s32);
extern u8 *g_orbiting_effect_type_table;

/* Per-frame update of a small flying robot enemy: sets it up on the first frame, then runs its movement, attack and hit checks. (PAL version) */
void robot_l18_update_pal(Moby *moby)
{
    u8 mode = moby->state;

    if (mode == 0) {
        func_3F7CD8(moby);
        return;
    }
    if (mode == 1)
        return;
    func_3F7EF8(moby);
    robot_update_behavior_pal(moby);
    enemy_update_movement_pal(moby);
    enemy_update_body_parts_pal(moby);
}

extern u16 g_two_step_trigger_flag;
extern u8 g_map_overlay_flag[] __attribute__((sda));
extern u8 g_item_enabled_flags[] MACRO_ADDR;

/* Sets up the robot enemy: its speeds, turning and bounce values, a random spin direction and its starting behaviour. (PAL version) */
void robot_init_pal(Moby *object) {
    DamoselRobotVars *state = object->pvars;
    float rate, spin;

    ((u8 *)state)[0x70] = 9;
    state->reaction.behavior = 4;
    state->reaction.radius = 0.8f;
    state->reaction.height = 0.9f;
    state->reaction.bounce = 0.4f;
    if (state->info.max_health == 0) {
        state->info.max_health = 16;
        state->info.health = 16;
    }
    ((u8 *)state)[0x28] = 3;
    state->move.arrive_distance = 0.25f;
    state->move.radius = 0.8f;
    state->move.gravity = 0.008f;
    state->move.clearance = 0.5f;
    state->move.max_step_up = 0.5f;
    state->move.max_step_down = 2.0f;
    state->move.max_slope = 1.5707964897155762f;
    moby_set_controller_speed_limits(object, 0.0048f, 0.120000005f,
                  0.005026549f, 0.25132746f);
    state->move.body_turns[0] = &state->first_turn;
    state->move.body_turns[1] = &state->second_turn;
    rate = math_random_float_range(5.0f, 20.0f);
    if (math_random_int_below(2) != 0)
        spin = rate * -0.01745329424738884f;
    else
        spin = rate * 0.01745329424738884f;
    state->turn_speed = spin;
    state->move.area_path = state->area_path;
    if (state->route_path != -1)
        state->route_node_count = path_build_route_nodes(object,
            state->route_path, state->route_nodes, 0x20);
    state->patrols_backwards = math_random_int_below(2);
    state->attack_range = math_random_float_range(5.0f, 7.0f);
    object->parts_left |= 1 << math_random_int_below(6);
    switch (state->start_mode) {
    case 1:
        protopet_reset_to_start_anim(object);
        break;
    case 2:
        moby_set_state(object, 2, 1);
        break;
    }
}


extern int moby_apply_damage_to_object_pal(char *, char *, int);
extern void SetDeathBits_pal(char *, int, int);
extern int coll_sweep_from_object(char *, void *, float, float, float, int, int, int, int);
extern char g_robot_draw_callback[];

/* Handles hits on the robot enemy: damages or ignores the thing it touched, destroys it if it falls too low, and draws its shadow. (PAL version) */
void robot_handle_hits_pal(Moby *moby)
{
    OldRobot *vars = moby->pvars;
    Impact *hit = moby_get_hit(moby, 0x10000, 1);
    int old_state;
    float position[4] __attribute__((aligned(16)));
    float temp[4] __attribute__((aligned(16)));
    float zero[4] __attribute__((aligned(16)));
    if (hit && hit->source) {
        int class_id = *(short *)(*(char **)(&hit->source) + 0xAA);
        if (class_id == MOBY_CLASS_PROTOPET) {
            if (moby->in_view) hit->damage = 4.0f;
            else hit->damage = 0;
        } else if (class_id == MOBY_CLASS_EXTERMIBOT_LEGS || class_id == 0xF9E) hit->damage = 0;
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
    *(VecQuad *)zero = 0;
    zero[2] = vars->unk_114 + vars->unk_110;
    *(VecQuad *)temp = *(VecQuad *)zero;
    FastVecAdd(position, moby->position, temp);
    coll_sweep_from_object(moby, position, vars->unk_110 + 0.2f, 10.0f, 1.0f, 0x4000000, 0, 1, 0);
    if (moby->state >= 2) gfx_add_draw_callback_third(g_robot_draw_callback, moby);
}
