#include "common.h"
#include "structs/camera.h"
#include "units.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "pvars/joba_arena.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"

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

/* Turns the script's angle around the actor, hands the result to the level's helpers
   and counts the class the script's identifier names. */
s32 arena_place_and_start_fighter_pal(Moby *object, Moby *fighter) {
    JobaArenaVars *state = object->pvars;
    f32 turnStep = g_arena_fighter_turn_step;
    f32 value;

    value = FastAddRotations(state->turn_phase, turnStep);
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
    case MOBY_CLASS_SECURITY_ROBOT:
        security_robot_init(fighter, 0, 1);
        state->placed[0] += 1;
        break;
    case MOBY_CLASS_SMASHER_ROBOT:
        smasher_robot_init(fighter, 0, 1);
        state->placed[1] += 1;
        break;
    case MOBY_CLASS_FLAMETHROWER_ROBOT:
        flamethrower_robot_init(fighter, 0, 1);
        state->placed[2] += 1;
        break;
    case MOBY_CLASS_DRONE:
        drone_init_state(fighter, 0, 1);
        state->placed[3] += 1;
        break;
    case MOBY_CLASS_FLYING_ENEMY_2:
        enemy_init_state(fighter, 0, 1);
        state->placed[5] += 1;
        break;
    }
    return 1;
}
