#include "structs/particle.h"
#include "structs/moby.h"
#include "vector_math.h"

/* The type's own data, at Particle.data. */
typedef struct {
    Moby *target;
    s16 timer; /* frames left */
    s16 joint; /* of the target, -1: its position */
    s32 duration; /* what timer started with */
    s32 alpha;
} TargetFollow;

extern void moby_transform_joint_to_world(void *moby, int joint, void *out);
extern char g_camera_eye_state[];

/* Keeps an effect on its target, or on one of the target's joints, a little towards the camera.
   It fades with its timer and is removed when the timer runs out or the target is gone. */
void part_update_target_following(Particle *particle)
{
    TargetFollow *follow;
    float joint_position[4] __attribute__((aligned(16)));
    float to_camera[4] __attribute__((aligned(16)));

    if (particle == 0) {
        return;
    }
    follow = (TargetFollow *)particle->data;
    if (FastDecTimer(&follow->timer) || (follow->target == 0) || ((s8)follow->target->state < 0)) {
        part_kill(particle);
        return;
    }
    /* BUG: it fades out in the last fifth, but starts at 3/5 of its alpha, as if that was a third. */
    if (follow->timer < follow->duration / 5) {
        particle->color = (particle->color & PARTICLE_RGB)
                          + ((follow->alpha * follow->timer) / (follow->duration / 3) << 24);
    }
    if (follow->joint == -1) {
        qcopy(particle->position, follow->target->position);
    } else {
        moby_transform_joint_to_world(follow->target, follow->joint, joint_position);
        FastVecSub(to_camera, g_camera_eye_state, joint_position);
        vec_scale_to_length(to_camera, to_camera, 0.4f);
        FastVecAdd(particle->position, joint_position, to_camera);
    }
}
