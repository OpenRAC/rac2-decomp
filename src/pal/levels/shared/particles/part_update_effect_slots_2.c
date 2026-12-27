#include "common.h"
#include "pal_units.h"

#define BEAM_COUNT 10
#define BEAM_MAX_ALPHA 0.5f
#define SCROLL_WRAP 8.0f

extern int fast_dec_word_timer(void *);
extern void vec_transform_or_copy(void *dest, void *source);

extern char *g_lava_gun_beam_slots __attribute__((sda));
extern float math_spring_float_to_goal(float *, float, float *, float, float, float);

/* Walks the ten 0x530-byte records: spins the two direction vectors, then steps the fade state. */
void part_update_effect_slots_2_l00_pal(void)
{
    int i, axis;
    char *beam;
    float *scroll, *speed, value;

    for (i = 0; i < 10; i++) {
        beam = (char *)(i * 0x530 + (int)g_lava_gun_beam_slots);
        if (*(int *)(beam + 0x514) != 1)
            continue;
        speed = (float *)(beam + 0x4f0);
        scroll = (float *)(beam + 0x500);
        for (axis = 0; axis < 2; axis++) {
            vec_transform_or_copy(beam + 0x20 + axis * 16, beam + 0x20 + axis * 16);
            value = scroll[axis] + speed[axis];
            scroll[axis] = value;
            if (value <= -SCROLL_WRAP) {
                scroll[axis] = value + SCROLL_WRAP;
            }
        }
        if (*(int *)(beam + 0x518) == 0) {
            math_spring_float_to_goal((float *)(beam + 0x510), 0.5f, (float *)(beam + 0x51C), 0.0024f, PAL_SPEED(0.0002f), 0.024f);
            if (*(float *)(beam + 0x510) == 0.5f) {
                *(int *)(beam + 0x518) = 2;
                *(int *)(beam + 0x520) = 50;
            }
        } else if (*(int *)(beam + 0x518) == 1) {
            math_spring_float_to_goal((float *)(beam + 0x510), 0.0f, (float *)(beam + 0x51C), 0.0024f, PAL_SPEED(0.0002f), 0.024f);
            if (*(float *)(beam + 0x510) == 0.0f)
                *(int *)(beam + 0x514) = 0;
        } else if (fast_dec_word_timer((int *)(beam + 0x520))) {
            *(int *)(beam + 0x518) = 1;
        }
    }
}
