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
void part_emit_drifting_from_moby_pal(Moby *object)
{
    Vec4 position, velocity, temporary;
    if (object->in_view != 0) {
        temporary.q = 0;
        temporary.f[2] = -(math_random_float_range(1.0f, 2.0f) * PAL_SPEED(PER_SEC(1)));
        velocity.q = (VecQuad)temporary.q;
        moby_transform_joint_to_world(object, 0, &position);
        part_spawn_object_relative_particle(object, &position, &velocity, &g_drift_particle_desc_a, 1);
        part_spawn_object_relative_particle(object, &position, &velocity, &g_drift_particle_desc_b, 1);
        part_spawn_object_relative_particle(object, &position, &velocity, &g_drift_particle_desc_c, 1);
    }
}
