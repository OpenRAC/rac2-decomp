#include "common.h"
#include "game/render.h"
#include "game/math.h"
#include "game/particles.h"
#include "vector_math.h"

#include "structs/moby.h"
#include "structs/anchor_ring.h"
#include "game/hero.h"

#define LIGHT_STAYS 1
#define LIGHT_FOLLOWS_MOBY 2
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
extern u8 g_light_spin_speed __attribute__((sda));
extern Moby *g_effect_owner_moby;
extern f32 g_camera_position_l22[];

/* Update existing particles and maintain eight persistent effect slots. */
void part_update_effect_particles_pal(Moby *moby)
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

                light->radius = g_anchor_particle_radius_amplitude * FastSin(light->angle)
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
    if (fast_bsphere_check(center, 64.0f) < 0) {
        return;
    }
    gfx_add_draw_callback_first(gfx_draw_pulsing_ring, moby);
    if (moby->state) {
        return;
    }
    distance = vec_distance_xy(moby->position, g_camera_position_l22);
    if (distance > 30.0f) {
        trail_life = 2;
    } else if (distance > 10.0f) {
        trail_life = 17;
    } else {
        trail_life = 33;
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
            held->spin += g_light_spin_speed;
        }
    }
}
