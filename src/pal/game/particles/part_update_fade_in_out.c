#include "common.h"
#include "pal_frames.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/particles.h"
#include "structs/particle.h"

extern int g_particle_fade_lifetime __attribute__((sda));

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ s32 alpha;
} PartUpdateFadeInOutState;

/* part_update_fade_in_out_pal, the PAL copy of part_update_fade_in_out: the same C, with the frame count scaled to 50 Hz. */
void part_update_fade_in_out_pal(Particle *particle)
{
    PartUpdateFadeInOutState *state = particle->data;
    int alpha;
    u32 shifted_alpha;
    int color;
    if (fast_dec_word_timer(state)) {
        part_kill(particle);
    } else {
        state->unk_0C = FastAddRotations(state->unk_0C, state->unk_08);
        particle->spin = FloatToInt(state->unk_0C * 40.743664f) - 128;
        if (*(int *)(particle->data) > PAL_FRAMES(g_particle_fade_lifetime) * 3 / 4)
            alpha = state->alpha * (PAL_FRAMES(g_particle_fade_lifetime) - *(int *)(particle->data)) / (PAL_FRAMES(g_particle_fade_lifetime) / 4);
        else if (*(int *)(particle->data) < PAL_FRAMES(g_particle_fade_lifetime) / 4)
            alpha = state->alpha * *(int *)(particle->data) / (PAL_FRAMES(g_particle_fade_lifetime) / 4);
        else
            alpha = state->alpha;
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
