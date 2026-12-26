#include "include_asm.h"
#include "names.h"
/* func_00327848: func_00327848 with the turn state in the record (+0x34 flag, +0x38 slack). */
#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct MobySteer2Vars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 pad_18[0x1C];
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ f32 unk_38;
} MobySteer2Vars;

typedef int TI128 __attribute__((mode(TI)));

extern char g_camera_basis_matrix[];

extern float FastVecLength(void *);
extern void vec_scale_to_length(void *, void *, float);
extern void matrix_mul_vec3(void *, void *, char *);
extern float FastVecDot(void *, void *);
extern void FastVecScale(void *, void *, float);
extern void FastVecSub(void *, void *, void *);
extern void FastVecAdd(void *, void *, char *);
extern void FastVecCross(void *, void *, void *);
extern float FastArcSin(float);
extern float FastSin(float);
extern float FastCos(float);
extern void quaternion_to_rotation_basis(void *, void *);
extern void multiply_matrix3x3(void *, void *, void *);

/* Steers the object's heading toward the vector stored in its record: builds the aim vector, measures the angle to the current heading and turns the heading by a tenth of the remainder. */
void moby_steer_heading_to_target(Moby *moby)
{
    float heading[4] __attribute__((aligned(16)));
    float up_part[4] __attribute__((aligned(16)));
    float ahead_point[4] __attribute__((aligned(16)));
    float turn_axis[4] __attribute__((aligned(16)));
    float turn_quat[4] __attribute__((aligned(16)));
    float rotation[12] __attribute__((aligned(16)));
    MobySteer2Vars *pvars = moby->pvars;
    char *up, *basis;
    float cosine;

    heading[0] = pvars->unk_10;
    heading[1] = pvars->unk_14;
    heading[2] = 0.0f;
    heading[3] = 0.0f;
    pvars->unk_34 = 0;
    pvars->unk_38 = pvars->unk_38 * 0.7f;
    if (FastVecLength(heading) != 0.0f) {
        up = moby->rot_rows[2];
        basis = moby->rot_rows;
        vec_scale_to_length(heading, heading, 1.0f);
        matrix_mul_vec3(heading, heading, g_camera_basis_matrix);
        cosine = FastVecDot(heading, up);
        FastVecScale(up_part, up, cosine);
        FastVecSub(heading, heading, up_part);
        vec_scale_to_length(heading, heading, 1.0f);
        vec_scale_to_length(ahead_point, heading, 10.0f);
        FastVecAdd(ahead_point, ahead_point, moby->position);
        FastVecCross(turn_axis, basis, heading);
        if (FastVecLength(turn_axis) == 0.0f)
            qcopy(turn_axis, basis);
        cosine = FastVecDot(basis, heading);
        pvars->unk_38 = 1.0f - cosine;
        if (cosine > 0.75f)
            pvars->unk_34 = 1;
        cosine = 1.5707964f - FastArcSin(cosine);
        cosine = cosine * 0.1f;
        FastVecScale(turn_quat, turn_axis, FastSin(cosine));
        turn_quat[3] = FastCos(cosine);
        quaternion_to_rotation_basis(turn_quat, rotation);
        multiply_matrix3x3(basis, rotation, basis);
    }
}
