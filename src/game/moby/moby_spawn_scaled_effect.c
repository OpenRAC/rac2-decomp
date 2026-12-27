#include "common.h"
#include "structs/moby.h"
#include "moby_classes.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/gameplay.h"


/* moby_spawn_scaled_effect in its own unit (flags in config/cflags.txt: -O2 -G0 -ffunction-sections -frac2-qcopy). */


extern Moby *CreateMoby(int id);
extern void moby_copy_hero_light(void *object);
extern void refresh_moby_spatial_bounds(void *object);

typedef struct {
    char pad0[0x10];
    VecQuad data;
    char pad20[0x0C];
    float scale;
    unsigned char byte30;
    unsigned short half32;
    char pad34[0xC4];
    float valueF8;
} MobyScaledEffectObject;

/* Creates an effect object at the given spot, scaled by the given amount, with a random value set on it. */
void *moby_spawn_scaled_effect(VecQuad *data, float scale)
{
    MobyScaledEffectObject *object = (MobyScaledEffectObject *)CreateMoby(MOBY_CLASS_BURST);

    if (object != 0) {
        moby_copy_hero_light(object);
        set_moby_color(object, 0x28, 0x28, 0x46);
        object->scale = object->scale * scale;
        object->byte30 = 0xFF;
        object->half32 = 0x40;
        object->data = *data;
        object->valueF8 = math_random_angle();
        refresh_moby_spatial_bounds(object);
    }
    return object;
}
