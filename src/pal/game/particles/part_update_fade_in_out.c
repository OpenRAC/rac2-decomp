#include "common.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/particles.h"

extern int g_particle_fade_lifetime __attribute__((sda));

/* part_update_fade_in_out_pal, the PAL copy of part_update_fade_in_out: the same C, with the frame count scaled to 50 Hz. */
void part_update_fade_in_out_pal(char *particle)
{
    char *state = particle + 32;
    int alpha;
    unsigned int shifted;
    int color;
    if (fast_dec_word_timer(state)) {
        part_kill(particle);
    } else {
        *(float *)(state + 0xC) = FastAddRotations(*(float *)(state + 0xC), *(float *)(state + 8));
        particle[8] = FloatToInt(*(float *)(state + 0xC) * 40.7436637878418f) - 128;
        if (*(int *)(particle + 0x20) > ((g_particle_fade_lifetime * 5 + 2) / 6) * 3 / 4)
            alpha = *(int *)(state + 0x10) * (((g_particle_fade_lifetime * 5 + 2) / 6) - *(int *)(particle + 0x20)) / (((g_particle_fade_lifetime * 5 + 2) / 6) / 4);
        else if (*(int *)(particle + 0x20) < ((g_particle_fade_lifetime * 5 + 2) / 6) / 4)
            alpha = *(int *)(state + 0x10) * *(int *)(particle + 0x20) / (((g_particle_fade_lifetime * 5 + 2) / 6) / 4);
        else
            alpha = *(int *)(state + 0x10);
        shifted = (unsigned int)alpha << 24;
        switch ((unsigned char)particle[3]) {
        case 72:
            color = shifted + 0x004f4f4f;
            break;
        default:
            color = shifted + 0x007f7f7f;
            break;
        }
        *(int *)(particle + 4) = color;
    }
}
