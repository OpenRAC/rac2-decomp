#include "common.h"
#include "pal_units.h"
#include "structs/particle.h"
#include "vector_math.h"
#include "game/math.h"

extern struct Particle *part_spawn_scaling(void *position, void *velocity, int color, int end_color, int life,
    int size_start, int size_gain, int adds);

#include "structs/moby.h"
#include "structs/vector.h"

/* record_release_rebuild_effect is defined in L09_003FEA48-g8.velocity (this unit has no $gp access for it). */

/* dobbo_fire_shots_at_hero is defined in L09_003FEAE8-g8.velocity. */

/* Spawns red and white sparkle particles that float up from two joints of the object (PAL: 50 Hz speed). */
void part_spawn_joint_sparkles_pal(Moby *moby) {
    Vec4 pos;
    Vec4 joint_pos;
    Vec4 velocity;
    Vec4 spawn_vel;
    int i;
    int j;
    Particle *part;

    qcopy(pos.f, moby->position);
    pos.f[3] = 6.0f;
    if (fast_bsphere_check(pos.f, IntToFloat(moby->draw_dist)) == -1)
        return;
    for (i = 12; i < 14; i++) {
        spawn_vel.q = 0;
        spawn_vel.f[2] = -(math_random_float_range(3.5f, 4.5f) * PAL_SPEED(PER_SEC(1)));
        velocity.q = (VecQuad)spawn_vel.q;
        for (j = 0; j < 2; j++) {
            moby_transform_joint_to_world(moby, i, joint_pos.f);
            joint_pos.f[2] += IntToFloat(j) * 0.015f + 0.5f;
            if (j & 1)
                part = part_spawn_scaling(joint_pos.f, velocity.f, 0x77FF0000, 0x00FF0060, 0x10, 200, -100, 1);
            else
                part = part_spawn_scaling(joint_pos.f, velocity.f, 0x77FF0060, 0x00FF0000, 0x11, 300, -100, 1);
            if (part)
                part->draw_range = ((moby->draw_dist >> 5) << 4) + FloatToInt(0.0f);
            part = part_spawn_scaling(joint_pos.f, velocity.f, 0x77FFFFFF, 0x00FF0000, 0xA, 100, -100, 1);
            if (part)
                part->draw_range = ((moby->draw_dist >> 5) << 4) + FloatToInt(0.0f);
        }
    }
}
