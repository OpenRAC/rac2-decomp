#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/moby.h"

extern void mat_get_euler_angles(void *source, void *angles);


extern int g_spherical_world_l02 __attribute__((sda));
extern unsigned char *SpawnExplosion(void *, float, int, int, int, int, int, int, int, int, int, int, void *, float);
extern void vec_transform_and_set_height(char *, void *, void *, void *, float);
extern void part_spawn_masked_debris(char *, int, float *, float, float, float, float, unsigned char);

/* Spawn the destruction burst and ground impulse, then remove the object. */
void moby_l02_explode_and_remove(Moby *object)
{
    Vec4 position, offset;
    float impulse[4];
    char *origin;
    int colour;

    if (*(short *)(object->pvars + 0x338) != 0)
        mat_get_euler_angles(object->rot_rows, object->rot);
    origin = object->position;
    SetDeathBits(object, 0, 3);
    PlayMobySound(1, 0, object);
    offset.q = 0;
    offset.f[2] = 1.0f;
    matrix_mul_vec3(&position, &offset, object->rot_rows);
    FastVecAdd(&position, &position, origin);
    SpawnExplosion(origin, 0.333f, 0, 0, 0, 0, 10, 20, 0, 1, 0, 0, 0, 20.0f);
    FastVecSub(&impulse, origin, g_hero.motion.pos);
    vec_transform_and_set_height(object, &impulse, &impulse, 0, 0.0f);
    vec_scale_to_length(&impulse, &impulse, PER_SEC(6));
    if (g_spherical_world_l02)
        colour = math_random_int_below(255);
    else
        colour = 255;
    part_spawn_masked_debris(object, colour & 0x1F, impulse, 3.0f, 6.0f, 3.0f, 6.0f, 255);
    DeleteMoby(object);
}
