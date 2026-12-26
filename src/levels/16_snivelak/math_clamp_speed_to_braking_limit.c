#include "common.h"
#include "vector_math.h"

extern f32 square_root(f32 t);

/* Clamps the measured value at P into the band the two arguments describe: the value is
   pulled down to the square root of twice the radius times the rate when it lies above it,
   and up to the opposite bound when it lies below.  The division is on its own line: the
   unit carries -g, so the assembler's division padding is reproduced. */
/* Limits a speed value so the object can still stop in time, using the given limit and braking rate. */
void math_clamp_speed_to_braking_limit(f32 *speedPtr, f32 direction, f32 brake)
{
    f32 speed = *speedPtr;
    f32 brakeDistance;
    f32 maxSpeed;
    f32 latest;

    if (speed * direction <= 0.0f) {
        return;
    }
    if (direction == 0.0f) {
        return;
    }
    brakeDistance = (speed * speed / brake) * 0.5f;
    if (!(math_fabs(direction) < brakeDistance)) {
        return;
    }
    maxSpeed = square_root((brake + brake) * direction);
    latest = *speedPtr;
    if (maxSpeed < latest) {
        *speedPtr = maxSpeed;
    } else {
        maxSpeed = -maxSpeed;
        if (latest < maxSpeed) {
            *speedPtr = maxSpeed;
        }
    }
}
