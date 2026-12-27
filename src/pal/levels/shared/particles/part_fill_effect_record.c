#include "common.h"
#include "vector_math.h"
#include "game/render.h"

#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
extern Moby *g_moby_pool_start_l08 __attribute__((sda));
extern Moby *g_moby_pool_start_l08 __attribute__((sda));

/* Fills a sound/effect record with the owner object, its position and two speeds. Returns -1 if the owner has no usable data. */
s32 part_fill_effect_record_pal(Moby *owner, s32 value_a, s32 value_b, u8 *out, f32 speed_a, f32 speed_b) {
    MobyClass *definition;
    if (owner == 0)
        return -1;
    definition = owner->pclass;
    if ((unsigned char *)definition == 0)
        return -1;
    if ((s32)definition->sounds == 0)
        return -1;
    *(u32 *)(out + 0x1C) = (u32)owner;
    *(f32 *)(out + 0x14) = speed_b * 0.020000001f;
    *(f32 *)(out + 0x10) = speed_a * 0.020000001f;
    vec_copy(out, owner->position);
    *(s32 *)(out + 0x18) = value_b;
    *(s32 *)(out + 0x20) = value_a;
    return 1;
}
