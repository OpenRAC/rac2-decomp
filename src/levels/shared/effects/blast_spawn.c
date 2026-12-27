#include "common.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/collision.h"
#include "game/moby.h"

/* Reconstructed from retail; standalone all-placement checks pass in all three releases.
 * The lead must still verify strict linked builds. */

typedef struct {
    VecQuad v0, v1, v2;
    VecQuad matrix[3];
} BlastSpawnLocal;

extern char *g_blast_moby __attribute__((sda));

/* Creates a blast moby (class 3301) at the given spot, stores its direction, turns it to match
   the surface, and replaces the previous blast moby. */
char *blast_spawn(VecQuad *position, VecQuad *direction)
{
    BlastSpawnLocal local;
    Moby *p = CreateMoby(MOBY_CLASS_BLAST);
    char *data = p->pvars;
    char *basis;
    char *axis;
    char *point;
    float half;
    short header;

    if (p != 0) {
        header = 0xFF;
        p->draw_dist = header;
        p->update_dist = header;
        p->flags |= MOBY_OWN_MATRIX;
        p->state = 0;
        point = p->position;
        *(VecQuad *)point = *position;
        *(VecQuad *)data = *direction;
        basis = p->rot_rows;
        axis = p->rot_rows[2];
        euler_rotation_basis(basis, g_hero.moby->rot);
        gravity_get_up_direction(point, &local.v2, 1);
        vec_scale_to_length(&local.v2, &local.v2, 1.0f);
        FastVecCross(&local.v1, axis, &local.v2);
        half = FastVecDot(axis, &local.v2) * 0.5f;
        FastVecScale(&local.v0, &local.v1, FastSin(half));
        *(float *)((char *)&local.v0 + 12) = FastCos(half);
        quaternion_to_rotation_basis(&local.v0, local.matrix);
        multiply_matrix3x3(basis, local.matrix, basis);
        if (g_blast_moby != 0)
            DeleteMoby(g_blast_moby);
        g_blast_moby = p;
    }
    return p;
}
