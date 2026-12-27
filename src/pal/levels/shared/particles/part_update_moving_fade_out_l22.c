#include "common.h"
#include "game/math.h"
#include "game/particles.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u8 pad_08[0x4];
    /* 0x0C */ f32 unk_0C;
} PartUpdateFadeRecord;

/* Frees the particle record when it is finished, otherwise moves it and fades it (PAL: fade over 5 frames). */
void part_update_fade_record_pal(u8 *object)
{
    PartUpdateFadeRecord *record = object;
    u8 *fade = object + 0x20;

    if (fast_dec_word_timer(fade) != 0) {
        part_kill(record);
        return;
    }
    {
        u8 *position = (u8 *)record + 0x10;

        vec_transform_or_copy(position, position);
    }
    record->unk_0C = record->unk_0C + *(f32 *)(fade + 4);
    if (*(s32 *)fade < 5) {
        record->unk_04 = (record->unk_04 & 0xFFFFFF)
            | ((u32)(*(s32 *)fade * 127 / 5) << 24);
    }
}
