#include "common.h"
#include "structs.h"

/* The pitch change for a doppler SPEED: SPEED * 1524 / 741. 1524 is 12 semitones of 127 steps, an octave (assumed). */
/* rac1-decomp src/core/sound/989snd.c: snd_GetDopplerPitchMod() */
int snd_GetDopplerPitchMod(int speed) {
    return (speed * 1524) / 741;
}
