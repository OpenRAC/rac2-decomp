#include "common.h"
#include "pvars/timed_path_puzzle.h"
#include "structs/moby.h"

extern f32 math_step_value_toward_target(void *, void *, f32, f32, f32, f32);
extern void quaternion_nlerp(void *, void *, void *, f32);
extern void quaternion_to_rotation_basis(void *, void *);
extern f32 g_path_puzzle_turn_rate_a __attribute__((sda));
extern f32 g_path_puzzle_turn_rate_b __attribute__((sda));
extern f32 g_path_puzzle_turn_speed __attribute__((sda));
extern f32 g_puzzle_rotation_quat[] __attribute__((sda));
extern f32 g_puzzle_target_quat[] __attribute__((sda));

/* Smoothly turns the puzzle to its new orientation and marks the turn as done when it arrives. */
void path_puzzle_animate_turn(Moby *object)
{
    f32 quaternion[4] __attribute__((aligned(16)));
    TimedPathPuzzleVars *vars = object->pvars;
    math_step_value_toward_target(&vars->blend_speed, &vars->blend_accel, 1.0f,
                 g_path_puzzle_turn_rate_a * 0.00027777778450399637f,
                 g_path_puzzle_turn_rate_b * 0.00027777778450399637f,
                 g_path_puzzle_turn_speed * 0.01666666753590107f);
    quaternion_nlerp(quaternion, g_puzzle_rotation_quat, g_puzzle_target_quat,
                 vars->blend_speed);
    quaternion_to_rotation_basis(quaternion, object->rot_rows);
    if (1.0f <= vars->blend_speed) {
        vars->unk_56 = 1;
        qcopy(g_puzzle_rotation_quat, g_puzzle_target_quat);
    }
}
