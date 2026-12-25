#include "common.h"

typedef struct {
    u8 unk_00[0x30];
    s32 used; /* (assumed) */
    u8 unk_34[0xC];
} EffectA;

typedef struct {
    u8 unk_00[0x7C];
    s32 used; /* (assumed) */
} EffectB;

typedef struct {
    s32 unk_00;
    s32 unk_04;
    u8 unk_08[8];
} EffectC;

#define EFFECT_A_COUNT 4
#define EFFECT_B_COUNT 150
#define EFFECT_C_COUNT 10

extern EffectA *g_effect_buffer_a MACRO_ADDR;
extern EffectB *g_effect_buffer_b MACRO_ADDR;
extern EffectC *g_effect_buffer_c MACRO_ADDR;

/* Frees every record of three effect tables. */
void part_clear_effect_buffers(void)
{
    s32 *used;
    EffectC *effect;
    int i;

    used = &g_effect_buffer_a[EFFECT_A_COUNT - 1].used;
    for (i = EFFECT_A_COUNT - 1; i >= 0; i--) {
        *used = 0;
        used -= sizeof(EffectA) / sizeof(s32);
    }

    used = &g_effect_buffer_b[EFFECT_B_COUNT - 1].used;
    for (i = EFFECT_B_COUNT - 1; i >= 0; i--) {
        *used = 0;
        used -= sizeof(EffectB) / sizeof(s32);
    }

    effect = g_effect_buffer_c;
    for (i = EFFECT_C_COUNT - 1; i >= 0; i--) {
        effect->unk_04 = 0;
        effect->unk_00 = 0;
        effect++;
    }
}
