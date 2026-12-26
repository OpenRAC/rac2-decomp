#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/moby.h"

extern void SetDeathBits_pal(char *, int, int);
extern unsigned char *SpawnExplosion_pal(void *, int, int, int, int, int, int, int, float, float, int, int, int, void *);
extern void part_spawn_masked_debris_pal(char *, int, float *, unsigned char, float, float, float, float);

/* The func_L09_004050E0 burst with a particle spray (func_PAL_L00_003FB330) in place of the
   area hit, offset 1.0 up. func_PAL_L00_003FB330 returns a pointer; a void prototype puts the
   stack constant 1 ahead of the 20.0f. */
void moby_l06_explode_and_remove_pal(Moby *object)
{
    Vec4 position, offset, impulse;
    char *origin = object->position;
    SetDeathBits_pal(object, 0, 3);
    PlayMobySound(1, 0, object);
    offset.q = 0;
    offset.f[2] = 1.0f;
    matrix_mul_vec3(&position, &offset, object->rot_rows);
    FastVecAdd(&position, &position, origin);
    SpawnExplosion_pal(origin, 0, 0, 0, 0, 10, 20, 0, 0.333f, 20.0f, 1, 0, 0, 0);
    FastVecSub(&impulse, origin, g_hero.motion.pos);
    impulse.f[2] = 0.0f;
    vec_scale_to_length(&impulse, &impulse, 0.120000005f);
    part_spawn_masked_debris_pal(object, 0x1F, impulse.f, 255, 3.0f, 6.0f, 3.0f, 6.0f);
    DeleteMoby(object);
}
