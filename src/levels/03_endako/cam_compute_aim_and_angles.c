#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct EndakoCamComputeVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
} EndakoCamComputeVars;

typedef int L03_2518Quad __attribute__((mode(TI)));

/* The camera's 128-byte matrices, reloaded through an absolute macro access each time. */
extern char *g_linked_effect_records[] __attribute__((sda));
extern char g_camera_pose_buffer[];

extern void FastVecSub(void *, void *, void *);
extern void matrix_mul_vec3(void *, void *, void *);
extern float vec_distance_xy(void *, void *);
extern void transform_vector(void *, void *, void *);
extern void vec_clear_128(void *);
extern f32 vec_length_xy(void *);
extern float fast_arc_tan(float, float);

/* Works out where the moby should aim and which angles it needs to face a target seen through the camera. */
void cam_compute_aim_and_angles(Moby *self, f32 *aim, f32 *angles)
{
    f32 rel[4] __attribute__((aligned(16)));
    f32 tilt[4] __attribute__((aligned(16)));
    f32 dir[4] __attribute__((aligned(16)));
    EndakoCamComputeVars *state = self->pvars;
    f32 near;
    f32 x;

    FastVecSub(rel, g_hero.motion.pos, g_linked_effect_records[0] + state->unk_04 * 128 + 0x30);
    matrix_mul_vec3(rel, rel, g_linked_effect_records[0] + state->unk_04 * 128 + 0x40);
    near = 0.5f - vec_distance_xy(g_hero.motion.pos, g_camera_pose_buffer) * 0.0625f;
    if (near < 0.0f)
        near = 0.0f;
    x = rel[0] - near;
    if (1.0f < x)
        x = 1.0f;
    else if (x < -1.0f)
        x = -1.0f;
    *(L03_2518Quad *)tilt = 0;
    tilt[0] = x;
    tilt[3] = 1.0f;
    transform_vector(aim, tilt, g_linked_effect_records[0] + state->unk_04 * 128);
    vec_clear_128(angles);
    qcopy(rel, g_hero.motion.pos);
    rel[2] = self->position[2];
    FastVecSub(dir, rel, aim);
    dir[2] += 2.0f;
    angles[1] = -fast_arc_tan(vec_length_xy(dir), dir[2]);
    angles[2] = fast_arc_tan(dir[0], dir[1]);
}
