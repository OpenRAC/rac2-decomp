#include "common.h"
#include "pal_units.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/particles.h"


/* Updates a pulsing glow: its alpha swells and fades, it grows and spins, and it moves by its velocity (PAL: 50 Hz timings). */
void part_update_glow_pulse_pal(char *particle)
{
    float *motion = (float *)(particle + 32);

    if (0.0f < motion[3])
        motion[1] = motion[1] + motion[3] * PAL_SPEED(0.007f);
    else if (0.03f < motion[1])
        motion[1] = motion[1] + motion[3] * PAL_SPEED(0.007f);
    else {
        motion[1] = motion[1] + motion[3] * PAL_SPEED(0.0014000001f);
        *(float *)(particle + 0xC) = *(float *)(particle + 0xC) + 6552.0005f;
    }

    if (motion[1] <= 0.0244f || FastDecTimer(particle + 10) != 0) {
        part_kill(particle);
        return;
    }

    if (motion[1] >= 0.12f) {
        motion[3] = -motion[3];
        motion[1] = motion[1] + motion[3] * PAL_SPEED(0.007f);
    }
    *(float *)(particle + 0xC) = *(float *)(particle + 0xC) + 6552.0005f;
    *(int *)(particle + 4) = (*(int *)(particle + 4) & 0xffffff) | (FloatToInt(motion[1] * 255.0f) << 24);
    motion[2] = motion[2] + 0.0024f;
    if (motion[2] > 1.0f)
        motion[2] = motion[2] - 1.0f;
    *(char *)(particle + 8) = (char)(motion[2] * 255.0f);
    FastVecAdd(particle + 16, particle + 16, (char *)(motion + 4));
}


/* Updates a glow that follows its parent particle, fading its colour and pulsing its alpha, and dies with the parent. */
void part_update_following_glow_pal(char *particle)
{
    float *motion;
    Moby *owner;
    float pulse;

    if (particle == 0)
        return;
    motion = (float *)(particle + 0x20);
    owner = *(char **)motion;
    if (owner == 0 || (owner->state & 0xF0) == 0xF0) {
        part_kill(particle);
        return;
    }
    qcopy(particle + 0x10, owner->position);
    pulse = motion[1] + motion[2];
    motion[1] = pulse;
    if (pulse < 0.0f) {
        part_kill(particle);
        return;
    }
    if (pulse > 0.6f) {
        motion[2] = -motion[2];
        motion[1] = pulse + motion[2];
    }
    motion[4] += -0.02088f;
    if (motion[4] < 0.0f)
        motion[4] = 0.0f;
    motion[5] += -PAL_SPEED(0.01446f);
    if (motion[5] < 0.0f)
        motion[5] = 0.0f;
    motion[6] += -PAL_SPEED(0.0015f);
    if (motion[6] < 0.0f)
        motion[6] = 0.0f;
    *(int *)(particle + 4) = gfx_pack_color_floats(motion[4], motion[5], motion[6], motion[1]);
    motion[3] += 0.00132f;
    if (motion[3] > 1.0f)
        motion[3] -= 1.0f;
    *(char *)(particle + 8) = FloatToInt(motion[3] * 255.0f);
    *(float *)(particle + 0xC) = (*(float **)(particle + 0x20))[0xB] * 3000000.0f + 50000.0f;
}
