#include "common.h"
#include "structs.h"

/* rac1-decomp src/core/989snd.c: func_0012F2E0 */
/* The pitch change for a doppler SPEED: SPEED * 1524 / 741. 1524 is 12 semitones of 127 steps, an octave (assumed). */
int snd_GetDopplerPitchMod(int speed) {
    return (speed * 0x5F4) / 0x2E5;
}

