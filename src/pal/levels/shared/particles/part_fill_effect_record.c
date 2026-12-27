#include "common.h"
#include "vector_math.h"
#include "game/render.h"

#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
extern Moby *g_moby_pool_start_l08 __attribute__((sda));
extern Moby *g_moby_pool_start_l08 __attribute__((sda));

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u32 owner;
    /* 0x20 */ s32 unk_20;
} PartFillEffectRecordOut;

/* Fills a sound/effect record with the owner object, its position and two speeds. Returns -1 if the owner has no usable data. */
s32 part_fill_effect_record_pal(Moby *owner, s32 value_a, s32 value_b, PartFillEffectRecordOut *out, f32 speed_a, f32 speed_b) {
    MobyClass *definition;
    if (owner == 0)
        return -1;
    definition = owner->pclass;
    if ((unsigned char *)definition == 0)
        return -1;
    if ((s32)definition->sounds == 0)
        return -1;
    out->owner = (u32)owner;
    out->unk_14 = speed_b * 0.020000001f;
    out->unk_10 = speed_a * 0.020000001f;
    vec_copy(out, owner->position);
    out->unk_18 = value_b;
    out->unk_20 = value_a;
    return 1;
}
