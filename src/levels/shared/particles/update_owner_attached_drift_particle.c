#include "structs/moby.h"
#include "structs/particle.h"
#include "structs/particles/moby_attached.h"
#include "vector_math.h"

extern void moby_transform_joint_point(void *moby, int joint, void *matrix); /* gives the joint's matrix */

/* The camera state, from its position on. */
typedef struct {
    f32 position[4];
    u8 unk_10[0x220];
    f32 direction[4]; /* where it looks (assumed) */
} CameraEye;

extern CameraEye g_camera_l00_position[];

/* Keeps a particle at a joint of its moby, beside the moby, or at a place in the level, and draws it a little towards
   the camera. */
void UpdateOwnerAttachedDriftParticle(Particle *particle)
{
    union {
        struct {
            f32 matrix[4][4];
            f32 offset[4];
        } joint;
        f32 v[3][4];
    } work __attribute__((aligned(16)));
    Attachment *attached = (Attachment *)particle->data;
    Moby *moby;
    f32 *position;
    f32 *moby_position;
    float facing;

    if ((particle->timer >= 0) && FastDecTimer(&particle->timer)) {
        part_kill(particle);
        return;
    }
    moby = attached->moby;
    if (moby) {
        if ((s8)moby->state < 0) {
            part_kill(particle);
            return;
        }
        moby_position = moby->position;
        if (attached->joint >= 0) {
            f32 *place = particle->position;

            moby_transform_joint_point(moby, attached->joint, work.joint.matrix);
            work.joint.matrix[3][3] = 0;
            transform_vector(work.joint.offset, attached->offset, work.joint.matrix);
            FastVecAdd(place, work.joint.matrix[3], work.joint.offset);
            position = place;
            goto to_camera;
        } else {
            f32 *place = particle->position;

            qcopy(place, moby_position);
            matrix_mul_vec3(work.v[0], attached->offset, moby->rot_rows);
            FastVecAdd(place, place, work.v[0]);
            position = place;
        }
        if (attached->spins_with_view) {
            FastVecSub(work.v[1], position, g_camera_l00_position->position);
            particle->spin = FloatToInt(FastVecDot(work.v[1], g_camera_l00_position->direction) * 6.0f);
        }
        if (attached->fades_by_facing) {
            /* BUG: work.v[1] is only set when spins_with_view is on too. */
            FastVecSub(work.v[2], position, moby_position);
            vec_scale_to_length(work.v[1], work.v[1], 1.0f);
            vec_scale_to_length(work.v[2], work.v[2], 1.0f);
            facing = -FastVecDot(work.v[1], work.v[2]);
            if (facing < 0.0f) {
                particle->color &= 0x05000000 | PARTICLE_RGB;
            } else {
                particle->color = (particle->color & PARTICLE_RGB) |
                    (FloatToInt(IntToFloat(((u8 *)&particle->color)[3]) * facing) << 24);
            }
        }
    } else {
        f32 *place = particle->position;

        qcopy(place, attached->offset);
        position = place;
    }
to_camera:
    FastVecSub(work.v[0], g_camera_l00_position->position, position);
    vec_scale_to_length(work.v[0], work.v[0], attached->to_camera);
    FastVecAdd(position, position, work.v[0]);
}
