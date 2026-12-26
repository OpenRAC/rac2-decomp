#include "common.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"

#include "structs/moby.h"
#include "structs/vector.h"

/* Starts a projectile with its velocity, gravity and perpendicular turn vector. */
void snivelak_launch_projectile_pal(Moby *moby, float *velocity, float gravity)
{
    float up[4] __attribute__((aligned(16)));
    u8 *state = moby->pvars;
    *(VecQuad *)state = *(VecQuad *)velocity;
    *(float *)(state + 0x34) = gravity;
    *(VecQuad *)up = 0;
    up[2] = 1.0f;
    FastVecCross(state + 0x20, up, velocity);
    vec_set_direction_with_complement((float *)(state + 0x20), (float *)(state + 0x20), 0.06981318f);
    moby_set_state(moby, 2, -1);
}
