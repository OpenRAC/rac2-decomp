#include "common.h"
#include "structs/impact.h"
#include "structs/camera.h"
#include "structs/particle.h"
#include "pvars/two.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "enums/item_id.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/text.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "pvars/damosel_robot.h"
#include "game/hero.h"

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


extern u16 g_two_step_trigger_flag;
extern u8 g_map_overlay_flag[] __attribute__((sda));
extern u8 g_item_enabled_flags[] MACRO_ADDR;
extern u32 g_two_step_trigger_step[] __attribute__((sda));

extern int coll_sweep_from_object(char *, void *, float, int, float, float, int, int, int);
extern char g_robot_draw_callback[];

extern void func_3F7CD8(s32);
extern void func_3F7EF8(s32);
extern void robot_update_behavior(s32);
extern void enemy_update_movement(s32);
extern void enemy_update_body_parts(s32);


extern u8 *g_orbiting_effect_type_table;

/* Fills the record with the requested fields and derived coordinates. */
/* Creates a short-lived effect that circles a point, at a set distance and angle from it. */
char *part_create_orbiting_effect(char *center, float radius, float angle, float angle_step, float scale_a, float scale_b, s16 frame_step,
                         char *owner, s32 type_index, char *flag)
{
    Particle *record = part_alloc(0x65);
    PathCameraRun *orbit = record->data;

    if (record != 0) {
        record->blend = (flag != 0) ? 0x48 : 0x44;
        record->shape = 0;
        record->texture = g_orbiting_effect_type_table[type_index];
        record->spin = rand();
        record->draw_range = FloatToInt(1.0f) + 0x40;
        record->color = owner;
        record->size = scale_a * 210000.0f;
        *(u32 *)((char *)orbit + 0) = center;
        orbit->segment_dist = radius;
        orbit->path_length = angle;
        orbit->look_path_length = angle_step;
        orbit->stage = frame_step;
        orbit->dist = scale_b * 210000.0f;
        record->position[0] = *(float *)(*(char **)((char *)orbit + 0)) +
                                orbit->segment_dist * FastCos(angle);
        record->position[2] = *(float *)(*(char **)((char *)orbit + 0) + 8) +
                                orbit->segment_dist * FastSin(orbit->path_length);
        record->position[1] = *(float *)(*(char **)((char *)orbit + 0) + 4);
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
    *(float *)(orbit + 8) = FastAddRotations(*(float *)(orbit + 8), *(float *)(orbit + 0xC));
    *(float *)(record + 0xC) = *(float *)(record + 0xC) + *(float *)(orbit + 0x10);
    *(float *)(record + 0x10) = *(float *)(*(char **)(record + 0x20)) +
                            *(float *)(orbit + 4) * FastCos(*(float *)(orbit + 8));
    *(float *)(record + 0x18) = *(float *)(*(char **)(record + 0x20) + 8) +
                            *(float *)(orbit + 4) * FastSin(*(float *)(orbit + 8));
    angle_diff = FastDiffRots(*(float *)(orbit + 8), *(float *)(*(char **)(record + 0x20) + 0x10));
    if (angle_diff < math_fabs(*(float *)(orbit + 0xC) + *(float *)(orbit + 0xC)))
        part_kill(record);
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
    if (g_two_step_trigger_flag == 0) {
        if (g_map_overlay_flag[0] != 0) {
            if (FastDecTimer((s16 *)&vars->timer) != 0)
                subtitle_request_voice_line(0xA27, 0x7E);
        }
    }
    state_byte = moby->state;
    if (state_byte != 1)
        return;
    step = vars->substate;
    switch (step) {
    case 0: {
        u8 *hero = &g_hero.motion;
        if (IsPointInCuboid(hero, vars->cuboid_index_00) != 0) {
            if (*(u32 *)(hero + 0x221C) == 15)
                vars->substate = state_byte;
        }
        break;
    }
    case 1: {
        Hero *hero = &g_hero;
        if ((u32)hero->state.current == HERO_STATE_GRIND_HURT) {
            vars->substate = 0;
        } else if (IsPointInCuboid(hero->motion.pos, vars->cuboid_index_04) != 0) {
            if (g_item_enabled_flags[ITEM_ARMOR_MAGNETIZER] == 0) {
                g_item_enabled_flags[ITEM_ARMOR_MAGNETIZER] = step;
                snd_play_from_global_bank(1, 0, 0);
                msg_box_show_short_text_id(0x1233, -1);
                g_two_step_trigger_step[0] = step;
            }
        }
        break;
    }
    }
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
    robot_update_behavior(moby);
    enemy_update_movement(moby);
    enemy_update_body_parts(moby);
}


/* Sets up the robot enemy: its speeds, turning and bounce values, a random spin direction and its starting behaviour. */
void robot_init(Moby *object) {
    DamoselRobotVars *vars = object->pvars;
    float turn_degrees, turn_speed;

    ((u8 *)vars)[0x70] = 9;
    vars->reaction.behavior = 4;
    vars->reaction.radius = 0.8f;
    vars->reaction.height = 0.9f;
    vars->reaction.bounce = 0.4f;
    if (vars->info.max_health == 0) {
        vars->info.max_health = 16;
        vars->info.health = 16;
    }
    ((u8 *)vars)[0x28] = 3;
    vars->move.arrive_distance = 0.25f;
    vars->move.radius = 0.8f;
    vars->move.gravity = 0.0055555556900799274f;
    vars->move.clearance = 0.5f;
    vars->move.max_step_up = 0.5f;
    vars->move.max_step_down = 2.0f;
    vars->move.max_slope = 1.5707964897155762f;
    moby_set_controller_speed_limits(object, 0.0033333334140479565f, 0.10000000894069672f,
                  0.0034906589426100254f, 0.20943954586982727f);
    vars->move.body_turns[0] = &vars->first_turn;
    vars->move.body_turns[1] = &vars->second_turn;
    turn_degrees = math_random_float_range(5.0f, 20.0f);
    if (math_random_int_below(2) != 0)
        turn_speed = turn_degrees * -0.01745329424738884f;
    else
        turn_speed = turn_degrees * 0.01745329424738884f;
    vars->turn_speed = turn_speed;
    vars->move.area_path = vars->area_path;
    if (vars->route_path != -1)
        vars->route_node_count = path_build_route_nodes(object,
            vars->route_path, vars->route_nodes, 0x20);
    vars->patrols_backwards = math_random_int_below(2);
    vars->attack_range = math_random_float_range(5.0f, 7.0f);
    object->parts_left |= 1 << math_random_int_below(6);
    switch (vars->start_mode) {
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
    OldRobot *vars = moby->pvars;
    Impact *hit_info = moby_get_hit(moby, 0x10000, 1);
    int old_anim;
    float world_pos[4] __attribute__((aligned(16)));
    float offset_temp[4] __attribute__((aligned(16)));
    float offset[4] __attribute__((aligned(16)));
    if (hit_info && hit_info->source) {
        int hit_class = *(short *)(*(char **)(&hit_info->source) + 0xAA);
        if (hit_class == MOBY_CLASS_PROTOPET) {
            if (moby->in_view) hit_info->damage = 4.0f;
            else hit_info->damage = 0;
        } else if (hit_class == MOBY_CLASS_EXTERMIBOT_LEGS || hit_class == 0xF9E /* moby class 3998 */) hit_info->damage = 0;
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
    coll_sweep_from_object(moby, world_pos, vars->unk_110 + 0.2f, 0x4000000, 10.0f, 1.0f, 0, 1, 0);
    if (moby->state >= 2) gfx_add_draw_callback_third(g_robot_draw_callback, moby);
}
