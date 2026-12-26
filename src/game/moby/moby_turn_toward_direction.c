#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/math.h"
#include "vector_math.h"

extern float math_approach_target_with_direction_mode(void *out, float f12, char *in, float f13, float f14, float f15, int a2);

/* Turns the object toward a direction and returns how much it turned. */
float moby_turn_toward_direction(Moby *moby, char *params, char *direction, char *extra)
{
    char scratch[0x50];
    float f;

    *(VecQuad *)scratch = *(VecQuad *)direction;
    f = vec_get_heading_angle(moby, (float *)scratch, extra);
    *(int *)(scratch + 0x40) = 0;
    math_approach_target_with_direction_mode(scratch + 0x40, f, params + 0xB4, *(float *)(params + 0x14), *(float *)(params + 0x18), 3.14159274f, 0);
    *(VecQuad *)scratch = 0;
    *(float *)(scratch + 8) = *(float *)(params + 0xB4);
    euler_rotation_basis(scratch + 0x10, scratch);
    multiply_matrix3x3(moby->rot_rows, moby->rot_rows, scratch + 0x10);
    return math_fabs(f) - math_fabs(*(float *)(params + 0xB4));
}
