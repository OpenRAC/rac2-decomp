#ifndef UNITS_H
#define UNITS_H

/*
 * The numbers in the game's code are speeds in units (or degrees) per second and angles in degrees, turned into what is
 * needed for one frame of 1/60 second and into radians. The compiler works these out, so they cost nothing. About 95 of
 * 100 long decimals in the USA game are exactly one of these with a round number, down to the last bit.
 */

#define PI 3.1415927f

/* An angle in radians. The game's own factor is not the closest float, so DEG(180) is not quite PI. */
#define DEG(degrees) ((degrees) * 0.017453294f)

/* A speed: how far in one frame. */
#define PER_SEC(amount) ((amount) * 0.016666668f)
#define DEG_PER_SEC(degrees) ((degrees) * 0.00029088825f)

/* An acceleration: how much a speed for one frame changes in one frame. */
#define PER_SEC_SQ(amount) ((amount) * 0.00027777778f)
#define DEG_PER_SEC_SQ(degrees) ((degrees) * 4.8481375e-6f)

#endif /* UNITS_H */
