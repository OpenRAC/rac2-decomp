#include "common.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "game/audio.h"

extern char *SpawnExplosion(void *p, int a1, int a2, int a3, int a4, int a5, int a6, int a7,
                          float f1, float f2, int s1, int s2, int s3, int s4);

/* Plays the death sound and explosion for the object, then removes it (PAL). */
void moby_destroy_with_explosion_pal(Moby *object)
{
    PlayMobySound(2, 0, object);
    SetDeathBits(object, 0, 3);
    SpawnExplosion(object->position, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 1,
                  1.0f, 20.0f, 1, 1, 0, 0);
    DeleteMoby(object);
}

