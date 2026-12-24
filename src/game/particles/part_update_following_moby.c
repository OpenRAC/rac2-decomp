#include "structs/moby.h"
#include "structs/particle.h"
#include "vector_math.h"

typedef struct {
    Moby *target;
    s32 joint; /* of the target, 0: its position */
    s32 oclass; /* the target's; another moby may have taken its slot */
    f32 width;
} MobyFollow;

/* The type's own data, at Particle.data. The particle is a line from its position to `end`. */
typedef struct {
    f32 end[4]; /* end[3]: the width there (assumed) */
    MobyFollow follow;
} FollowingMoby;

extern void moby_transform_joint_to_world(void *moby, int joint, void *out);

/* Drags a short line behind a moby or one of its joints; its width flickers. It disappears when the moby is gone. */
void part_update_following_moby(Particle *particle)
{
    float to_end[4] __attribute__((aligned(16)));
    MobyFollow *follow = &((FollowingMoby *)particle->data)->follow;
    float width;
    float end_width;

    if ((follow->target == 0) || (follow->target->oclass != follow->oclass)
        || (follow->target->state == MOBY_FREE) || (follow->target->state == MOBY_DELETED)) {
        part_kill(particle);
        return;
    }
    width = follow->width * math_random_float_range(0.5f, 1.0f);
    /* KEPT: a local pointer to the FollowingMoby gives other code. */
    end_width = ((FollowingMoby *)particle->data)->end[3];
    qcopy(to_end, particle->position);
    if (follow->joint > 0) {
        moby_transform_joint_to_world(follow->target, follow->joint, particle->position);
    } else {
        qcopy(particle->position, follow->target->position);
    }
    /* The line is at most 1.5 long. */
    if (1.5f < fast_vec_dist(particle->position, ((FollowingMoby *)particle->data)->end)) {
        FastVecSub(to_end, to_end, particle->position);
        vec_scale_to_length(to_end, to_end, 1.5f);
        FastVecAdd(((FollowingMoby *)particle->data)->end, particle->position, to_end);
    }
    particle->position[3] = width;
    ((FollowingMoby *)particle->data)->end[3] = end_width;
}
