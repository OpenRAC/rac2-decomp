#include "common.h"

typedef int TI128 __attribute__((mode(TI)));

extern float fast_arc_tan(float f12, float f13);
extern float math_random_float_range(float f12, float f13);
extern float FastCos(float f12);
extern float FastSin(float f12);

/* Picks a spot near a point for the smasher robot to walk to, a little off to one side of the line between them. */
void smasher_robot_pick_wander_point(char *object, TI128 *point)
{
    char *state = *(char **)(object + 0x68);
    float dx, dy;
    if (*(s16 *)(state + 0x4D2) != 0) {
        float angle, scale;
        dx = *(float *)(object + 0x10) - *(float *)point;
        dy = *(float *)(object + 0x14) - *(float *)((char *)point + 4);
        angle = fast_arc_tan(dx, dy) + math_random_float_range(-0.78539825f, 0.78539825f);
        scale = 15.0f;
        qcopy((state + 0x470), point);
        *(float *)(state + 0x470) += FastCos(angle) * scale;
        *(float *)(state + 0x474) += FastSin(angle) * scale;
        *(float *)(state + 0x478) = math_random_float_range(0.0f, 4.0f) + 466.0f;
    } else {
        float angle, k;
        dx = *(float *)(object + 0x10) - *(float *)point;
        dy = *(float *)(object + 0x14) - *(float *)((char *)point + 4);
        angle = fast_arc_tan(dx, dy);
        angle += math_random_float_range(-0.78539825f, 0.78539825f);
        k = math_random_float_range(-2.0f, 2.0f);
        k += 8.0f;
        qcopy((state + 0x470), point);
        *(float *)(state + 0x470) = *(float *)(state + 0x470) + k * FastCos(angle);
        k *= FastSin(angle);
        *(float *)(state + 0x474) += k;
    }
}
