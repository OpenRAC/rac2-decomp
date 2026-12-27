#include "common.h"
#include "game/math.h"
#include "game/particles.h"


/* Frees the particle record when it is finished, otherwise moves it and fades it (PAL: fade over 5 frames). */
void part_update_fade_record_pal(u8 *object)
{
    u8 *record = object;
    u8 *fade = object + 0x20;

    if (fast_dec_word_timer(fade) != 0) {
        part_kill(record);
        return;
    }
    {
        u8 *position = record + 0x10;

        vec_transform_or_copy(position, position);
    }
    *(f32 *)(record + 0xC) = *(f32 *)(record + 0xC) + *(f32 *)(fade + 4);
    if (*(s32 *)fade < 5) {
        *(unsigned int *)(record + 4) = (*(unsigned int *)(record + 4) & 0xFFFFFF)
            | ((unsigned int)(*(s32 *)fade * 127 / 5) << 24);
    }
}
