#include "common.h"
#include "pal_units.h"
#include "game/math.h"
#include "vector_math.h"

#include "structs/moby.h"
#include "pvars/destructible_machine.h"

/* The private data of the object, as far as this file uses it. */

extern float g_ring_spin_speed_x __attribute__((sda));
extern float g_ring_spin_speed_y;
extern float g_ring_spin_speed_z;
extern void moby_init_between_points(u8 *, void *, void *);

/* Turns the owner's three angles by the level's step, then walks the owner's eight records:
   each gets a fresh object, scaled and blended against the owner's own axes. `axes` is the
   scratch area euler_rotation_basis fills; its first vector is the one the objects are given. */
void object_ring_spin_update_pal(Moby *moby)
{
    float axes[12];
    float v0[4];
    float v1[4];
    DestructibleMachineVars *vars = moby->pvars;
    char *point_ptr = vars->directions;
    char *obj_ptr = vars->effects;
    char *center = moby->position;
    float step = PAL_SPEED(DEG_PER_SEC(1));
    float one = 1.0f;
    int i;

    *(float *)((char *)(vars) + 0x120) = FastAddRotations(vars->unk_120[0], g_ring_spin_speed_x * step);
    *(float *)((char *)(vars) + 0x124) = FastAddRotations(vars->unk_120[1], g_ring_spin_speed_y * step);
    vars->unk_120[2] = FastAddRotations(vars->unk_120[2], g_ring_spin_speed_z * step);
    euler_rotation_basis(axes, vars->unk_120);
    for (i = 7; i >= 0; i--) {
        matrix_mul_vec3(v0, point_ptr, axes);
        point_ptr += 0x10;
        FastVecScale(v0, v0, 3.0f);
        FastVecScale(v1, v0, PER_SEC(200));
        FastVecAdd(v0, v0, center);
        FastVecAdd(v1, v1, center);
        v0[3] = one;
        v1[3] = 2.0f;
        moby_init_between_points(*(u8 **)obj_ptr, v0, v1);
        obj_ptr += 4;
    }
}
