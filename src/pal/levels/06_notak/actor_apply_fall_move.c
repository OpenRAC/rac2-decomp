#include "common.h"
#include "game/math.h"
#include "vector_math.h"

#include "pvars/moby4070.h"
#include "structs/moby.h"
extern int math_blend_scaled_count(char *, char *, int, int, float, float);

/* Moves the object using its stored speed, pulls it down when it is high, and slows it after a bump (PAL: 50 Hz timings). */
void actor_apply_fall_move_pal(Moby *moby, Moby4070Vars *vars, float f, float g, float h)
{
    char position[16];
    char *q = vars;

    if (*(float *)(vars->ceiling) - 0.3f < moby->position[2]) {
        vars->drift[2] -= 0.19600002f;
    }
    qcopy(position, moby->position);
    math_step_value_toward_target(position + 8, q + 0xC8, *(float *)(q + 0x128), f, g, h);
    if (math_blend_scaled_count(moby, q + 0xC0, 0x400, 0x10, 1.0f, 0.0f) != 0) {
        FastVecScale(q + 0xC0, q + 0xC0, 0.5f);
    }
}

