#include "common.h"
#include "structs/hero.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "vector_math.h"

extern int g_spherical_world_l00 __attribute__((sda));

extern int g_hollow_world_l00 __attribute__((sda));


/* three-way branch on two 32-bit engine flags: one arm calls a helper, one arm calls a three-argument helper, and the third reads a float from a bound table to pick a +1/-1 scale and issues two helper calls; a final call runs only when the third argument is zero. */
/* Works out a flat direction vector from a position, depending on the current view mode.
   The direction is flipped unless the flag is set. */
void gravity_get_up_direction(char *origin, char *outDir, int flag)
{
    float sign;

    if (g_spherical_world_l00 == 0) {
        set_vector_unit_z(outDir);
    } else if (g_hollow_world_l00 != 0) {
        vec_compute_flat_direction_from_point(origin, outDir, 1);
    } else {
        sign = 1.0f;
        if (0.0f < g_hero.motion.gravity_point[3])
            sign = -1.0f;
        FastVecSub(outDir, g_hero.motion.gravity_point, origin);
        vec_scale_to_length(outDir, outDir, sign);
    }
    if (flag == 0)
        FastVecScale(outDir, outDir, -1.0f);
}
