#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/swamp_monster.h"
extern float vec_distance_xy(void *, void *);
extern float fast_arc_tan(float, float);
extern float fast_subtract_rotations(float, float);
extern float math_fabs(float);
extern float FastAddRotations(float, float);
extern float FastCos(float);
extern float FastSin(float);
extern void moby_set_animation_and_speed(void *, int, int, int);
extern int moby_l01_turn_toward_target_pal(void *, void *);
extern int moby_step_at_own_position_factor_pal(void *, float);
typedef struct {
    u8 prefix[0x30];
    float centre[4];
    u8 rest[0x40];
} L01ArenaRow;
extern L01ArenaRow *g_swamp_patrol_positions[] __attribute__((sda));
extern float g_swamp_monster_arena_turn_angle __attribute__((sda));

/* Moves the Swamp Monster II around the arena centre towards its target, and returns its distance to the target (PAL version). */
float swamp_monster_move_around_arena_pal(Moby *moby)
{
    SwampMonsterVars *state = moby->pvars;
    float distance, angle, delta, magnitude;

    if (state->aim.found == 1) {
        distance = vec_distance_xy(moby->position, ((u8 *)(void *)state->aim.moby) + 0x10);
        angle = fast_arc_tan(
            moby->position[0] - g_swamp_patrol_positions[0][state->unk_2CC].centre[0],
            moby->position[1] - g_swamp_patrol_positions[0][state->unk_2CC].centre[1]);
        delta = fast_subtract_rotations(
            fast_arc_tan(
                *(float *)(((u8 *)(void *)state->aim.moby) + 0x10) - g_swamp_patrol_positions[0][state->unk_2CC].centre[0],
                *(float *)(((u8 *)(void *)state->aim.moby) + 0x14) - g_swamp_patrol_positions[0][state->unk_2CC].centre[1]),
            angle);
        magnitude = math_fabs(delta);
        if (distance > state->unk_2EC) {
            if (moby->next_seq != state->attack_stage)
                moby_set_animation_and_speed(moby, state->attack_stage, 0, 20);
            if (magnitude < g_swamp_monster_arena_turn_angle * 0.017453294f) {
                qcopy(state->target, ((u8 *)(void *)state->aim.moby) + 0x10);
            } else {
                delta = delta / magnitude;
                delta = delta * 0.087266474f;
                qcopy(state->target, g_swamp_patrol_positions[0][state->unk_2CC].centre);
                state->target[0] += FastCos(FastAddRotations(angle, delta)) * 38.0f;
                state->target[1] += FastSin(FastAddRotations(angle, delta)) * 38.0f;
            }
            moby_l01_turn_toward_target_pal(moby, state->target);
            moby->position[2] = state->unk_2E8;
        } else {
            if (moby->next_seq != *(u8 *)&state->anim_index && moby->behavior != 3)
                moby_set_animation_and_speed(moby, *(u8 *)&state->anim_index, 0, 20);
            moby_step_at_own_position_factor_pal(moby, fast_arc_tan(*(float *)(((u8 *)(void *)state->aim.moby) + 0x10) - moby->position[0],
                                             *(float *)(((u8 *)(void *)state->aim.moby) + 0x14) - moby->position[1]));
            moby->position[2] = state->unk_2E8;
        }
        return distance;
    }
    if (moby->next_seq != *(u8 *)&state->anim_index && moby->behavior != 3)
        moby_set_animation_and_speed(moby, *(u8 *)&state->anim_index, 0, 20);
    moby_step_at_own_position_factor_pal(moby, fast_arc_tan(g_hero.motion.pos[0] - moby->position[0],
                                     g_hero.motion.pos[1] - moby->position[1]));
    moby->position[2] = state->unk_2E8;
    return -1000.0f;
}
