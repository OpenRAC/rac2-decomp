#include "common.h"
#include "pal_units.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern float F213135aa_FUN_002A7878(float a, float b);
extern void F213135aa_FUN_002833F0(char *a, char *b);
extern void F213135aa_FUN_00282F20(char *a, char *b, float f);
extern void F213135aa_FUN_00282CF0(char *a, char *b, char *c);
extern void F213135aa_FUN_00282DD8(char *a, char *b, char *c);
extern void F213135aa_FUN_002AB668(char *a, char *b, float f);
extern Vec4f g_surface_grid_height_points[];

/* Starts a pickup flying toward a target object, with a random sideways and upward kick. */
int pickup_start_fly_to_target_pal(Moby *obj, char *obj2, float x, float y)
{
    Vec4f m0, m1, m2;
    char *s1;
    char *s3;

    s1 = obj->pvars;
    if (obj->state == 4)
        return 0;
    if (x == 0.0f)
        x = F213135aa_FUN_002A7878(-30.0f, 30.0f) * DEG(1);
    if (y == 0.0f)
        y = F213135aa_FUN_002A7878(0.0f, 30.0f) * DEG(1);
    s3 = s1 + 32;
    if (obj->state == 3) {
        F213135aa_FUN_002833F0((char *)&m0, s1 + 16);
        F213135aa_FUN_00282F20(s3, (char *)&m2, PAL_SPEED(PER_SEC(8)));
    }
    *(float *)(s1 + 0x64) = 0.0f;
    *(float *)(s1 + 0x4C) = x;
    *(float *)(s1 + 0x48) = y;
    *(char **)(s1 + 0x60) = obj2;
    F213135aa_FUN_00282CF0((char *)&m1, obj2 + 16, obj->position);
    s1 = s1 + 48;
    F213135aa_FUN_00282DD8((char *)&m0, s3, (char *)&m1);
    F213135aa_FUN_00282F20(s1, (char *)&m0, 1.0f);
    F213135aa_FUN_002AB668(s1, s1, PAL_SPEED(PER_SEC(DEG(720))));
    obj->state = 4;
    return 1;
}
