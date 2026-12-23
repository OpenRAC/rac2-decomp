#include "common.h"

extern float fast_vec_dist(void *, void *);

extern void matrix_from_basis_rows(void *, void *);

extern void copy_matrix3x4(void *, void *);

typedef int Quadword __attribute__((mode(TI)));

/* Finds the joint record closest to the given point and returns its index, also giving back its inverse matrix and position. */
int coll_find_closest_joint_record(void *attachment, void *joint_matrices, int joint_count, void *point, void *axis,
                      void *joint_position, void *inverse_matrix)
{
    struct {
        Quadword v0;
        Quadword v1;
        Quadword matrix[4];
    } local;
    void *lp = &local.v0;
    void *matrix = (char *)lp + 0x20;
    char *joint_matrix;
    int i;
    int best = 0;
    float best_distance = 9999.0f;

    local.v0 = *(Quadword *)point;
    local.v1 = *(Quadword *)axis;
    for (i = 0; i < joint_count; i++) {
        float distance = fast_vec_dist(lp, (char *)joint_matrices + i * 0x40 + 0x30);
        if (distance < best_distance) {
            best_distance = distance;
            best = i;
        }
    }
    joint_matrix = (char *)joint_matrices + (best << 6);
    matrix_from_basis_rows(matrix, joint_matrix);
    copy_matrix3x4(inverse_matrix, matrix);
    qcopy(joint_position, joint_matrix + 0x30);
    return best;
}
