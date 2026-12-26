#include "include_asm.h"
#include "common.h"
#include "structs/hero.h"

extern float vec_length_xy(char *);
extern float fast_arc_tan(float, float);
extern void transform_vector(void *, void *, char *);

/* Returns the angle of a vector in the current view mode space, turning it first when needed. */
float cam_get_view_space_angle(char *vec)
{
    Hero *hero_base = &g_hero;
    int view_mode = hero_base->gravity_mode;
    float rotated[4] __attribute__((aligned(16)));

    if (view_mode == HERO_GRAVITY_WORLD_DOWN)
        return fast_arc_tan(*(float *)(vec + 8), vec_length_xy(vec));
    if (view_mode < 0)
        return 0.0f;
    if (view_mode >= 3)
        return 0.0f;
    qcopy(rotated, vec);
    transform_vector(rotated, rotated, hero_base->inv_rot_matrix);
    return fast_arc_tan(rotated[2], vec_length_xy((char *)rotated));
}
