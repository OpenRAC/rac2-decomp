#include "common.h"
#include "structs/moby.h"

typedef int TI128 __attribute__((mode(TI)));

typedef struct {
    TI128 v0, v1, v2, v3;
    char pad[0x20];
} Local51C0;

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
extern char *g_mini_nuke_blast_moby __attribute__((sda));
extern char g_hero_moby[];

/* Creates the Mini-Nuke blast object at a position, turns it to face along the given direction, and replaces any earlier blast. */
char *mini_nuke_blast_create(TI128 *position, TI128 *direction)
{
    Local51C0 local;
    Moby *blast = CreateMoby(0xC06 /* moby class 3078 */);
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
        blast->flags |= 0x100;
        blast->state = 0;
        point = blast->position;
        *(TI128 *)point = *position;
        *(TI128 *)data = *direction;
        basis = blast->rot_rows;
        axis = blast->rot_rows[2];
        euler_rotation_basis(basis, *(char **)g_hero_moby + 0xF0);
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
