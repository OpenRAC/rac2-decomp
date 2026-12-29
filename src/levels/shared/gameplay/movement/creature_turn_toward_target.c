#include "common.h"
#include "units.h"
#include "structs/moby_blocks.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/math.h"
#include "vector_math.h"

/* creature_turn_toward_target is a unit of its own: it needs the opt-in clear profile
   (-frac2-zero-ti-barrier, docs/build/compiler-notes.md), as its level-0 twin moby_aim_at_target does. */


/* The four floats are declared before the two other arguments, which sets the order this caller
   evaluates them in (the registers are the same either way), as for moby_aim_at_target. */
extern float math_approach_target_with_direction_mode(void *out, float f12, char *in, float f13, float f14, float f15, int a2);


typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 turn_velocity;
    /* 0x0C */ u8 pad_0C[0x34];
    /* 0x40 */ s32 unk_40;
} CreatureTurnTowardTargetScratch;

/* Copies the caller's 16-byte block into a stack scratch area, runs the starter on it, then
   fills the scratch area's upper half from the state block's 0xB4 float and the pair helper
   before folding the starter's result against the state's own reading of that float: the
   twin of moby_aim_at_target with fixed turn rates. One `char scratch[0x50]` gives retail's
   frame. */
/* Turns a creature toward a wanted direction and returns how much it turned. */
float creature_turn_toward_target(Moby *moby, MoveController *state, char *target_position, char *look_target)
{
    char scratch[0x50];
    float heading_error;

    vec_copy(scratch, target_position);
    heading_error = vec_get_heading_angle(moby, scratch, look_target);
    ((CreatureTurnTowardTargetScratch *)scratch)->unk_40 = 0;
    math_approach_target_with_direction_mode(scratch + 0x40, heading_error, &state->turn_velocity, DEG(0.2f), DEG(0.2f), 0.29786956f, 0);
    *(VecQuad *)scratch = 0;
    ((CreatureTurnTowardTargetScratch *)scratch)->turn_velocity = state->turn_velocity;
    euler_rotation_basis(scratch + 0x10, scratch);
    multiply_matrix3x3(moby->rot_rows, moby->rot_rows, scratch + 0x10);
    /* This is the angle still left to turn (heading error minus this step), not the amount
       turned. */
    return math_fabs(heading_error) - math_fabs(state->turn_velocity);
}
