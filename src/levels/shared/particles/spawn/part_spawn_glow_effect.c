#include "include_asm.h"
#include "names.h"

typedef int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef float f32;

/* The record's sixteen-byte block: the quadword copy profile (-frac2-qcopy) keeps
   both addresses in registers, as the retail does. */
typedef int Quadword __attribute__((mode(TI)));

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
} ObjectView;

extern void *part_alloc(s32 kind);
extern s32 FloatToInt(f32 value);

/* The level's pointer to the byte array the record's second flag byte indexes:
   its address differs per level, so it is a per-level symbol. */
extern int *g_part_tex_glow_effect_table;

/* Allocates the 0x46 record, copies the caller's sixteen-byte block into it and
   fills its flag bytes, its tag word and its two level-derived fields. */
/* Creates a short glow effect at a position, with brightness scaled by the given value. */
ObjectView *part_spawn_glow_effect(char *src1, int index, f32 value)
{
    ObjectView *o = (ObjectView *)part_alloc(0x46);

    if (o != 0) {
        o->v10 = *(Quadword *)src1;
        o->w4 = 0x5A404040;
        o->b9 = FloatToInt(1.0f) + 0x20;
        o->b3 = 0x44;
        o->b1 = 1;
        o->b2 = *((unsigned char *)g_part_tex_glow_effect_table + index);
        o->b8 = FloatToInt(value * 40.7436637878418f) - 0x20;
        o->f_c = 105000.0f;
        o->s_a = 0x78;
    }
    return o;
}
