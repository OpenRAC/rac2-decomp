#include "structs/particle.h"
#include "names.h"
#include "vector_math.h"

/* The type's own data, at Particle.data. */
typedef struct {
    s32 timer; /* frames left */
    u8 unk_04[4];
    f32 spin_speed; /* radians a frame */
    f32 angle;
    s32 max_alpha;
} FadeInOut;

/* Counts a frame off a 32-bit timer; true when it has run out. */
extern int fast_dec_word_timer(void *timer);
extern int g_particle_fade_lifetime __attribute__((sda));

/* Updates a spinning grey particle that fades in over the first quarter of its life and out over the last. */
void part_update_fade_in_out(Particle *particle)
{
    FadeInOut *data = (FadeInOut *)particle->data;
    int alpha;
    u32 shifted_alpha;
    int color;

    if (fast_dec_word_timer(&data->timer)) {
        part_kill(particle);
    } else {
        data->angle = FastAddRotations(data->angle, data->spin_speed);
        particle->spin = FloatToInt(data->angle * 40.743664f /* 128 / pi */) - 128;
        if (data->timer > g_particle_fade_lifetime * 3 / 4) {
            alpha = data->max_alpha * (g_particle_fade_lifetime - data->timer) / (g_particle_fade_lifetime / 4);
        } else if (data->timer < g_particle_fade_lifetime / 4) {
            alpha = data->max_alpha * data->timer / (g_particle_fade_lifetime / 4);
        } else {
            alpha = data->max_alpha;
        }
        shifted_alpha = (u32)alpha << 24;
        switch (particle->blend) {
        case 72: /* it makes what is behind it brighter (assumed) */
            color = shifted_alpha + 0x4F4F4F;
            break;
        default:
            color = shifted_alpha + 0x7F7F7F;
            break;
        }
        particle->color = color;
    }
}
