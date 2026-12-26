#include "common.h"
#include "vector_math.h"
#include "game/render.h"

#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
extern f32 g_saved_hold_float;
extern u8 g_font_print_data[];
extern u8 g_screen_update_index;
extern s32 g_screen_update_headers[];
extern s32 g_screen_update_param;
extern u8 *g_moby_array __attribute__((sda));
extern u8 *g_moby_array_end __attribute__((sda));
extern u8 *g_moby_array __attribute__((sda));
extern u32 g_moby_l08_group_lists[];

/* Fills a sound/effect record with the owner object, its position and two speeds. Returns -1 if the owner has no usable data. */
s32 part_fill_effect_record_pal(Moby *owner, s32 value_a, s32 value_b, u8 *out, f32 speed_a, f32 speed_b) {
    u8 *data;
    if (owner == 0)
        return -1;
    data = owner->pclass;
    if (data == 0)
        return -1;
    if (*(s32 *)(data + 0x28) == 0)
        return -1;
    *(u32 *)(out + 0x1C) = (u32)owner;
    *(f32 *)(out + 0x14) = speed_b * 0.020000001f;
    *(f32 *)(out + 0x10) = speed_a * 0.020000001f;
    *(VecQuad *)out = *(VecQuad *)owner->position;
    *(s32 *)(out + 0x18) = value_b;
    *(s32 *)(out + 0x20) = value_a;
    return 1;
}

