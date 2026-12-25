#include "structs/anchor_ring.h"
#include "structs/moby.h"
#include "vector_math.h"

extern float g_anchor_particle_phase_steps[ANCHOR_COUNT] __attribute__((sda));
extern float g_anchor_particle_radius_amplitude __attribute__((sda));
extern float g_anchor_particle_radius_base __attribute__((sda));
extern float g_anchor_ring_center_up_offset __attribute__((sda));
extern float g_anchor_trail_particle_size __attribute__((sda));
extern float g_anchor_held_particle_size __attribute__((sda));
extern int g_anchor_particle_colour __attribute__((sda));
extern u8 ref_L22_003FC048_08 __attribute__((sda)); /* linker name; the spin speed of a light */
extern Moby *g_effect_owner_moby;
extern f32 g_tether_origin[]; /* the position of the hero (assumed) */
extern void part_rotate_anchor_table(void);
extern void part_get_anchor_position(Moby *moby, void *out_position, int index);
extern void gfx_draw_pulsing_ring(void *moby);
extern void gfx_add_draw_callback_first(void *draw, void *moby);
extern int math_fast_helper_a(void *sphere, float distance); /* below 0: it is out of view (assumed) */
extern Particle *part_spawn_bluish_fade(void *position, int life, int mode, int transforms);

/* The modes of part_spawn_bluish_fade. */
#define LIGHT_STAYS 1
#define LIGHT_FOLLOWS_MOBY 2

/* Updates the eight lights that circle around a moby. In its first state each light keeps its own particle and leaves
   a trail, which is longer when the hero is near. */
void part_update_effect_particles(Moby *moby)
{
    float center[4], center_offset[4], anchor[4], moby_position[4], zero[4];
    AnchorRing *ring = moby->pvars;
    int i, trail_life;
    float distance;
    Particle **slot;

    if (moby->state == 0) {
        int j;

        for (j = 0; j < ANCHOR_COUNT; j++) {
            Particle *particle = ring->lights[j];

            if (particle) {
                AnchorLight *light = ANCHOR_LIGHT(particle);

                light->radius = g_anchor_particle_radius_amplitude * math_fast_sin_or_cos_b(light->angle)
                                + g_anchor_particle_radius_base;
                light->angle = FastAddRotations(light->angle, g_anchor_particle_phase_steps[j]);
            }
        }
    }
    /* The table is shared, so only one moby turns it. */
    if (g_effect_owner_moby == moby) {
        part_rotate_anchor_table();
    }
    qcopy(center, moby->position);
    FastVecScale(center_offset, moby->rot_rows[2], g_anchor_ring_center_up_offset);
    FastVecAdd(center, center, center_offset);
    center[3] = 1.0f;
    if (math_fast_helper_a(center, 64.0f) < 0) {
        return;
    }
    gfx_add_draw_callback_first(gfx_draw_pulsing_ring, moby);
    if (moby->state) {
        return;
    }
    distance = vec_distance_xy(moby->position, g_tether_origin);
    if (distance > 30.0f) {
        trail_life = 2;
    } else if (distance > 10.0f) {
        trail_life = 20;
    } else {
        trail_life = 40;
    }
    for (i = 0, slot = ring->lights; i < ANCHOR_COUNT; i++, slot++) {
        Particle *trail, *held;

        part_get_anchor_position(moby, anchor, i);
        trail = part_spawn_bluish_fade(anchor, trail_life, LIGHT_FOLLOWS_MOBY, 0);
        if (trail) {
            AnchorLight *light = ANCHOR_LIGHT(trail);

            qcopy(moby_position, moby->position);
            qzero_nc(zero);
            FastVecAdd(anchor, anchor, zero);
            light->offset[0] = trail->position[0] - moby_position[0];
            light->offset[1] = trail->position[1] - moby_position[1];
            light->offset[2] = trail->position[2] - moby_position[2];
            if (moby->state == 0) {
                light->owner = moby;
            } else {
                light->owner = moby->parent;
            }
            trail->color = g_anchor_particle_colour;
            trail->size = g_anchor_trail_particle_size;
        }
        held = *slot;
        if (!held) {
            *slot = part_spawn_bluish_fade(anchor, 0, LIGHT_STAYS, 0);
            trail = *slot;
            if (trail) {
                AnchorLight *light = ANCHOR_LIGHT(trail);

                light->angle = 0.0f;
                light->radius = g_anchor_particle_radius_base;
                (*slot)->size = g_anchor_held_particle_size;
                (*slot)->color = g_anchor_particle_colour;
            }
        } else {
            qcopy(held->position, anchor);
            held->spin += ref_L22_003FC048_08;
        }
    }
}
