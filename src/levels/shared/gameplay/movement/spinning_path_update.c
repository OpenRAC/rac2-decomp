#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"

extern void euler_rotation_basis(void *, void *);
extern void multiply_matrix3x3(void *, void *, void *);
extern void gravity_get_up_direction(void *, void *, int);
extern void vec_negate_and_forward(void *, void *, int);

/* Turns the object's frame (a three-row rotation) by a small fixed angle about z, then places it from the
   state's +0x10 block. */
/* Per-frame update for moby class 3644: slowly turns the object and places it on its path. */
void spinning_path_update(Moby *object)
{
    u8 *state = object->pvars;
    float angles[4] __attribute__((aligned(16)));
    float matrix[12] __attribute__((aligned(16)));

    qzero(angles);
    angles[2] = 0.018907737f;
    euler_rotation_basis(matrix, angles);
    multiply_matrix3x3(object->rot_rows, object->rot_rows, matrix);
    gravity_get_up_direction(object->position, state + 0x10, 0);
    vec_negate_and_forward(object->rot_rows, state + 0x10, 0);
}
