#include "structs/particle.h"
#include "structs/moby.h"
#include "vector_math.h"

/* The type's own data, at Particle.data. */
typedef struct {
    Moby *moby;
    f32 alpha; /* 1 is full */
    f32 turn; /* 1 is a whole turn */
    s16 picture; /* of the 16 in the animation */
    s16 joint;
    f32 alpha_step; /* added to the alpha each frame */
    f32 to_camera; /* how far it is drawn towards the camera; goes to 1 */
} JointGlow;

#define GLOW_SIZE 159600.0f

extern char g_camera_eye_state[];
extern u8 *g_part_tex_following_glow_table;

extern void moby_transform_joint_to_world(void *moby, int joint, void *out);

/* Updates an animated glow on a joint of a moby: it goes to its normal size, and its alpha rises to a limit and falls
   again. It is gone when that is below 0, or when the moby is gone.
   Corresponds to RAC1's update_animated_source_attached_fade_in_out_effect_particle. */
void part_update_joint_following_glow(Particle *particle)
{
    JointGlow *glow;
    float joint_position[4];
    float to_camera[4];
    float alpha;
    float limit;

    if (!particle) {
        return;
    }
    glow = (JointGlow *)particle->data;
    if (FastDecTimer(&particle->timer) || !glow->moby || ((s8)glow->moby->state < 0)) {
        part_kill(particle);
        return;
    }
    glow->picture = (glow->picture + 1) & 15;
    if (particle->size < GLOW_SIZE) {
        particle->size += 3989.9998f;
        if (particle->size > GLOW_SIZE) {
            particle->size = GLOW_SIZE;
        }
    } else if (particle->size > GLOW_SIZE) {
        particle->size -= 15959.999f;
        if (particle->size < GLOW_SIZE) {
            particle->size = GLOW_SIZE;
        }
    }
    glow->turn += 0.001f;
    particle->spin = FloatToInt(glow->turn * 255.0f);
    particle->texture = g_part_tex_following_glow_table[glow->picture];

    /* While the glow is too big, its alpha only falls, and has a lower limit. */
    if ((particle->size <= GLOW_SIZE) || (glow->alpha_step > 0.0f)) {
        glow->alpha += glow->alpha_step;
    }
    if (particle->size <= GLOW_SIZE) {
        alpha = glow->alpha;
        limit = 0.3f;
    } else {
        alpha = glow->alpha;
        limit = 0.15f;
    }
    if (!(limit < alpha)) {
        if (alpha < 0.0f) {
            part_kill(particle);
            return;
        }
    } else {
        glow->alpha_step = -glow->alpha_step;
        glow->alpha = alpha + glow->alpha_step;
    }
    particle->color = (particle->color & PARTICLE_RGB) + (FloatToInt(glow->alpha * 256.0f) << 24);
    glow->to_camera += (1.0f - glow->to_camera) * 0.175f;
    moby_transform_joint_to_world(glow->moby, glow->joint, joint_position);
    FastVecSub(to_camera, g_camera_eye_state, joint_position);
    vec_scale_to_length(to_camera, to_camera, glow->to_camera);
    FastVecAdd(particle->position, joint_position, to_camera);
}
