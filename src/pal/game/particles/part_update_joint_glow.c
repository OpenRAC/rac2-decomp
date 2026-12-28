/* KEPT: built with -frac2-hazard-labels, because retail keeps the branch label of the alpha limit
   on its mtc1 hazard nop (docs/build/compiler-notes.md, "Labels on hazard nops"). */
#include "common.h"
#include "pal_units.h"
#include "structs/camera.h"
#include "structs/particle.h"
#include "structs/moby.h"
#include "vector_math.h"

/* The type's own data, at Particle.data. */
typedef struct {
    Moby *owner;
    f32 alpha; /* 0 to 1 */
    f32 turn; /* 1 is a whole turn */
    s16 picture; /* 0 to 15 */
    s16 joint; /* of the owner, -1: it stays where it is */
    f32 alpha_step;
    f32 to_camera; /* distance from the joint, goes to 1 */
} JointGlow;

#define FULL_SIZE 159600.0f

extern CameraSystem g_camera;
extern u8 *g_part_tex_joint_glow_table; /* 16 pictures */

/* Updates a glow that sticks to a joint of its owner: it goes to its full size, turns, and gets brighter and then
   darker until it is gone. */
void part_update_joint_glow_pal(Particle *particle)
{
    JointGlow *glow;
    float joint_position[4] __attribute__((aligned(16)));
    float to_camera[4] __attribute__((aligned(16)));

    if (particle == 0) {
        return;
    }
    glow = (JointGlow *)particle->data;
    if (FastDecTimer(&particle->timer) || (glow->owner == 0) || ((s8)glow->owner->state < 0)) {
        part_kill(particle);
        return;
    }
    glow->picture = (glow->picture + 1) & 15;
    if (particle->size < FULL_SIZE) {
        particle->size += PAL_SPEED(3989.9998f);
        if (particle->size > FULL_SIZE) {
            particle->size = FULL_SIZE;
        }
    } else if (particle->size > FULL_SIZE) {
        particle->size -= PAL_SPEED(15959.999f);
        if (particle->size < FULL_SIZE) {
            particle->size = FULL_SIZE;
        }
    }
    glow->turn += PAL_SPEED(0.001f);
    particle->spin = FloatToInt(glow->turn * 255.0f);
    particle->texture = g_part_tex_joint_glow_table[glow->picture];
    if ((particle->size <= FULL_SIZE) || (glow->alpha_step > 0.0f)) {
        glow->alpha += glow->alpha_step;
    }
    /* KEPT: the two cases differ only in their limit, but one statement for both changes the bytes. */
    if (particle->size <= FULL_SIZE) {
        if (glow->alpha > 0.3f) {
            glow->alpha_step = -glow->alpha_step;
            glow->alpha += glow->alpha_step;
        } else if (glow->alpha < 0.0f) {
            part_kill(particle);
            return;
        }
    } else {
        if (glow->alpha > 0.15f) {
            glow->alpha_step = -glow->alpha_step;
            glow->alpha += glow->alpha_step;
        } else if (glow->alpha < 0.0f) {
            part_kill(particle);
            return;
        }
    }
    particle->color = (particle->color & PARTICLE_RGB) + (FloatToInt(glow->alpha * 256.0f) << 24);
    glow->to_camera += (1.0f - glow->to_camera) * PAL_SPEED(0.175f);
    if (glow->joint != -1) {
        moby_transform_joint_to_world(glow->owner, glow->joint, joint_position);
        FastVecSub(to_camera, g_camera.pos, joint_position);
        vec_scale_to_length(to_camera, to_camera, glow->to_camera);
        FastVecAdd(particle->position, joint_position, to_camera);
    }
}
