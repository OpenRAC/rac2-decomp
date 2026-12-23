/* func_00329488: draw every particle in the pool that belongs to an object, then release them.
   Its own unit for -fno-gcse: each loop loads the pool's address in its own preheader. The pool
   address is an int in the first loop so that the counter survives and the loop test stays on i. */
#include "common.h"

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

typedef struct {
    float m[4];
    F328Tail t;
} F328Particle;

extern F328Particle g_object_particles[300];
extern float IntToFloat(int);
extern int FloatToInt(float);
extern float math_fast_sin_or_cos_a(float);
extern void gfx_set_gs_register_constant(void);
extern void stub_no_op(void);
extern void gfx_draw_billboard_quad_with_uv(float, float, float, void *, int, float **);
extern void FastVecAdd(void *, void *, void *);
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
        F328Particle *particle = (F328Particle *)(base + i * 80);
        float *pos = particle->m;
        if (particle->t.owner != owner)
            continue;
        if (particle->t.f30 < (particle->t.f34 >> 1))
            fade = IntToFloat(particle->t.f30) / IntToFloat((particle->t.f34 >> 1));
        else
            fade = 1.0f;
        alpha = FloatToInt(fade * max_alpha);
        wave = math_fast_sin_or_cos_a(particle->t.phase);
        pulse = (wave + 1.0f) * 0.5f;
        b = pulse * (fade * -0.025f);
        glow_position[2] = glow_position[1] = glow_position[0] = wave * 0.05f;
        FastVecAdd(glow_position, glow_position, pos);
        gfx_draw_billboard_quad_with_uv((particle->t.half_size + particle->t.half_size) * pulse, b, 0.08f, glow_position, alpha, 0);
    }
    stub_no_op();
    for (i = 0; i < 300; i++) {
        F328Particle *base = g_object_particles;
        F328Particle *particle = &base[i];
        if (particle->t.owner == owner)
            part_draw_object_particle((char *)particle);
    }
}
