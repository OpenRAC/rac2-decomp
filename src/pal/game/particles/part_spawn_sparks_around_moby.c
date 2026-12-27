#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "vector_math.h"
#include "game/particles.h"
#include "game/collision.h"
/* part_spawn_sparks_around_moby_pal, the PAL copy of part_spawn_sparks_around_moby: 0.03f and 0.015f become 0.036f and 0.018f (x6/5), the
   first delay is scaled to 50 Hz, and the loop is the plain count-up index loop, whose array base is set
   after the hoisted constants. */


/* Scatters sparks at random points inside the given shapes (PAL: 50 Hz timings). */
void part_spawn_sparks_around_moby_pal(void *moby, char *offset, void *shape_mask)
{
    float vectors[20][4];
    float position[4];
    int i;
    int point_count;
    int first;
    float yaw;
    point_count = coll_scatter_points_in_shapes(moby, 20, vectors, shape_mask, 14.0f);
    if (point_count == 0)
        return;
    for (i = 0; i < point_count; i++) {
        yaw = math_random_angle();
        vec_build_spherical_offset(position, PAL_SPEED(PER_SEC(1.8f)), yaw, math_random_angle());
        FastVecAdd(position, position, offset);
        position[2] += PAL_SPEED(PER_SEC(0.9f));
        first = PAL_FRAMES(math_random_int_range(20, 35));
        part_spawn_scaling(vectors[i], position, 0x7000A0FF, 255, first, 30, math_random_int_range(40, 60), 1);
    }
}
