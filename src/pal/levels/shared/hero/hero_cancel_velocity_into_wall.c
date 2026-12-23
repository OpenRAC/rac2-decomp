#include "include_asm.h"

#include "common.h"
extern float vec_length_xy(char *);
extern float mat_fast_helper_a(float, float);
extern void FastVecScale(char *, char *, float);
extern void FastVecAdd(char *, char *, char *);
extern void func_001290E0(int *, int *);
extern unsigned char g_hero_state_byte_view[];

/* When the hero runs into a wall, takes away the part of the hero speed that goes into it and slows the hero down a little. */
void hero_cancel_velocity_into_wall_pal(void)
{
    char *p = (char *)g_hero_state_byte_view;
    float distance;
    float angle;
    float value;
    float vector[4] __attribute__((aligned(16)));

    if (*(short *)(p + 0x34E) == 0)
        return;
    if (!(*(float *)(p + 0x31C) < 0.15f))
        return;
    if (!(0.0f < *(float *)(p + 0x118)))
        return;
    if (*(unsigned char *)(p + 0x287) == 0)
        return;
    if (!(0.0f < *(float *)(p + 0x238)))
        return;
    distance = vec_length_xy(p + 0x230);
    angle = mat_fast_helper_a(*(float *)(p + 0x238), distance);
    if (!(angle >= 0.8726646900177002f))
        return;
    qcopy(vector, p + 0x230);
    vector[2] = 0.0f;
    func_001290E0((int *)vector, (int *)vector);
    value = -*(float *)(p + 0xF0) * vector[0] - *(float *)(p + 0xF4) * vector[1];
    if (value > 0.0f) {
        FastVecScale((char *)vector, (char *)vector, value);
        FastVecAdd(p + 0xF0, p + 0xF0, (char *)vector);
        *(float *)(p + 0xF8) -= 0.0432f;
    }
}


