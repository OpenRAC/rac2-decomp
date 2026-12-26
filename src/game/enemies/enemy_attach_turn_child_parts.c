#include "common.h"
#include "game/math.h"
#include "game/moby.h"
#include "vector_math.h"
/* enemy_attach_turn_child_parts: euler_rotation_basis takes (out, in): the angle is the third word of a zeroed
 * euler vector, from which it builds the rotation matrix (the old draft passed the angle
 * as a float argument). The two children are re-read through the cursor at each use,
 * and the position copy is qcopy(). */
#include "structs/vector.h"

extern void part_spawn_drifting_puff_pair(void *, int, void *);

/* Attaches the two child parts to their parent, turns them by the given angle and sometimes puffs out a small effect at each one. */
void enemy_attach_turn_child_parts(float angle, char *parent, char **children, int randomize, void *effect)
{
    char rotation[0x30] __attribute__((aligned(16)));
    Vec4 euler;
    Vec4 position;
    int i;

    euler.q = 0;
    euler.f[2] = angle;
    euler_rotation_basis(rotation, &euler);
    for (i = 1; i >= 0; i--) {
        moby_copy_joint_transform_to_object(parent, *children, (unsigned char)(*children)[0xBC], 0);
        multiply_matrix3x3(*children + 0xC0, *children + 0xC0, rotation);
        if (randomize != 0 && math_random_int_below(6) == 0) {
            qcopy(&position, *children + 0x10);
            part_spawn_drifting_puff_pair(&position, 1, effect);
        }
        children++;
    }
}
