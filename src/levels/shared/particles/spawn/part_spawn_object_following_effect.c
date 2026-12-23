/* func_L00_0033E220 in its own unit: its 16-byte copies are lq/sq pairs (-frac2-qcopy -frac2-qcopy-barrier). */
#include "include_asm.h"
#include "names.h"

typedef int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef float f32;

typedef int Quadword __attribute__((mode(TI)));

typedef struct {
    u32 w0;
    u32 w4;
    f32 f8;
    u16 sc;
    u16 se;
} Sub;

typedef struct {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 b3;
    u32 w4;
    u8 b8;
    u8 b9;
    u16 s_a;
    f32 f_c;
    Quadword v10;
    Sub sub;
    Quadword v30;
} ObjectView;

extern void *part_alloc(s32 kind);
extern s32 FloatToInt(f32 value);
/* The vector add takes the record's 0x30 vector as its third argument: retail keeps
   that address in $a2 from the copy above. */
extern void FastVecAdd(void *out, void *a, void *b);
extern s32 math_random_int_below(s32 range);

extern int *ref_L00_0033E220_00;

/* Creates a particle that stays at an offset from an owner object or one of its joints, or at
   the offset itself when there is no owner. camera_pull draws it that far towards the camera,
   and a positive range overrides the owner's value used for the byte at +9. */
ObjectView *part_spawn_object_following_effect(Quadword *offset, u8 *owner, u32 color, s32 joint, s32 texture_index, s32 lifetime, s32 facing_fade, s32 range, f32 size, f32 camera_pull)
{
    ObjectView *particle = (ObjectView *)part_alloc(0x59);

    if (particle != 0) {
        f32 four = 4.0f;
        particle->w4 = color;
        particle->b9 = FloatToInt(four) + 0x40;
        particle->f_c = size;
        particle->b1 = 0;
        particle->b3 = 0x48;
        particle->b8 = math_random_int_below(0xFF);
        particle->b2 = *((u8 *)ref_L00_0033E220_00 + texture_index);
        particle->s_a = lifetime;
        particle->sub.w0 = (u32)owner;
        {
        Sub *payload = &particle->sub;
        payload->w4 = joint;
        payload->f8 = camera_pull;
        payload->sc = facing_fade;
        particle->v30 = *offset;
        if (texture_index == 0) {
            payload->se = 1;
        }
        }
        if (owner != 0) {
            particle->v10 = *(Quadword *)(owner + 0x10);
            FastVecAdd(&particle->v10, &particle->v10, &particle->v30);
            if (range > 0) {
                particle->b9 = ((range >> 5) << 4) + FloatToInt(four);
            } else {
                particle->b9 = (((s16)*(u16 *)(owner + 0x32) >> 5) << 4) + FloatToInt(four);
            }
        } else {
            particle->v10 = *offset;
        }
    }
    return particle;
}
