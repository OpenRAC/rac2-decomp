#include "common.h"
#include "structs/moby.h"

/* Reconstructed from retail; standalone all-placement checks pass in all three releases.
 * The lead must still verify strict linked builds. */
typedef int TI128 __attribute__((mode(TI)));

typedef struct {
    TI128 v0, v1, v2;
    TI128 matrix[3];
} LocalF3E0;

extern void euler_rotation_basis(void *, void *);
extern void gravity_get_up_direction(void *, void *, int);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecCross(void *, void *, void *);
extern float FastVecDot(void *, void *);
extern float FastSin(float);
extern void FastVecScale(void *, void *, float);
extern float FastCos(float);
extern void quaternion_to_rotation_basis(void *, void *);
extern void multiply_matrix3x3(void *, void *, void *);
extern void DeleteMoby(void *);
extern char *g_blast_moby __attribute__((sda));
extern char g_hero_moby[];

/* Creates a blast moby (class 3301) at the given spot, stores its direction, turns it to match
   the surface, and replaces the previous blast moby. */
char *blast_spawn(TI128 *position, TI128 *direction)
{
    LocalF3E0 local;
    Moby *p = CreateMoby(0xCE5 /* moby class 3301 */);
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
        p->flags |= 0x100;
        p->state = 0;
        point = p->position;
        *(TI128 *)point = *position;
        *(TI128 *)data = *direction;
        basis = p->rot_rows;
        axis = p->rot_rows[2];
        euler_rotation_basis(basis, *(char **)g_hero_moby + 0xF0);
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
