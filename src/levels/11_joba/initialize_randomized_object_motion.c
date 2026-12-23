#include "common.h"
typedef int TI128 __attribute__((mode(TI)));

extern void moby_set_state(void *, int, int);
extern float math_random_float_range(float, float);
extern int math_random_int_below(int);
extern int FloatToInt(float);
/* Measured object flags are a 16-bit field at +0x34. */
struct InitObjectFlags { char pad[0x34]; unsigned short flags; };
extern float g_l11_limit_min __attribute__((sda));
extern float g_l11_limit_max __attribute__((sda));
extern float g_l11_duration_min __attribute__((sda));
extern float g_l11_duration_max __attribute__((sda));


/* Starts a falling, tumbling drone: gives it a random spin, a launch velocity and gravity, and picks its timing from a blend value. */
void InitializeRandomizedObjectMotion(void *obj, void *velocity, float gravity, float blend)
{
    char *moby = obj;
    char *pvars;
    float min_rotation;
    float max_rotation;
    float spin_rate;
    float limit;
    float duration;

    *(unsigned char *)(moby + 0x30) = 255;
    *(short *)(moby + 0x32) = 255;
    *(unsigned char *)(moby + 0x31) = 1;
    pvars = *(char **)(moby + 0x68);
    moby_set_state(moby, 3, 0);
    *(float *)(pvars + 0x20) = (float)*(short *)(pvars + 0x24);
    *(unsigned char *)(moby + 0xA8) = 255;
    *(unsigned char *)(pvars + 0x2E) = 1;
    *(TI128 *)(pvars + 0x2A0) = *(TI128 *)velocity;
    min_rotation = 0.0f;
    max_rotation = 3.14159274f;
    *(float *)(pvars + 0x2AC) = gravity;
    *(short *)(pvars + 0x2EC) = 0;
    *(float *)(moby + 0xF0) = math_random_float_range(min_rotation, max_rotation);
    *(float *)(moby + 0xF4) = math_random_float_range(min_rotation, max_rotation);
    *(float *)(moby + 0xF8) = math_random_float_range(min_rotation, max_rotation);
    spin_rate = math_random_float_range(20.0f, 40.0f);
    spin_rate = spin_rate * 0.017453294f;
    if (math_random_int_below(2) != 0)
        spin_rate = -spin_rate;
    *(float *)(pvars + 0x2D4) = spin_rate;
    *(unsigned char *)(moby + 0xA8) = 255;
    ((struct InitObjectFlags *)moby)->flags &= 0xFEFF;
    limit = g_l11_limit_min + (g_l11_limit_max - g_l11_limit_min) * blend;
    duration = g_l11_duration_min + (g_l11_duration_max - g_l11_duration_min) * blend;
    *(float *)(pvars + 0x2E0) = limit;
    *(int *)(pvars + 0x2E4) = FloatToInt(duration);
}
