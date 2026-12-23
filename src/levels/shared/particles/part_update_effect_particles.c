#include "common.h"

typedef struct {
    u8 pad[0x60];
    u8 * particles[8];
} Controller;
typedef struct {
    u8 pad[4];
    int colour;
    u8 pad08[4];
    float size;
} ParticleHeader;
typedef struct {
    u8 pad[8];
    float radius;
    float angle;
} ParticleState;

extern float g_anchor_particle_phase_steps[8] __attribute__((sda));
extern float g_anchor_particle_radius_amplitude __attribute__((sda)), g_anchor_particle_radius_base __attribute__((sda)), g_anchor_ring_center_up_offset __attribute__((sda));
extern float g_anchor_trail_particle_size __attribute__((sda)), g_anchor_held_particle_size __attribute__((sda));
extern int g_anchor_particle_colour __attribute__((sda));
extern u8 ref_L22_003FC048_08 __attribute__((sda));
extern u8 * g_effect_owner_moby;
extern u8 g_tether_origin[];
extern float math_fast_sin_or_cos_b(float), FastAddRotations(float, float), vec_distance_xy(void *, void *);
extern void part_rotate_anchor_table(void), part_get_anchor_position(void *, void *, int), gfx_draw_pulsing_ring(void *);
extern void gfx_add_draw_callback_first(void *, void *);
extern void FastVecScale(void *, void *, float), FastVecAdd(void *, void *, void *);
extern int math_fast_helper_a(void *, float);
extern u8 * part_spawn_bluish_fade(void *, int, int, int);

/* Update existing particles and maintain eight persistent effect slots. */
void part_update_effect_particles(u8 * moby) {
    float center[4], center_offset[4], anchor[4], moby_position[4], zero[4];
    Controller * pvars = *(Controller **)(moby + 0x68);
    int i, particle_life;
    float distance;
    u8 **slot;

    if (moby[0x20] == 0) {
        int j;
        for (j = 0; j < 8; j++) {
            u8 * particle = pvars->particles[j];
            if (particle) {
                u8 * particle_vars = particle + 0x20;
                *(float *)(particle_vars + 8) = g_anchor_particle_radius_amplitude * math_fast_sin_or_cos_b(*(float *)(particle_vars + 12)) + g_anchor_particle_radius_base;
                *(float *)(particle_vars + 12) = FastAddRotations(*(float *)(particle_vars + 12), g_anchor_particle_phase_steps[j]);
            }
        }
    }
    if (g_effect_owner_moby == moby)
        part_rotate_anchor_table();
    qcopy(center, moby + 0x10);
    FastVecScale(center_offset, moby + 0xE0, g_anchor_ring_center_up_offset);
    FastVecAdd(center, center, center_offset);
    center[3] = 1.0f;
    if (math_fast_helper_a(center, 64.0f) < 0)
        return;
    gfx_add_draw_callback_first(gfx_draw_pulsing_ring, moby);
    if (moby[0x20])
        return;
    distance = vec_distance_xy(moby + 0x10, g_tether_origin);
    if (distance > 30.0f)
        particle_life = 2;
    else if (distance > 10.0f)
        particle_life = 20;
    else
        particle_life = 40;
    for (i = 0, slot = pvars->particles; i < 8; i++, slot++) {
        u8 * particle, *held_particle;
        part_get_anchor_position(moby, anchor, i);
        particle = part_spawn_bluish_fade(anchor, particle_life, 2, 0);
        if (particle) {
            u8 * particle_vars = particle + 0x20;
            qcopy(moby_position, moby + 0x10);
            qzero_nc(zero);
            FastVecAdd(anchor, anchor, zero);
            *(float *)(particle_vars + 0x10) = *(float *)(particle + 0x10)-moby_position[0];
            *(float *)(particle_vars + 0x14) = *(float *)(particle + 0x14)-moby_position[1];
            *(float *)(particle_vars + 0x18) = *(float *)(particle + 0x18)-moby_position[2];
            if (moby[0x20] == 0)
                *(u8 **)(particle_vars + 4) = moby;
            else
                *(u8 **)(particle_vars + 4) = *(u8 **)(moby + 0xB8);
            ((ParticleHeader *)particle)->colour = g_anchor_particle_colour;
            ((ParticleHeader *)particle)->size = g_anchor_trail_particle_size;
        }
        held_particle = *slot;
        if (!held_particle) {
            *slot=part_spawn_bluish_fade(anchor,0,1,0);
            particle = *slot;
            if (particle) {
                ParticleState * particle_vars = (ParticleState *)(particle + 0x20);
                particle_vars->angle = 0.0f;
                particle_vars->radius = g_anchor_particle_radius_base;
                ((ParticleHeader *) * slot)->size = g_anchor_held_particle_size;
                ((ParticleHeader *) * slot)->colour = g_anchor_particle_colour;
            }
        } else {
            qcopy(held_particle + 0x10, anchor);
            held_particle[8] += ref_L22_003FC048_08;
        }
    }
}
