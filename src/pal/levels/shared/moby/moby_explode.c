#include "common.h"
#include "pal_units.h"
#include "moby_classes.h"
#include "structs/impact.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/audio.h"

extern void DeleteMoby(void *);
extern Impact *moby_get_hit(void *a0, int a1, int a2);
extern void part_spawn_explosion_with_sparks_pal(void *a0, void *a1, int a2, float f12, float f13);
extern void part_spawn_masked_debris_pal(void *a0, int a1, void *a2, unsigned char a3,
                           float f12, float f13, float f14, float f15);
extern void DeleteMoby(void *object);

/* Blows the object up: plays a random sound, adds an effect and a burst of sparks, then removes it. (PAL copy) */
void moby_explode_pal(u8 *moby, int arg1, int arg2) {
    Moby *obj = moby;
    Impact *target;
    int soundBase;
    int soundId;
    float offset[4];

    target = moby_get_hit(moby, -1, 0);
    if (target == 0)
        return;
    if (obj->oclass == MOBY_CLASS_TRIGGER_EXPLOSION) {
        soundBase = 0xB;
        soundId = 0xF7F;
    } else {
        soundBase = 0xC;
        soundId = 0xE0B;
    }
    snd_play_from_class_bank(soundBase + math_random_int_below(3), 0, obj, soundId);
    part_spawn_explosion_with_sparks_pal(obj, obj->position, -1, 2.0f, 13.0f);
    PlayMobySound(0, 0, obj);
    vec_scale_to_length(offset, target->push, PAL_SPEED(PER_SEC(14)));
    part_spawn_masked_debris_pal(obj, 3, offset, 0xFF, 3.0f, 6.0f, 3.0f, 6.0f);
    DeleteMoby(obj);
}
