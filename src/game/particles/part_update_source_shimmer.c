#include "structs/moby.h"
#include "structs/particle.h"
#include "vector_math.h"

/* The type's own data, at Particle.data. */
typedef struct {
    s32 unk_00;
    Moby *source;
    s32 frame; /* 0 to 30; each picture stays for two */
} SourceShimmer;

extern float g_source_shimmer_particle_size __attribute__((sda));
extern int g_source_shimmer_particle_color __attribute__((sda));
extern float g_source_shimmer_offset_length __attribute__((sda));
extern unsigned char g_source_shimmer_spin_step __attribute__((sda));
extern float g_source_shimmer_camera_position[];
extern unsigned char *g_source_shimmer_texture_table[];

/* Keeps a spinning, animated particle on its source, a little away from the camera, while its timer is not 0. */
void part_update_source_shimmer(Particle *particle)
{
    float from_camera[4];
    SourceShimmer *data = (SourceShimmer *)particle->data;
    int picture;

    particle->size = g_source_shimmer_particle_size;
    particle->color = g_source_shimmer_particle_color;
    particle->spin += g_source_shimmer_spin_step;
    FastVecSub(from_camera, data->source->position, g_source_shimmer_camera_position);
    vec_scale_to_length(from_camera, from_camera, g_source_shimmer_offset_length);
    FastVecAdd(particle->position, data->source->position, from_camera);
    picture = FloatToInt((float)(data->frame / 2));
    particle->texture = g_source_shimmer_texture_table[0][picture];
    data->frame++;
    if (data->frame >= 31) {
        data->frame = 0;
    }
    if (particle->timer == 0) {
        part_kill(particle);
    }
}
