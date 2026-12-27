#include "common.h"
#include "enums/text_id.h"
#include "units.h"
#include "structs/impact.h"
#include "structs/camera.h"
#include "structs/particle.h"
#include "pvars/two.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/text.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "pvars/damosel_robot.h"
#include "game/hero.h"
#include "enums/skill_point.h"

extern u16 g_two_step_trigger_flag;
extern u8 g_has_mapper[] __attribute__((sda));
extern u8 g_skill_points[] MACRO_ADDR;
extern u32 g_scene_trigger_flag_l18[] __attribute__((sda));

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
        orbit->segment = center;
        orbit->segment_dist = radius;
        orbit->path_length = angle;
        orbit->look_path_length = angle_step;
        orbit->stage = frame_step;
        orbit->dist = scale_b * 210000.0f;
        record->position[0] = *(float *)(*(char **)(orbit)) +
                                orbit->segment_dist * FastCos(angle);
        record->position[2] = *(float *)(*(char **)(orbit) + 8) +
                                orbit->segment_dist * FastSin(orbit->path_length);
        record->position[1] = *(float *)(*(char **)(orbit) + 4);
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
        if (g_has_mapper[0] != 0) {
            if (FastDecTimer(&vars->timer) != 0)
                subtitle_request_voice_line(0xA27, 0x7E);
        }
    }
    state_byte = moby->state;
    if (state_byte != 1)
        return;
    step = vars->substate;
    switch (step) {
    case 0: {
        HeroMotion *hero = &g_hero.motion;
        if (IsPointInCuboid(hero, vars->cuboid_index_00) != 0) {
            if (*(u32 *)((u8 *)hero + 0x221C) == 15)
                vars->substate = state_byte;
        }
        break;
    }
    case 1: {
        Hero *hero = &g_hero;
        if ((u32)hero->state.current == HERO_STATE_GRIND_HURT) {
            vars->substate = 0;
        } else if (IsPointInCuboid(hero->motion.pos, vars->cuboid_index_04) != 0) {
            if (g_skill_points[SKILL_POINT_MIDTOWN_INSANITY] == 0) {
                g_skill_points[SKILL_POINT_MIDTOWN_INSANITY] = step;
                snd_play_from_global_bank(1, 0, 0);
                msg_box_show_short_text_id(TEXT_YOU_GOT_A_SKILL_POINT, -1);
                g_scene_trigger_flag_l18[0] = step;
            }
        }
        break;
    }
    }
    return;
}

/* Per-frame update of a small flying robot enemy: sets it up on the first frame, then runs its movement, attack and hit checks. */
void robot_update_l18(Moby *moby)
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

    vars->reaction.state = DAMOSEL_ROBOT_IS_HIT;
    vars->reaction.behavior = 4;
    vars->reaction.radius = 0.8f;
    vars->reaction.height = 0.9f;
    vars->reaction.bounce = 0.4f;
    if (vars->info.max_health == 0) {
        vars->info.max_health = 16;
        vars->info.health = 16;
    }
    vars->info.weight = 3;
    vars->move.arrive_distance = 0.25f;
    vars->move.radius = 0.8f;
    vars->move.gravity = PER_SEC_SQ(20);
    vars->move.clearance = 0.5f;
    vars->move.max_step_up = 0.5f;
    vars->move.max_step_down = 2.0f;
    vars->move.max_slope = DEG(90);
    moby_set_controller_speed_limits(object, 0.0033333334f, PER_SEC(6),
                  DEG(0.2f), PER_SEC(DEG(720)));
    vars->move.body_turns[0] = &vars->first_turn;
    vars->move.body_turns[1] = &vars->second_turn;
    turn_degrees = math_random_float_range(5.0f, 20.0f);
    if (math_random_int_below(2) != 0)
        turn_speed = turn_degrees * -DEG(1);
    else
        turn_speed = turn_degrees * DEG(1);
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
        moby_set_state(object, DAMOSEL_ROBOT_STANDS_ALERT, 1);
        break;
    }
}

/* Handles hits on the robot enemy: damages or ignores the thing it touched, destroys it if it falls too low, and draws its shadow. */
void robot_handle_hits(Moby *moby)
{
    DamoselRobotVars *vars = moby->pvars;
    Impact *hit_info = moby_get_hit(moby, 0x10000, 1);
    int old_anim;
    float world_pos[4] __attribute__((aligned(16)));
    float offset_temp[4] __attribute__((aligned(16)));
    float offset[4] __attribute__((aligned(16)));
    if (hit_info && hit_info->source) {
        int hit_class = hit_info->source->oclass;
        if (hit_class == MOBY_CLASS_PROTOPET) {
            if (moby->in_view) hit_info->damage = 4.0f;
            else hit_info->damage = 0;
        } else if (hit_class == MOBY_CLASS_EXTERMIBOT_LEGS || hit_class == MOBY_CLASS_FIREBALL) hit_info->damage = 0;
    }
    old_anim = moby->prev_state;
    moby_apply_damage_to_object(moby, &vars->reaction, 0);
    if (moby->state == DAMOSEL_ROBOT_IS_HIT &&
        (moby->prev_state == 9 || moby->prev_state == 4 || moby->prev_state == 3))
        moby->prev_state = old_anim;
    if (moby->position[2] < 90.0f) {
        SetDeathBits(moby, 0, 3);
        DeleteMoby(moby);
        return;
    }
    *(VecQuad *)offset = 0;
    offset[2] = vars->move.clearance + vars->move.radius;
    vec_copy(offset_temp, offset);
    FastVecAdd(world_pos, moby->position, offset_temp);
    coll_sweep_from_object(moby, world_pos, vars->move.radius + 0.2f, 0x4000000, 10.0f, 1.0f, 0, 1, 0);
    if (moby->state >= DAMOSEL_ROBOT_STANDS_ALERT) gfx_add_draw_callback_third(g_robot_draw_callback, moby);
}
