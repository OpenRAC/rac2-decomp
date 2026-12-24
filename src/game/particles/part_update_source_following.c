#include "structs/particle.h"
#include "vector_math.h"

/* The type's own data, at Particle.data. */
typedef struct {
    Particle *source; /* the particle it belongs to */
    f32 size_factor; /* its size is the source's with this factor */
    f32 extra_size; /* and this more */
    f32 alpha; /* 0 to 1 */
    f32 source_alpha; /* how much of the source's alpha it adds */
    f32 alpha_step;
} SourceFollowing;

/* Keeps a light around another particle, with its place and turn, and fades it in or out. It goes when that does. */
void part_update_source_following(Particle *particle)
{
    SourceFollowing *data;
    Particle *source;
    float alpha;
    float total_alpha;
    u32 color;

    if (particle == 0) {
        return;
    }
    data = (SourceFollowing *)particle->data;
    source = data->source;
    /* Bit 7 of unk_01: the particle is gone. */
    if ((source == 0) || (source->unk_01 & 0x80)) {
        part_kill(particle);
        return;
    }
    qcopy(particle->position, source->position);
    particle->spin = source->spin;
    particle->size = source->size * data->size_factor + data->extra_size;
    alpha = data->alpha + data->alpha_step;
    data->alpha = alpha;
    if (alpha < 0.0f) {
        data->alpha = 0.0f;
        return;
    }
    if (1.0f < alpha) {
        data->alpha = 1.0f;
    }
    color = particle->color & PARTICLE_RGB;
    total_alpha = (IntToFloat(((u8 *)&data->source->color)[3]) / 256.0f) * data->source_alpha + data->alpha;
    particle->color = color | (FloatToInt(total_alpha * 256.0f) << 24);
}
