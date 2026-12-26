#include "structs/hero.h"
#include "include_asm.h"
#include "names.h"
extern int FloatToInt(float);
extern float IntToFloat(int);
extern float cam_get_view_space_height(char *);

/* Returns the height reached by an object moving with the given velocity for the current
 * movement mode and optionally stores the quantized number of steps. */
float EvaluateQuantizedHeight(float *position, float *velocity, int *out_steps, float step)
{
    int mode = g_hero.gravity_mode;

    switch (mode) {
    case HERO_GRAVITY_WORLD_DOWN: {
        int steps;
        float lift, drop, result;

        steps = FloatToInt(velocity[2] / step);
        lift = IntToFloat(steps);
        drop = IntToFloat((steps * steps + steps) >> 1);
        result = position[2] + velocity[2] * lift - drop * step;
        if (out_steps)
            *out_steps = steps;
        return result;
    }
    case HERO_GRAVITY_OPPOSITE_GROUND_NORMAL:
    case HERO_GRAVITY_TOWARD_REFERENCE_POINT: {
        int steps = FloatToInt(cam_get_view_space_height((char *)velocity) / step);

        if (out_steps)
            *out_steps = steps;
        return position[2] + velocity[2] * 0.5f;
    }
    }
    return 0.0f;
}
