#include "structs/particle.h"
#include "structs/moby.h"
#include "vector_math.h"

/* The type's own data, at Particle.data. */
typedef struct {
    Moby *moby; /* 0: offset is a place in the level */
    s32 joint; /* below 0: the moby's position */
    f32 to_camera; /* how far it is drawn towards the camera */
    s16 fades_by_facing; /* it fades as it turns away from the camera */
    s16 spins_with_view;
    f32 offset[4];
} Attachment;

/* The camera block from its eye point on. */
typedef struct {
    f32 eye[4];
    u8 unk_10[0x220];
    f32 matrix[3][4];
} CameraEye;

extern CameraEye g_camera_eye_state;

extern void moby_transform_joint_point(void *moby, int joint, void *out_matrix);
extern void transform_vector(void *out, void *vector, void *matrix);
extern void matrix_mul_vec3(void *out, void *vector, void *matrix);

/* Updates a particle that stays at an offset from a moby or one of its joints, a little towards the camera. It can
   fade when it is on the side away from the camera, and is gone when its time is over or the moby is gone. */
void part_update_moby_attached(Particle *particle)
{
    /* KEPT: the matrix and the vectors share their stack space. */
    union {
        struct {
            float matrix[16];
            float offset[4];
        } joint;
        float v[3][4];
    } work __attribute__((aligned(16)));
    Attachment *attachment = (Attachment *)particle->data;
    Moby *moby;
    float *position; /* KEPT: set from a local of its own in each branch; one variable changes the bytes. */
    float *moby_position;
    float facing;

    if ((particle->timer >= 0) && FastDecTimer(&particle->timer)) {
        part_kill(particle);
        return;
    }
    moby = attachment->moby;
    if (moby) {
        if ((s8)moby->state < 0) {
            part_kill(particle);
            return;
        }
        moby_position = moby->position;
        if (attachment->joint >= 0) {
            float *place = particle->position;

            moby_transform_joint_point(moby, attachment->joint, work.joint.matrix);
            work.joint.matrix[15] = 0;
            transform_vector(work.joint.offset, attachment->offset, work.joint.matrix);
            FastVecAdd(place, &work.joint.matrix[12], work.joint.offset);
            position = place;
            goto pull_to_camera;
        } else {
            float *place = particle->position;

            qcopy(place, moby_position);
            matrix_mul_vec3(work.v[0], attachment->offset, moby->rot_rows);
            FastVecAdd(place, place, work.v[0]);
            position = place;
        }
        if (attachment->spins_with_view) {
            FastVecSub(work.v[1], position, g_camera_eye_state.eye);
            particle->spin = FloatToInt(FastVecDot(work.v[1], g_camera_eye_state.matrix) * 6.0f);
        }
        /* BUG: work.v[1], the way from the camera, is only set by the block above. */
        if (attachment->fades_by_facing) {
            FastVecSub(work.v[2], position, moby_position);
            vec_scale_to_length(work.v[1], work.v[1], 1.0f);
            vec_scale_to_length(work.v[2], work.v[2], 1.0f);
            facing = -FastVecDot(work.v[1], work.v[2]);
            if (facing < 0.0f) {
                particle->color &= 0x05FFFFFF;
            } else {
                particle->color = (particle->color & PARTICLE_RGB)
                                  | (FloatToInt(IntToFloat(((u8 *)&particle->color)[3]) * facing) << 24);
            }
        }
    } else {
        float *place = particle->position;

        qcopy(place, attachment->offset);
        position = place;
    }
pull_to_camera:
    FastVecSub(work.v[0], g_camera_eye_state.eye, position);
    vec_scale_to_length(work.v[0], work.v[0], attachment->to_camera);
    FastVecAdd(position, position, work.v[0]);
}
