#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/particles.h"

extern void part_spawn_masked_debris(char *, int, float *, float, float, float, float, unsigned char);

/* Blows the object up: plays a sound, throws pieces away from the hero and removes the object. */
void dobbo_destroy_with_debris(Moby *object)
{
    Vec4 position, offset, impulse;
    char *origin = object->position;
    SetDeathBits(object, 0, 3);
    PlayMobySound(1, 0, object);
    offset.q = 0;
    offset.f[2] = 0.75f;
    matrix_mul_vec3(&position, &offset, object->rot_rows);
    FastVecAdd(&position, &position, origin);
    part_spawn_explosion_with_sparks(object, &position, -1, 0.333f, 0.0f);
    FastVecSub(&impulse, origin, g_hero.motion.pos);
    impulse.f[2] = 0.0f;
    vec_scale_to_length(&impulse, &impulse, PER_SEC(6));
    part_spawn_masked_debris(object, 0x1F, impulse.f, 3.0f, 6.0f, 3.0f, 6.0f, 255);
    DeleteMoby(object);
}
