#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct PathPuzzleVars {
    /* 0x00 */ u8 pad_00[0x4C];
    /* 0x4C */ f32 unk_4C;
    /* 0x50 */ u8 pad_50[0x6];
    /* 0x56 */ s16 unk_56;
} PathPuzzleVars;

extern f32 math_step_value_toward_target(void *, void *, f32, f32, f32, f32);
extern void quaternion_nlerp(void *, void *, void *, f32);
extern void quaternion_to_rotation_basis(void *, void *);
extern f32 g_path_puzzle_turn_rate_a __attribute__((sda));
extern f32 g_path_puzzle_turn_rate_b __attribute__((sda));
extern f32 g_path_puzzle_turn_speed __attribute__((sda));
extern f32 g_puzzle_rotation_quat[] __attribute__((sda));
extern f32 g_puzzle_target_quat[] __attribute__((sda));

/* Smoothly turns the puzzle to its new orientation and marks the turn as done when it arrives (PAL: 50 Hz rates). */
void path_puzzle_animate_turn_pal(Moby *moby)
{
    f32 quaternion[4] __attribute__((aligned(16)));
    PathPuzzleVars *vars = moby->pvars;
    math_step_value_toward_target(&vars->unk_4C, (u8 *)vars + 0x48, 1.0f,
                 g_path_puzzle_turn_rate_a * 0.00040000002f,
                 g_path_puzzle_turn_rate_b * 0.00040000002f,
                 g_path_puzzle_turn_speed * 0.020000001f);
    quaternion_nlerp(quaternion, g_puzzle_rotation_quat, g_puzzle_target_quat,
                 vars->unk_4C);
    quaternion_to_rotation_basis(quaternion, moby->rot_rows);
    if (1.0f <= vars->unk_4C) {
        vars->unk_56 = 1;
        qcopy(g_puzzle_rotation_quat, g_puzzle_target_quat);
    }
}
