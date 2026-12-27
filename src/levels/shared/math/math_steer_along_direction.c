#include "common.h"
#include "structs/particle.h"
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
extern Particle *part_alloc(s32);

extern u8 *g_part_glow_record_byte;

/* VU0 macro-op helper (lqc2/sdc2 + a COP2 op): hand-written assembly. */
ASM_FUNC("asm/levels", multiply_vectors_xyz);

/* Early-outs when the third float argument is positive; otherwise bends the first angle
   through one helper, feeds the second angle and the angle at the fourth pointer through
   the two placement calls, scales it by the first float argument and stores it back. */
void math_steer_along_direction(u8 *position, u8 *angle_ref, u8 *speed_ref, u8 *direction_ref, f32 factor, f32 unused_factor, f32 limit)
{
    u8 *pos_ptr = position;
    f32 *angle = angle_ref;
    u8 *dir_ptr = direction_ref;
    u8 *speed = speed_ref;
    VecQuad buf;
    f32 keep;
    f32 q;

    if (limit > 0.0f)
        return;
    keep = factor;
    angle[0] = FastAddRotations(angle[0]);
    FastVecScale(&buf, dir_ptr, *(f32 *)speed);
    pos_ptr += 0x10;
    FastVecSub(pos_ptr, pos_ptr, &buf);
    q = FastSin(angle[0]) * keep;
    *(f32 *)speed = q;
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
    Particle *record;
    u8 *pair;
    u32 colour;

    if (handle == 0)
        return;
    record = part_alloc(PARTICLE_RISING_FADE);
    if (record == 0)
        return;
    qcopy(record->position, source);
    pair = record->data;
    colour = (green << 8) | 0x7F000000;
    record->color = ((blue << 16) | colour) | red;
    record->draw_range = FloatToInt(4.0f) - 0x60;
    record->blend = 0x48;
    *(f32 *)((u8 *)record + 0xC) = value;
    record->shape = 0;
    record->spin = 0;
    record->texture = *g_part_glow_record_byte;
    *(s32 *)record->data = handle;
    *(f32 *)(pair + 0x4) = scale / IntToFloat(handle);
}

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u8 pad_08[0x4];
    /* 0x0C */ f32 unk_0C;
} PartUpdateFadeRecord;

/* Updates one glow record each frame: frees it once the check on its lifetime data at +0x20 says
   it is done, otherwise moves it, adds the per-frame growth to +0x0C and fades its alpha over
   the last six counts. */
void part_update_fade_record(u8 *object)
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
    if (*(s32 *)fade < 6) {
        record->unk_04 = (record->unk_04 & 0xFFFFFF)
            | ((u32)(*(s32 *)fade * 127 / 6) << 24);
    }
}
