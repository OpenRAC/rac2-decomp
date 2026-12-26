#include "common.h"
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
    state->move.max_slope = DEG(90);
    moby_set_controller_speed_limits(object, PAL_ACCEL(0.0033333334f), 0.120000005f,
                  PAL_ACCEL(DEG(0.2f)), PAL_SPEED(PER_SEC(DEG(720))));
    state->move.body_turns[0] = &state->first_turn;
    state->move.body_turns[1] = &state->second_turn;
    rate = math_random_float_range(5.0f, 20.0f);
    if (math_random_int_below(2) != 0)
        spin = rate * -DEG(1);
    else
        spin = rate * DEG(1);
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
    DamoselRobotVars *vars = moby->pvars;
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
    zero[2] = vars->move.clearance + vars->move.radius;
    vec_copy(temp, zero);
    FastVecAdd(position, moby->position, temp);
    coll_sweep_from_object(moby, position, vars->move.radius + 0.2f, 10.0f, 1.0f, 0x4000000, 0, 1, 0);
    if (moby->state >= 2) gfx_add_draw_callback_third(g_robot_draw_callback, moby);
}
