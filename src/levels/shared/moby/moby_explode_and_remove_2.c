#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/audio.h"

extern unsigned char *SpawnExplosion(void *, float, int, int, int, int, int, int, int, int, int, int, void *, float);
extern void part_spawn_masked_debris(char *, int, float *, float, float, float, float, unsigned char);

/* The dobbo_destroy_with_debris burst with a particle spray (SpawnExplosion) in place of the
   area hit, offset 1.0 up. SpawnExplosion returns a pointer; a void prototype puts the
   stack constant 1 ahead of the 20.0f. */
/* Blows the object up: sprays particles, pushes the hero away, then removes the object. */
void moby_explode_and_remove_l06(Moby *object)
{
    Vec4 position, offset, impulse;
    char *origin = object->position;
    SetDeathBits(object, 0, 3);
    PlayMobySound(1, 0, object);
    offset.q = 0;
    offset.f[2] = 1.0f;
    matrix_mul_vec3(&position, &offset, object->rot_rows);
    FastVecAdd(&position, &position, origin);
    SpawnExplosion(origin, 0.333f, 0, 0, 0, 0, 10, 20, 0, 1, 0, 0, 0, 20.0f);
    FastVecSub(&impulse, origin, g_hero.motion.pos);
    impulse.f[2] = 0.0f;
    vec_scale_to_length(&impulse, &impulse, PER_SEC(6));
    part_spawn_masked_debris(object, 0x1F, impulse.f, 3.0f, 6.0f, 3.0f, 6.0f, 255);
    DeleteMoby(object);
}
