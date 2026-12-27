#include "common.h"
#include "structs/moby_blocks.h"
#include "structs/moby.h"
#include "pal_units.h"
#include "structs/vector.h"
#include "game/math.h"
#include "vector_math.h"

extern float math_approach_target_with_direction_mode(void *out, float f12, float f13, float f14, float f15, char *in, int a2);

/* Copies the caller's 16-byte block into a stack scratch area, runs the starter on it, then
   fills the scratch area's upper half from the state block's 0xB4 float and the pair helper
   before folding the starter's result against the state's own reading of that float: the
   twin of moby_aim_at_target with fixed turn rates. One `char scratch[0x50]` gives retail's
   frame. */
float creature_turn_toward_target_pal(Moby *moby, MoveController *state, char *target_position, char *a3)
{
    char scratch[0x50];
    float heading_error;

    vec_copy(scratch, target_position);
    heading_error = vec_get_heading_angle(moby, scratch, a3);
    *(int *)(scratch + 0x40) = 0;
    math_approach_target_with_direction_mode(scratch + 0x40, heading_error, PAL_ACCEL(DEG(0.2f)), PAL_ACCEL(DEG(0.2f)),
                  PAL_SPEED(0.29786956f), (char *)&state->turn_velocity, 0);
    *(VecQuad *)scratch = 0;
    *(float *)(scratch + 8) = state->turn_velocity;
    euler_rotation_basis(scratch + 0x10, scratch);
    multiply_matrix3x3(moby->rot_rows[0], moby->rot_rows[0], scratch + 0x10);
    return math_fabs(heading_error) - math_fabs(state->turn_velocity);
}
