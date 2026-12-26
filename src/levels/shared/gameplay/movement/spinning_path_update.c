#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "game/math.h"
#include "game/collision.h"

/* Turns the object's frame (a three-row rotation) by a small fixed angle about z, then places it from the
   state's +0x10 block. */
/* Per-frame update for moby class 3644: slowly turns the object and places it on its path. */
void spinning_path_update(Moby *object)
{
    u8 *state = object->pvars;
    float angles[4] __attribute__((aligned(16)));
    float matrix[12] __attribute__((aligned(16)));

    qzero(angles);
    angles[2] = PER_SEC(DEG(65));
    euler_rotation_basis(matrix, angles);
    multiply_matrix3x3(object->rot_rows, object->rot_rows, matrix);
    gravity_get_up_direction(object->position, state + 0x10, 0);
    vec_negate_and_forward(object->rot_rows, state + 0x10, 0);
}
