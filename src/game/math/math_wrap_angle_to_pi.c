#include "common.h"
#include "units.h"
#include "game/gameplay.h"

/* Wraps an angle into [-pi, pi): shifts it by pi, takes the fractional part of the turn
   count and scales it back. */

float math_wrap_angle_to_pi(float x)
{
    float whole;

    x += PI;
    x *= 0.15915494f;
    x = SplitFloatFraction(&whole, x);
    x *= 2 * PI;
    x -= PI;
    return x;
}
