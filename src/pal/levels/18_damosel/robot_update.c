#include "common.h"
#include "moby_classes.h"
#include "pal_units.h"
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

extern void func_3F7CD8(s32);
extern void func_3F7EF8(s32);
extern void robot_update_behavior_pal(s32);
extern void enemy_update_movement_pal(s32);
extern void enemy_update_body_parts_pal(s32);

/* Per-frame update of a small flying robot enemy: sets it up on the first frame, then runs its movement, attack and hit checks. (PAL version) */
void robot_update_l18_pal(Moby *moby)
{
    u8 state_byte = moby->state;

    if (state_byte == 0) {
        func_3F7CD8(moby);
        return;
    }
    if (state_byte == 1)
        return;
    func_3F7EF8(moby);
    robot_update_behavior_pal(moby);
    enemy_update_movement_pal(moby);
    enemy_update_body_parts_pal(moby);
}

/* Sets up the robot enemy: its speeds, turning and bounce values, a random spin direction and its starting behaviour. (PAL version) */
void robot_init_pal(Moby *object) {
    DamoselRobotVars *vars = object->pvars;
    float turn_degrees, spin;

    vars->reaction.state = 9;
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
    vars->move.gravity = 0.008f;
    vars->move.clearance = 0.5f;
    vars->move.max_step_up = 0.5f;
    vars->move.max_step_down = 2.0f;
    vars->move.max_slope = DEG(90);
    moby_set_controller_speed_limits(object, PAL_ACCEL(0.0033333334f), 0.120000005f,
                  PAL_ACCEL(DEG(0.2f)), PAL_SPEED(PER_SEC(DEG(720))));
    vars->move.body_turns[0] = &vars->first_turn;
    vars->move.body_turns[1] = &vars->second_turn;
    turn_degrees = math_random_float_range(5.0f, 20.0f);
    if (math_random_int_below(2) != 0)
        spin = turn_degrees * -DEG(1);
    else
        spin = turn_degrees * DEG(1);
    vars->turn_speed = spin;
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

extern int moby_apply_damage_to_object_pal(char *, char *, int);
extern void SetDeathBits_pal(char *, int, int);
extern int coll_sweep_from_object(char *, void *, float, float, float, int, int, int, int);
extern char g_robot_draw_callback[];

/* Handles hits on the robot enemy: damages or ignores the thing it touched, destroys it if it falls too low, and draws its shadow. (PAL version) */
void robot_handle_hits_pal(Moby *moby)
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
    moby_apply_damage_to_object_pal(moby, &vars->reaction, 0);
    if (moby->state == DAMOSEL_ROBOT_IS_HIT &&
        (moby->prev_state == 9 || moby->prev_state == 4 || moby->prev_state == 3))
        moby->prev_state = old_anim;
    if (moby->position[2] < 90.0f) {
        SetDeathBits_pal(moby, 0, 3);
        DeleteMoby(moby);
        return;
    }
    *(VecQuad *)offset = 0;
    offset[2] = vars->move.clearance + vars->move.radius;
    vec_copy(offset_temp, offset);
    FastVecAdd(world_pos, moby->position, offset_temp);
    coll_sweep_from_object(moby, world_pos, vars->move.radius + 0.2f, 10.0f, 1.0f, 0x4000000, 0, 1, 0);
    if (moby->state >= DAMOSEL_ROBOT_STANDS_ALERT) gfx_add_draw_callback_third(g_robot_draw_callback, moby);
}
