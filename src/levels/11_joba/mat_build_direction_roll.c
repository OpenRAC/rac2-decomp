#include "common.h"

extern void set_identity_matrix(void *m);
extern float fast_arc_tan(float, float);
extern void euler_to_matrix(void *m, void *angles);
extern void transform_vector(void *dst, void *src, void *m);
extern void euler_to_matrix_ee(void *m, void *angles);
extern void multiply_matrix(void *dst, void *a, void *b);
extern void matrix_from_basis_rows(void *dst, void *src);
extern void copy_matrix3x4(void *dst, void *src);

/* Builds a rotation matrix that points along a direction and then turns by a roll angle. */
void mat_build_direction_roll(void *out, float *dir, float roll)
{
    float combined[16];
    float yaw_matrix[16];
    float pitch_matrix[16];
    float roll_matrix[16];
    float angles[4];
    float direction[4] __attribute__((aligned(16)));

    qcopy(direction, dir);
    set_identity_matrix(combined);
    angles[2] = -fast_arc_tan(direction[0], direction[1]);
    angles[0] = 0;
    angles[1] = 0;
    euler_to_matrix(yaw_matrix, angles);
    transform_vector(direction, direction, yaw_matrix);
    angles[1] = -fast_arc_tan(direction[2], direction[0]);
    angles[0] = 0;
    angles[2] = 0;
    euler_to_matrix_ee(pitch_matrix, angles);
    transform_vector(direction, direction, pitch_matrix);
    angles[2] = roll;
    angles[0] = 0;
    angles[1] = 0;
    euler_to_matrix_ee(roll_matrix, angles);
    multiply_matrix(combined, yaw_matrix, combined);
    multiply_matrix(combined, pitch_matrix, combined);
    multiply_matrix(combined, roll_matrix, combined);
    matrix_from_basis_rows(pitch_matrix, pitch_matrix);
    multiply_matrix(combined, pitch_matrix, combined);
    matrix_from_basis_rows(yaw_matrix, yaw_matrix);
    multiply_matrix(combined, yaw_matrix, combined);
    qcopy(direction, dir);
    transform_vector(direction, direction, combined);
    copy_matrix3x4(out, combined);
}
