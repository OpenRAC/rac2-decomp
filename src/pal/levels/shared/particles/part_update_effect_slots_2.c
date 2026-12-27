#include "common.h"
#include "pal_units.h"

#define BEAM_COUNT 10
#define BEAM_MAX_ALPHA 0.5f
#define SCROLL_WRAP 8.0f

extern int fast_dec_word_timer(void *);
extern void vec_transform_or_copy(void *dest, void *source);

extern char *g_lava_gun_beam_slots __attribute__((sda));
extern float math_spring_float_to_goal(float *, float, float *, float, float, float);

typedef struct {
    /* 0x000 */ u8 pad_000[0x510];
    /* 0x510 */ f32 unk_510;
    /* 0x514 */ s32 unk_514;
    /* 0x518 */ s32 unk_518;
    /* 0x51C */ u8 pad_51C[0x4];
    /* 0x520 */ s32 unk_520;
} PartUpdateEffectSlots2Beam;

/* Walks the ten 0x530-byte records: spins the two direction vectors, then steps the fade state. */
void part_update_effect_slots_2_l00_pal(void)
{
    int i, axis;
    PartUpdateEffectSlots2Beam *beam;
    float *scroll, *speed, value;

    for (i = 0; i < 10; i++) {
        beam = (char *)(i * 0x530 + (int)g_lava_gun_beam_slots);
        if (beam->unk_514 != 1)
            continue;
        speed = (float *)((u8 *)beam + 0x4f0);
        scroll = (float *)((u8 *)beam + 0x500);
        for (axis = 0; axis < 2; axis++) {
            vec_transform_or_copy((u8 *)beam + 0x20 + axis * 16, (u8 *)beam + 0x20 + axis * 16);
            value = scroll[axis] + speed[axis];
            scroll[axis] = value;
            if (value <= -SCROLL_WRAP) {
                scroll[axis] = value + SCROLL_WRAP;
            }
        }
        if (beam->unk_518 == 0) {
            math_spring_float_to_goal(&beam->unk_510, 0.5f, (float *)((u8 *)beam + 0x51C), 0.0024f, PAL_SPEED(0.0002f), 0.024f);
            if (beam->unk_510 == 0.5f) {
                beam->unk_518 = 2;
                beam->unk_520 = 50;
            }
        } else if (beam->unk_518 == 1) {
            math_spring_float_to_goal(&beam->unk_510, 0.0f, (float *)((u8 *)beam + 0x51C), 0.0024f, PAL_SPEED(0.0002f), 0.024f);
            if (beam->unk_510 == 0.0f)
                beam->unk_514 = 0;
        } else if (fast_dec_word_timer(&beam->unk_520)) {
            beam->unk_518 = 1;
        }
    }
}
