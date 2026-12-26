/* DrawAndReleaseObjectParticles: draw every particle in the pool that belongs to an object, then release them.
   Its own unit for -fno-gcse: each loop loads the pool's address in its own preheader. The pool
   address is an int in the first loop so that the counter survives and the loop test stays on i. */
#include "common.h"
#include "structs/effect_record.h"
#include "vector_math.h"


typedef struct {
    float v[4];
    float f10;
    float phase;
    float half_size;
    int f1C;
    int f20;
    int f24;
    int f28;
    int pad2C;
    int f30;
    int f34;
    void *owner;
    int pad3C;
} F328Tail;


extern EffectRecord g_object_particles[300];
extern void gfx_set_gs_register_constant(void);
extern void stub_no_op(void);
extern void gfx_draw_billboard_quad_with_uv(void *, int, float **, float, float, float);
extern void part_draw_object_particle(char *);

/* Draws every particle that belongs to an object, first as soft glows and then as flat quads. */
void DrawAndReleaseObjectParticles(void *owner) {
    float glow_position[4] __attribute__((aligned(16)));
    float max_alpha, fade, wave, pulse, b;
    int i, alpha;

    gfx_set_gs_register_constant();
    max_alpha = 128.0f;
    for (i = 0; i < 300; i++) {
        int base = (int)g_object_particles;
        EffectRecord *particle = (EffectRecord *)(base + i * 80);
        float *pos = particle->position;
        if (particle->owner != owner)
            continue;
        if (particle->timer < (particle->life >> 1))
            fade = IntToFloat(particle->timer) / IntToFloat((particle->life >> 1));
        else
            fade = 1.0f;
        alpha = FloatToInt(fade * max_alpha);
        wave = FastCos(particle->angle);
        pulse = (wave + 1.0f) * 0.5f;
        b = pulse * (fade * -0.025f);
        glow_position[2] = glow_position[1] = glow_position[0] = wave * 0.05f;
        FastVecAdd(glow_position, glow_position, pos);
        gfx_draw_billboard_quad_with_uv(glow_position, alpha, 0, (particle->size + particle->size) * pulse, b, 0.08f);
    }
    stub_no_op();
    for (i = 0; i < 300; i++) {
        EffectRecord *base = g_object_particles;
        EffectRecord *particle = &base[i];
        if (particle->owner == owner)
            part_draw_object_particle((char *)particle);
    }
}
