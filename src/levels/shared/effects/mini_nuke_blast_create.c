#include "common.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/collision.h"
#include "game/moby.h"


typedef struct {
    VecQuad v0, v1, v2, v3;
    char pad[0x20];
} MiniNukeBlastCreateLocal;

extern char *g_mini_nuke_blast_moby __attribute__((sda));

/* Creates the Mini-Nuke blast object at a position, turns it to face along the given direction, and replaces any earlier blast. */
char *mini_nuke_blast_create(VecQuad *position, VecQuad *direction)
{
    MiniNukeBlastCreateLocal local;
    Moby *blast = CreateMoby(MOBY_CLASS_MINI_NUKE_BLAST);
    char *data = blast->pvars;
    char *basis;
    char *axis;
    char *point;
    float half;
    short header;

    if (blast != 0) {
        header = 0xFF;
        blast->draw_dist = header;
        blast->update_dist = header;
        blast->flags |= MOBY_OWN_MATRIX;
        blast->state = 0;
        point = blast->position;
        *(VecQuad *)point = *position;
        *(VecQuad *)data = *direction;
        basis = blast->rot_rows;
        axis = blast->rot_rows[2];
        euler_rotation_basis(basis, g_hero.moby->rot);
        gravity_get_up_direction(point, &local.v2, 1);
        vec_scale_to_length(&local.v2, &local.v2, 1.0f);
        FastVecCross(&local.v1, axis, &local.v2);
        half = FastVecDot(axis, &local.v2) * 0.5f;
        FastVecScale(&local.v0, &local.v1, FastSin(half));
        *(float *)((char *)&local.v0 + 12) = FastCos(half);
        quaternion_to_rotation_basis(&local.v0, &local.v3);
        multiply_matrix3x3(basis, &local.v3, basis);
        if (g_mini_nuke_blast_moby != 0)
            DeleteMoby(g_mini_nuke_blast_moby);
        g_mini_nuke_blast_moby = blast;
    }
    return blast;
}
