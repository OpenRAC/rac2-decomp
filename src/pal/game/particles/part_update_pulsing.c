#include "common.h"
#include "pal_units.h"

extern unsigned int FloatToInt(float x);
typedef struct {
    unsigned char pad0[4];
    unsigned int w04;
    unsigned char c08;
    unsigned char c09;
    unsigned char c10;
    unsigned char c11;
    float f12;
    unsigned char pad16[8];
    float f24;
    unsigned char pad28[4];
    float f36;
    float f40;
    float f44;
} PartPulsingObject;

/* Updates a pulsing glow: its alpha rises and falls, it grows and spins, and it dies when the alpha reaches zero (PAL: 50 Hz timings). */
void part_update_pulsing_pal(PartPulsingObject *particle)
{
    float *motion = (float *)((char *)particle + 0x20);
    float pulse;
    float negated;

    pulse = motion[1] + motion[3] * PAL_SPEED(0.013f);
    motion[1] = pulse;
    if (pulse <= 0.0f || FastDecTimer(&particle->c10) != 0) {
        part_kill(particle);
    } else {
        pulse = motion[1];
        if (0.22f <= pulse) {
            negated = motion[3];
            negated = -negated;
            motion[3] = negated;
            motion[1] = pulse + negated * PAL_SPEED(0.013f);
        }
        particle->f12 = particle->f12 + 9828.0f;
        particle->w04 = (particle->w04 & 0xFFFFFF) |
                 (FloatToInt(motion[1] * 255.0f) << 24);
        motion[2] = motion[2] + PAL_SPEED(0.012f);
        if (motion[2] > 1.0f)
            motion[2] = motion[2] - 1.0f;
        particle->c08 = (unsigned char)(motion[2] * 255.0f);
        particle->f24 = particle->f24 - 0.02f;
    }
}
