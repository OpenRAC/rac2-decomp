#include "include_asm.h"
#include "common.h"

/* func_PAL_L00_003EEF94, the PAL copy of func_L00_003EACC0: the same C, where the frame counts
 * scale to 50 Hz (20 becomes 17, 300 becomes 250, and both func_002A7820 draws take
 * ((s32)(x) * 5 + 2) / 6) and the speed 0.41666669f becomes 0.50000006f. */

extern int fast_dec_word_timer(int *);
extern int math_random_int_range(int, int);
extern float FastCos(float);
extern float FastSin(float);
extern float math_random_signed_float_range(float, float);
extern float math_random_float_range(float, float);
extern int FloatToInt(float);
/* EE integer and floating-point argument banks retain their independent order. */
extern void *aranos_spark_spawn(void *, void *, int, float, int, int);

/* Emits bursts of small particles from the object, waiting a random time between bursts (PAL: 50 Hz timings). */
void particle_burst_emitter_update_pal(unsigned char *p) {
    float v[4], pos[4];
    float radius, second_radius, z;
    int *vars = *(int **)(p + 0x68);
    unsigned char *base;

    if (p[0x20] == 0) {
        p[0x30] = 0x80;
        p[0x20] = 1;
        vars[1] = 17;
        vars[0] = 0;
    }
    if (p[0x20] == 1) {
        if (fast_dec_word_timer(vars)) {
            p[0x20] = 2;
            vars[0] = ((s32)math_random_int_range(50, 120) * 5 + 2) / 6;
        }
    }
    if (p[0x20] == 2) {
        if (fast_dec_word_timer(vars + 1)) {
            p[0x20] = 1;
            vars[1] = ((s32)math_random_int_range(10, 25) * 5 + 2) / 6;
        } else {
            v[0] = FastCos(*(float *)(p + 0xf8) - 1.570796489715576171875f)
                   * 0.50000006f;
            v[1] = FastSin(*(float *)(p + 0xf8) - 1.570796489715576171875f)
                   * 0.50000006f;
            v[2] = 0.0f;
            base = p + 0x10;
            qcopy(pos, base);
            z = v[2];
            pos[2] += math_random_signed_float_range(z, 0.5f);
            radius = math_random_float_range(0.1f, 3.0f);
            aranos_spark_spawn(pos, v, 250, radius,
                             FloatToInt(math_random_signed_float_range(1.0f, 4.0f)), 0x40808080);
            qcopy(pos, base);
            pos[2] += math_random_signed_float_range(z, 0.5f);
            second_radius = math_random_float_range(0.1f, 3.0f);
            aranos_spark_spawn(pos, v, 250, second_radius,
                             FloatToInt(math_random_signed_float_range(1.0f, 4.0f)), 0x40808080);
        }
    }
}
