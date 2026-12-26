#ifndef PAL_UNITS_H
#define PAL_UNITS_H

#include "units.h"

/*
 * The PAL game has 50 frames a second. Its code still has the numbers of the USA game (for 60 frames), times 1.2 where
 * a number is a speed and times 1.44 where it is an acceleration.
 */
#define PAL_SPEED(speed) ((speed) * 1.2f)
#define PAL_ACCEL(acceleration) ((acceleration) * 1.44f)

/* The other way: what a speed for one PAL frame was in the USA game. */
#define PAL_TO_USA_SPEED(speed) ((speed) / 1.2f)

#endif /* PAL_UNITS_H */
