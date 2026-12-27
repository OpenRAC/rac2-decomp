#include "common.h"
#include "pal_frames.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/particles.h"
#include "structs/particle.h"

extern int g_particle_fade_lifetime __attribute__((sda));

/* part_update_fade_in_out_pal, the PAL copy of part_update_fade_in_out: the same C, with the frame count scaled to 50 Hz. */
void part_update_fade_in_out_pal(Particle *particle)
{
    char *state = particle->data;
    int alpha;
    u32 shifted_alpha;
    int color;
    if (fast_dec_word_timer(state)) {
        part_kill(particle);
    } else {
        *(float *)(state + 0xC) = FastAddRotations(*(float *)(state + 0xC), *(float *)(state + 8));
        particle->spin = FloatToInt(*(float *)(state + 0xC) * 40.743664f) - 128;
        if (*(int *)(particle->data) > PAL_FRAMES(g_particle_fade_lifetime) * 3 / 4)
            alpha = *(int *)(state + 0x10) * (PAL_FRAMES(g_particle_fade_lifetime) - *(int *)(particle->data)) / (PAL_FRAMES(g_particle_fade_lifetime) / 4);
        else if (*(int *)(particle->data) < PAL_FRAMES(g_particle_fade_lifetime) / 4)
            alpha = *(int *)(state + 0x10) * *(int *)(particle->data) / (PAL_FRAMES(g_particle_fade_lifetime) / 4);
        else
            alpha = *(int *)(state + 0x10);
        shifted_alpha = (unsigned int)alpha << 24;
        switch ((unsigned char)particle->blend) {
        case 72:
            color = shifted_alpha + 0x004f4f4f;
            break;
        default:
            color = shifted_alpha + 0x7F7F7F;
            break;
        }
        particle->color = color;
    }
}
