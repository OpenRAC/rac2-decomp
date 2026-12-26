#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern void moby_set_state(void *, int, int);
extern float math_random_float_range(float, float);
extern int math_random_int_below(int);
extern int FloatToInt(float);
/* Measured object flags are a 16-bit field at +0x34. */
typedef struct InitObjectFlags { char pad[0x34]; unsigned short flags; } InitObjectFlags;
extern float g_l11_limit_min __attribute__((sda));
extern float g_l11_limit_max __attribute__((sda));
extern float g_l11_duration_min __attribute__((sda));
extern float g_l11_duration_max __attribute__((sda));


/* Starts a falling, tumbling drone: gives it a random spin, a launch velocity and gravity, and picks its timing from a blend value. */
void InitializeRandomizedObjectMotion(void *obj, void *velocity, float gravity, float blend)
{
    Moby *moby = obj;
    char *pvars;
    float min_rotation;
    float max_rotation;
    float spin_rate;
    float limit;
    float duration;

    moby->update_dist = 255;
    moby->draw_dist = 255;
    moby->in_view = 1;
    pvars = moby->pvars;
    moby_set_state(moby, 3, 0);
    *(float *)(pvars + 0x20) = (float)*(short *)(pvars + 0x24);
    moby->hit_slot = MOBY_NO_HIT;
    *(unsigned char *)(pvars + 0x2E) = 1;
    *(VecQuad *)(pvars + 0x2A0) = *(VecQuad *)velocity;
    min_rotation = 0.0f;
    max_rotation = 3.14159274f;
    *(float *)(pvars + 0x2AC) = gravity;
    *(short *)(pvars + 0x2EC) = 0;
    moby->rot[0] = math_random_float_range(min_rotation, max_rotation);
    moby->rot[1] = math_random_float_range(min_rotation, max_rotation);
    moby->rot[2] = math_random_float_range(min_rotation, max_rotation);
    spin_rate = math_random_float_range(20.0f, 40.0f);
    spin_rate = spin_rate * 0.017453294f;
    if (math_random_int_below(2) != 0)
        spin_rate = -spin_rate;
    *(float *)(pvars + 0x2D4) = spin_rate;
    moby->hit_slot = MOBY_NO_HIT;
    ((InitObjectFlags *)moby)->flags &= 0xFEFF;
    limit = g_l11_limit_min + (g_l11_limit_max - g_l11_limit_min) * blend;
    duration = g_l11_duration_min + (g_l11_duration_max - g_l11_duration_min) * blend;
    *(float *)(pvars + 0x2E0) = limit;
    *(int *)(pvars + 0x2E4) = FloatToInt(duration);
}
