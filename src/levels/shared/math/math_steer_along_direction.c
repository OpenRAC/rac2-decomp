#include "common.h"
#include "structs/vector.h"
#include "game/math.h"


extern void part_kill(void *);
extern f32 FastAddRotations(f32);
extern f32 FastSin(f32);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void FastVecScale(void *, s32, f32);
extern s32 FloatToInt(f32);
extern f32 IntToFloat(s32);
extern void *func_32F2B0(void *);
extern void func_32F7A8(void *, void *, void *, void *, s32);
extern void *part_alloc(s32);

extern u8 *g_part_glow_record_byte;

/* VU0 macro-op helper (lqc2/sdc2 + a COP2 op): hand-written assembly. */
ASM_FUNC("asm/levels", func_L22_002F3B38);

/* Early-outs when the third float argument is positive; otherwise bends the first angle
   through one helper, feeds the second angle and the angle at the fourth pointer through
   the two placement calls, scales it by the first float argument and stores it back. */
void math_steer_along_direction(u8 *position, u8 *angle_ref, u8 *speed_ref, u8 *direction_ref, f32 factor, f32 unused_factor, f32 limit)
{
    u8 *pos_ptr = position;
    u8 *angle = angle_ref;
    u8 *dir_ptr = direction_ref;
    u8 *speed = speed_ref;
    VecQuad buf;
    f32 keep;
    f32 q;

    if (limit > 0.0f)
        return;
    keep = factor;
    *(f32 *)(angle + 0) = FastAddRotations(*(f32 *)(angle + 0));
    FastVecScale(&buf, dir_ptr, *(f32 *)(speed + 0));
    pos_ptr += 0x10;
    FastVecSub(pos_ptr, pos_ptr, &buf);
    q = FastSin(*(f32 *)(angle + 0)) * keep;
    *(f32 *)(speed + 0) = q;
    FastVecScale(&buf, dir_ptr, q);
    FastVecAdd(pos_ptr, pos_ptr, &buf);
}


/* Allocates a kind-5 record and fills it: the quadword at the first pointer, a colour word
   from the three bytes with 0x7F in the top byte, a helper's result less 0x60, a 0x48 byte,
   the second float, the first byte at g_part_glow_record_byte and the handle, then the first float
   divided by a helper's value for the handle. Does nothing without a handle or when the
   allocation fails. */
void part_spawn_glow_record(VecQuad *source, u8 red, u8 green, u8 blue, s32 handle, f32 scale, f32 value)
{
    u8 *record;
    u8 *pair;
    u32 colour;

    if (handle == 0)
        return;
    record = part_alloc(5);
    if (record == 0)
        return;
    qcopy(record + 0x10, source);
    pair = record + 0x20;
    colour = (green << 8) | 0x7F000000;
    *(u32 *)(record + 0x4) = ((blue << 16) | colour) | red;
    record[0x9] = FloatToInt(4.0f) - 0x60;
    record[0x3] = 0x48;
    *(f32 *)(record + 0xC) = value;
    record[0x1] = 0;
    record[0x8] = 0;
    record[0x2] = *g_part_glow_record_byte;
    *(s32 *)(record + 0x20) = handle;
    *(f32 *)(pair + 0x4) = scale / IntToFloat(handle);
}

/* Updates one glow record each frame: frees it once the check on its lifetime data at +0x20 says
   it is done, otherwise moves it, adds the per-frame growth to +0x0C and fades its alpha over
   the last six counts. */
void part_update_fade_record(u8 *object)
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
    if (*(s32 *)(fade) < 6) {
        *(u32 *)(record + 4) = (*(u32 *)(record + 4) & 0xFFFFFF)
            | ((u32)(*(s32 *)(fade) * 127 / 6) << 24);
    }
}
