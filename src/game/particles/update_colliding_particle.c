#include "common.h"

/* func_002BE400 in its own unit: -fno-gcse (config/cflags.txt) keeps the separate
 * collision position pointer at the collision call, as retail does. */

/* Update a moving particle, preserving its signed colour-decay convention. */
typedef int TI128_BE400 __attribute__((mode(TI)));
typedef struct { float x, y, z, w; } Vec4_BE400 __attribute__((aligned(16)));
typedef struct { Vec4_BE400 motion; float r, g, b, alpha; } State_BE400;
typedef struct {
    unsigned char pad0[4]; int colour; unsigned char ticks, pad9; short timer;
    float size; TI128_BE400 position; State_BE400 state;
} Particle_BE400;
extern void vec_transform_or_copy(void *, void *);
extern void FastVecAdd(Vec4_BE400 *, Vec4_BE400 *, Vec4_BE400 *);
extern int CollLine(Vec4_BE400 *, Vec4_BE400 *, int, int, int);
extern void vec_clear_128(Vec4_BE400 *);
extern void cam_compute_view_direction(char *, char *, int);
extern void FastVecScale(Vec4_BE400 *, Vec4_BE400 *, float);
extern int FastDecTimer(short *);
extern void part_kill(void *);
extern int gfx_pack_color_floats(float, float, float, float);
extern int g_hero_moby;
extern Vec4_BE400 g_coll_hit_position;
extern int g_ground_check_inhibit __attribute__((sda));

/* Moves a falling particle each frame, stops it where it hits something, fades its color and
   kills it when it expires or leaves the world. Negative color components mark a variant in
   which red, not green, fades fastest. */
void UpdateCollidingParticle(Particle_BE400 *particle)
{
    Vec4_BE400 next_position, pull;
    Vec4_BE400 *position, *collision_position, *pull_ptr;
    State_BE400 *state;
    float r, g, b;
    int red_fades_first;
    if (!particle) return;
    state = &particle->state;
    r = state->r;
    red_fades_first = 0;
    g = state->g;
    b = state->b;
    if (r < 0.0f || g < 0.0f || b < 0.0f) {
        r = -r;
        red_fades_first = 1;
        g = -g;
        b = -b;
    }
    position = (Vec4_BE400 *)&particle->position;
    vec_transform_or_copy(position, position);
    particle->size += -100.0f;
    FastVecAdd(&next_position, position, &state->motion);
    collision_position = position;
    if (state->motion.x != 0.0f || state->motion.y != 0.0f || state->motion.z != 0.0f) {
        if (CollLine(collision_position, &next_position, 2, g_hero_moby, 0)) {
            particle->position = *(TI128_BE400 *)&g_coll_hit_position;
            vec_clear_128(&state->motion);
            particle->size += particle->size;
        } else {
            particle->position = *(TI128_BE400 *)&next_position;
            /* With this flag set, gravity acts along a direction computed from the particle's
               position instead of along z. */
            if (g_ground_check_inhibit) {
                float scale;
                pull_ptr = &pull;
                cam_compute_view_direction((char *)collision_position, (char *)pull_ptr, 0);
                scale = state->motion.w;
                if (scale != 0.0f) scale = -scale;
                else scale = 0.0063f;
                FastVecScale(pull_ptr, pull_ptr, scale);
                FastVecAdd(&state->motion, &state->motion, pull_ptr);
            } else {
                float acceleration = state->motion.w;
                if (acceleration != 0.0f) state->motion.z += acceleration;
                else state->motion.z += -0.0063f;
            }
        }
    }
    if (state->alpha <= 0.0f ||
        FastDecTimer(&particle->timer) ||
        particle->size < 0.0f ||
        next_position.x < 0.01f || next_position.y < 0.01f || next_position.z < 0.01f) {
        part_kill(particle);
        return;
    }
    if (!red_fades_first) {
        r += -0.01f;
        if (r < 0.0f) r = 0.0f;
        g += -0.03001f;
        if (g < 0.0f) g = 0.0f;
    } else {
        g += -0.01f;
        if (g < 0.0f) g = 0.0f;
        r += -0.03001f;
        if (r < 0.0f) r = 0.0f;
    }
    b += -0.05f;
    if (b < 0.0f) b = 0.0f;
    if (state->alpha < 0.0f) state->alpha = 0.0f;
    particle->colour = gfx_pack_color_floats(r, g, b, state->alpha);
    if (red_fades_first > 0) {
        state->r = -r;
        state->g = -g;
        state->b = -b;
    } else {
        state->r = r;
        state->g = g;
        state->b = b;
    }
    --particle->ticks;
}
