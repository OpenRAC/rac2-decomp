#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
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
extern u8 g_camera_l22_position[];
extern float FastSin(float), FastAddRotations(float, float), vec_distance_xy(void *, void *);
extern void part_rotate_anchor_table(void), part_get_anchor_position(void *, void *, int), gfx_draw_pulsing_ring(void *);
extern void gfx_add_draw_callback_first(void *, void *);
extern void FastVecScale(void *, void *, float), FastVecAdd(void *, void *, void *);
extern int fast_bsphere_check(void *, float);
extern u8 * part_spawn_bluish_fade(void *, int, int, int);

/* Update existing particles and maintain eight persistent effect slots. */
void part_update_effect_particles_pal(Moby *obj) {
    float p[4], tmp[4], point[4], origin[4], zero[4];
    Controller * ctl = obj->pvars;
    int i, count;
    float distance;
    u8 **slot;

    if (obj->state == 0) {
        int j;
        for (j = 0; j < 8; j++) {
            u8 * v = ctl->particles[j];
            if (v) {
                u8 * s = v + 0x20;
                *(float *)(s + 8) = g_anchor_particle_radius_amplitude * FastSin(*(float *)(s + 0xC)) + g_anchor_particle_radius_base;
                *(float *)(s + 0xC) = FastAddRotations(*(float *)(s + 0xC), g_anchor_particle_phase_steps[j]);
            }
        }
    }
    if (g_effect_owner_moby == obj)
        part_rotate_anchor_table();
    qcopy(p, obj->position);
    FastVecScale(tmp, obj->rot_rows[2], g_anchor_ring_center_up_offset);
    FastVecAdd(p, p, tmp);
    p[3] = 1.0f;
    if (fast_bsphere_check(p, 64.0f) < 0)
        return;
    gfx_add_draw_callback_first(gfx_draw_pulsing_ring, obj);
    if (obj->state)
        return;
    distance = vec_distance_xy(obj->position, g_camera_l22_position);
    if (distance > 30.0f)
        count = 2;
    else if (distance > 10.0f)
        count = 17;
    else
        count = 33;
    for (i = 0, slot = ctl->particles; i < 8; i++, slot++) {
        u8 * v, *old;
        part_get_anchor_position(obj, point, i);
        v = part_spawn_bluish_fade(point, count, 2, 0);
        if (v) {
            u8 * s = v + 0x20;
            qcopy(origin, obj->position);
            qzero_nc(zero);
            FastVecAdd(point, point, zero);
            *(float *)(s + 0x10) = *(float *)(v + 0x10)-origin[0];
            *(float *)(s + 0x14) = *(float *)(v + 0x14)-origin[1];
            *(float *)(s + 0x18) = *(float *)(v + 0x18)-origin[2];
            if (obj->state == 0)
                *(u8 **)(s + 4) = obj;
            else
                *(u8 **)(s + 4) = obj->parent;
            ((ParticleHeader *)v)->colour = g_anchor_particle_colour;
            ((ParticleHeader *)v)->size = g_anchor_trail_particle_size;
        }
        old = *slot;
        if (!old) {
            *slot=part_spawn_bluish_fade(point,0,1,0);
            v = *slot;
            if (v) {
                ParticleState * s = (ParticleState *)(v + 0x20);
                s->angle = 0.0f;
                s->radius = g_anchor_particle_radius_base;
                ((ParticleHeader *) * slot)->size = g_anchor_held_particle_size;
                ((ParticleHeader *) * slot)->colour = g_anchor_particle_colour;
            }
        } else {
            qcopy(old + 0x10, point);
            old[8] += ref_L22_003FC048_08;
        }
    }
}
