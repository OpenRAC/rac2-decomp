#include "names.h"
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecAdd(char *, char *, char *);
extern int FloatToInt(float);
extern void part_kill(void *);

typedef struct {
    int opaque;
    char *source;
    int frame;
} ParticleContext_C01F8;

typedef struct {
    unsigned short opaque0;
    unsigned char texture, opaque3;
    int color;
    unsigned char rotation, opaque9;
    short timer;
    float size;
    float position[4];
    ParticleContext_C01F8 context;
} Particle_C01F8;

extern float g_source_shimmer_particle_size __attribute__((sda));
extern int g_source_shimmer_particle_color __attribute__((sda));
extern float g_source_shimmer_offset_length __attribute__((sda));
extern unsigned char g_source_shimmer_spin_step __attribute__((sda));
extern float g_source_shimmer_camera_position[];
extern unsigned char *g_source_shimmer_texture_table[];

/* Keeps a shimmering particle next to its source object and cycles its brightness. It disappears when its timer ends. */
void part_update_source_shimmer(Particle_C01F8 *self) {
    float offset[4];
    ParticleContext_C01F8 *context = &self->context;
    int shadeIndex;

    self->size = g_source_shimmer_particle_size;
    self->color = g_source_shimmer_particle_color;
    self->rotation += g_source_shimmer_spin_step;
    FastVecSub(offset, context->source + 0x10, g_source_shimmer_camera_position);
    vec_scale_to_length(offset, offset, g_source_shimmer_offset_length);
    FastVecAdd((char *)self->position, context->source + 0x10, (char *)offset);
    shadeIndex = FloatToInt((float)(context->frame / 2));
    self->texture = g_source_shimmer_texture_table[0][shadeIndex];
    context->frame++;
    if (context->frame >= 31) context->frame = 0;
    if (self->timer == 0) part_kill(self);
}
