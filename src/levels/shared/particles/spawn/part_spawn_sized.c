#include "structs/particle.h"
#include "structs/moby.h"
#include "structs/particles/following_moby.h"
#include "vector_math.h"

extern u8 *g_part_header_bytes; /* the pictures */

/* Spawns a line that a moby, or one of its joints when joint is above 0, drags behind it. It has a colour and a
   width at each end. */
Particle *part_spawn_sized(Moby *moby, int joint, float width, u32 color, float end_width, int end_color)
{
    Particle *particle = part_alloc(PARTICLE_FOLLOWING_MOBY);
    float *position;

    if (particle != 0) {
        particle->color = color;
        *(s32 *)&particle->size = end_color; /* a line keeps the colour of its other end here (assumed) */
        particle->draw_range = PARTICLE_DRAW_RANGE(0.1f, 2);
        particle->blend = PARTICLE_ADDS;
        particle->shape = 3; /* a line between two places (assumed) */
        particle->texture = g_part_header_bytes[0];
        if (joint > 0) {
            position = particle->position;
            moby_transform_joint_to_world(moby, joint, position);
        } else {
            qcopy(particle->position, moby->position);
        }
        qcopy(((FollowingMoby *)particle->data)->end, particle->position);
        ((FollowingMoby *)particle->data)->end[3] = end_width;
        particle->position[3] = width;
        {
            MobyFollow *follow = &((FollowingMoby *)particle->data)->follow;

            follow->target = moby;
            follow->oclass = moby->oclass;
            follow->joint = joint;
            follow->width = width;
        }
    }
    return particle;
}
