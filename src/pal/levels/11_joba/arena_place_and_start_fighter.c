#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "pvars/joba_arena.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"

extern s32 g_arena_intro_script_handle_a __attribute__((sda));
extern s32 g_arena_intro_script_handle_b __attribute__((sda));
extern s32 g_arena_intro_script_handle_c __attribute__((sda));
extern s32 g_arena_intro_script_handle_d __attribute__((sda));
extern u8 g_camera_l11_position[];
extern u8 *g_moby_l11_table[3] __attribute__((sda));
extern u8 *g_group_id_lists[];
extern s32 g_tribe_group_limit __attribute__((sda));
extern u8 *D_L11_001B359C_abs[3] __attribute__((sda));
extern s32 arena_is_entity_far_in_direction(u8 *);
extern f32 g_arena_fighter_param_min __attribute__((sda));
extern f32 g_arena_fighter_param_max __attribute__((sda));
extern f32 g_arena_fighter_turn_step __attribute__((sda));
extern f32 g_arena_fighter_velocity_scale __attribute__((sda));
extern u8 *arena_get_center_point(u8 *);
extern void enemy_init_state(char *, int, int);
extern void security_robot_init(char *, int, int);
extern void smasher_robot_init(char *, int, int);
extern void flamethrower_robot_init(char *, int, int);
extern void drone_init_state(char *, int, int);
extern s32 D_L11_001B35B8_1[] __attribute__((sda));
extern f32 g_arena_spawn_time_scale __attribute__((sda));
extern f32 g_arena_spawn_angle_scale __attribute__((sda));
extern s32 moby_is_state_one_cleared_vars(u8 *);

/* Turns the script's angle around the actor, hands the result to the level's helpers
   and counts the class the script's identifier names. */
s32 arena_place_and_start_fighter_pal(Moby *object, Moby *fighter) {
    JobaArenaVars *state = object->pvars;
    f32 step = g_arena_fighter_turn_step;
    f32 value;

    value = FastAddRotations(state->turn_phase, step);
    state->turn_phase = value;
    value = FastCos(value);
    fighter->position[0] = g_arena_fighter_velocity_scale * value;
    value = FastSin(state->turn_phase);
    fighter->position[1] = g_arena_fighter_velocity_scale * value;
    FastVecAdd(fighter->position, fighter->position, arena_get_center_point(object));
    fighter->position[2] = math_random_float_range(g_arena_fighter_param_min, g_arena_fighter_param_max);
    fighter->rot[1] = -DEG(90);
    *(s32 *)((char *)fighter + 0xF0) = 0;
    fighter->rot[2] = state->turn_phase;
    euler_rotation_basis(fighter->rot_rows, fighter->rot);
    switch (fighter->oclass) {
    case 0xD98:
        security_robot_init(fighter, 0, 1);
        state->count_1 += 1;
        break;
    case 0xDCF:
        smasher_robot_init(fighter, 0, 1);
        state->count_2 += 1;
        break;
    case 0xDF4:
        flamethrower_robot_init(fighter, 0, 1);
        state->count_3 += 1;
        break;
    case 0xDF7:
        drone_init_state(fighter, 0, 1);
        state->count_4 += 1;
        break;
    case 0xD37:
        enemy_init_state(fighter, 0, 1);
        state->count_6 += 1;
        break;
    }
    return 1;
}
