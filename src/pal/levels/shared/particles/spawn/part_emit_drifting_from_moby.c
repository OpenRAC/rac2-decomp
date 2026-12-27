#include "common.h"
#include "pal_units.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/particles.h"

extern char g_drift_particle_desc_a __attribute__((sda));
extern char g_drift_particle_desc_b __attribute__((sda));
extern char g_drift_particle_desc_c __attribute__((sda));

/* While the object is active, spawns three drifting particles that fall slowly from its first joint (PAL). */
void part_emit_drifting_from_moby_pal(Moby *moby)
{
    Vec4 position, velocity, down;
    if (moby->in_view != 0) {
        down.q = 0;
        down.f[2] = -(math_random_float_range(1.0f, 2.0f) * PAL_SPEED(PER_SEC(1)));
        velocity.q = (VecQuad)down.q;
        moby_transform_joint_to_world(moby, 0, &position);
        part_spawn_object_relative_particle(moby, &position, &velocity, &g_drift_particle_desc_a, 1);
        part_spawn_object_relative_particle(moby, &position, &velocity, &g_drift_particle_desc_b, 1);
        part_spawn_object_relative_particle(moby, &position, &velocity, &g_drift_particle_desc_c, 1);
    }
}
