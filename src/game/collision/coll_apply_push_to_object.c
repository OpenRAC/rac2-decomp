#include "include_asm.h"
#include "common.h"

#ifndef RAC2_T_V4_002AD6F0
#define RAC2_T_V4_002AD6F0
typedef int Quadword __attribute__((mode(TI)));
#endif

typedef struct { char pad[64]; } Matrix64;

extern void euler_to_matrix(char *dst, char *src);
extern void matrix_from_basis_rows(char *dst, char *src);
extern void multiply_matrix(char *a, char *b, char *c);
extern void mat_get_euler_angles(char *a, char *b);

extern void matrix_mul_vec3(char *a, char *b, char *c);
extern void FastVecAdd(char *dst, char *a, char *b);
extern void copy_matrix_rotation(char *dst, char *src);
extern void vec_clamp_length(char *vec, float x);
extern char *moby_get_private_value_2(char *a);
extern int moby_get_attachment_rotation_angles(char *unused, char *obj, char *arg2, char *arg3, char *arg4, char *arg5);
extern char *g_hero_moby;

/* Places a moby that rides a carrier moby: turns its position and rotation relative to the
   carrier into world space. With carrier flag bit 2 it also adds the carrier's vector at +0x10
   (probably its movement this frame) and recomputes the relative values. Returns 0 if the
   carrier has no attachment info. */
int coll_apply_push_to_object(char *rider, char *carrier, char *local_position, char *local_rotation, char *out_position, char *out_rotation)
{
    char carrier_matrix[64];
    char local_matrix[64];
    char carry[16];
    char *info;

    info = moby_get_private_value_2(carrier);
    if (info == 0)
        return 0;
    if (*(int *)(info + 60) & 0x40)
        euler_to_matrix(carrier_matrix, carrier + 240);
    else
        copy_matrix_rotation(carrier_matrix, carrier + 192);
    matrix_mul_vec3(out_position, local_position, carrier_matrix);
    FastVecAdd(out_position, out_position, carrier + 16);
    euler_to_matrix(local_matrix, local_rotation);
    multiply_matrix(local_matrix, carrier_matrix, local_matrix);
    mat_get_euler_angles(local_matrix, out_rotation);
    if (*(int *)(info + 60) & 4) {
        FastVecAdd(out_position, out_position, info + 16);
        moby_get_attachment_rotation_angles(rider, carrier, out_position, out_rotation, local_position, local_rotation);
        return 1;
    }
    if (rider == g_hero_moby)
        return 1;
    if ((unsigned char)rider[0x22] < (unsigned char)carrier[0x22]) {
        qcopy(carry, info + 16);
        vec_clamp_length(carry, 1.0f);
        FastVecAdd(out_position, out_position, carry);
    }
    return 1;
}

/* Records how a carrier moved in its attachment info: the change from old_rotation to rotation
   as Euler angles at +0, the movement at +0x10 and, when flag bit 1 at +0x3C is set,
   old_rotation at +0x20. */
void mat_combine_and_store(void *info, void *movement, void *old_rotation, void *rotation)
{
    Matrix64 old_matrix, old_inverse, new_matrix, delta_matrix;
    Quadword *field;

    euler_to_matrix((char *)&old_matrix, (char *)old_rotation);
    matrix_from_basis_rows((char *)&old_inverse, (char *)&old_matrix);
    euler_to_matrix((char *)&new_matrix, (char *)rotation);
    multiply_matrix((char *)&delta_matrix, (char *)&old_inverse, (char *)&new_matrix);
    mat_get_euler_angles((char *)&delta_matrix, (char *)info);
    if (*(int *)((char *)info + 0x3C) & 2) {
        field = (Quadword *)((char *)info + 0x20);
        *field = *(Quadword *)old_rotation;
    }
    field = (Quadword *)((char *)info + 0x10);
    *field = *(Quadword *)movement;
}

extern void FastVecCross(float *dst, float *a, float *b);
extern void vec_scale_to_length(float *dst, float *src, float scale);
extern float FastVecDot(float *a, float *b);
extern float FastVecLength(float *a);
extern float math_fast_angle_helper(float x);
extern float math_fast_sin_or_cos_b(float x);
extern float math_fast_sin_or_cos_a(float x);
extern void FastVecScale(float *dst, float *src, float scale);
extern void vec_rotate_by_quaternion(float *dst, float *a, float *b);

/* Builds a rotation that turns one direction toward another by a given fraction. */
void mat_build_rotation_toward_vector(float *dst, float *a, float *b, int normalized, float scale)
{
    float axis[4];
    float dot;
    float len;
    float angle;

    FastVecCross(axis, b, a);
    vec_scale_to_length(axis, axis, 1.0f);
    dot = FastVecDot(a, b);
    if (normalized == 0) {
        len = FastVecLength(a) * FastVecLength(b);
        if (len == 0.0f) {
            qcopy(dst, a);
            return;
        }
        dot /= len;
    }
    angle = (1.5707964f - math_fast_angle_helper(dot)) * (scale * 0.5f);
    FastVecScale(axis, axis, math_fast_sin_or_cos_b(angle));
    axis[3] = math_fast_sin_or_cos_a(angle);
    vec_rotate_by_quaternion(dst, a, axis);
}

