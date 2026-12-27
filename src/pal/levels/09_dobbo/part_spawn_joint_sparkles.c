#include "common.h"
#include "pal_units.h"
#include "structs/particle.h"
#include "vector_math.h"
#include "game/math.h"

#include "structs/moby.h"
#include "structs/vector.h"
#include "game/particles.h"

/* record_release_rebuild_effect is defined in L09_003FEA48-g8.velocity (this unit has no $gp access for it). */

/* dobbo_fire_shots_at_hero is defined in L09_003FEAE8-g8.velocity. */

/* Spawns red and white sparkle particles that float up from two joints of the object (PAL: 50 Hz speed). */
void part_spawn_joint_sparkles_pal(Moby *obj) {
    Vec4 origin;
    Vec4 joint_pos;
    Vec4 velocity;
    Vec4 drift;
    int i;
    int j;
    Particle *particle;

    qcopy(origin.f, obj->position);
    origin.f[3] = 6.0f;
    if (fast_bsphere_check(origin.f, IntToFloat(obj->draw_dist)) == -1)
        return;
    for (i = 12; i < 14; i++) {
        drift.q = 0;
        drift.f[2] = -(math_random_float_range(3.5f, 4.5f) * PAL_SPEED(PER_SEC(1)));
        velocity.q = (VecQuad)drift.q;
        for (j = 0; j < 2; j++) {
            moby_transform_joint_to_world(obj, i, joint_pos.f);
            joint_pos.f[2] += IntToFloat(j) * 0.015f + 0.5f;
            if (j & 1)
                particle = part_spawn_scaling(joint_pos.f, velocity.f, 0x77FF0000, 0x00FF0060, 0x10, 200, -100, 1);
            else
                particle = part_spawn_scaling(joint_pos.f, velocity.f, 0x77FF0060, 0x00FF0000, 0x11, 300, -100, 1);
            if (particle)
                particle->draw_range = ((obj->draw_dist >> 5) << 4) + FloatToInt(0.0f);
            particle = part_spawn_scaling(joint_pos.f, velocity.f, 0x77FFFFFF, 0x00FF0000, 0xA, 100, -100, 1);
            if (particle)
                particle->draw_range = ((obj->draw_dist >> 5) << 4) + FloatToInt(0.0f);
        }
    }
}
