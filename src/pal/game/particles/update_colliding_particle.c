#include "common.h"
#include "structs/collision.h"
#include "game/math.h"
#include "game/collision.h"
#include "vector_math.h"
#include "game/particles.h"

#include "structs/hero.h"
#include "structs/vector.h"

typedef struct { Vec4 motion; float r, g, b, alpha; } State_BE400;
typedef struct {
    unsigned char pad0[4]; int colour; unsigned char ticks, pad9; short timer;
    float size; VecQuad position; State_BE400 state;
} ParticleData;
extern CollisionHit g_collision_hit;
extern int g_spherical_world __attribute__((sda));

/* Updates a hot colliding particle: it moves, stops on hitting a wall, cools its colour toward black and dies when faded out (PAL: 50 Hz timings). */
void UpdateCollidingParticle_pal(ParticleData *particle)
{
    Vec4 next, correction;
    Vec4 *position, *collisionPosition, *direction;
    State_BE400 *state;
    float r, g, b;
    int negative;
    if (!particle) return;
    state = &particle->state;
    r = state->r;
    negative = 0;
    g = state->g;
    b = state->b;
    if (r < 0.0f || g < 0.0f || b < 0.0f) {
        r = -r;
        negative = 1;
        g = -g;
        b = -b;
    }
    position = (Vec4 *)&particle->position;
    vec_transform_or_copy(position, position);
    particle->size += -120.00001f;
    FastVecAdd(&next, position, &state->motion);
    collisionPosition = position;
    if (state->motion.f[0] != 0.0f || state->motion.f[1] != 0.0f || state->motion.f[2] != 0.0f) {
        if (CollLine(collisionPosition, &next, 2, g_hero.moby, 0)) {
            particle->position = *(VecQuad *)((u8 *)&g_collision_hit + 0x20);
            vec_clear_128(&state->motion);
            particle->size += particle->size;
        } else {
            particle->position = (&next)->q;
            if (g_spherical_world) {
                float scale;
                direction = &correction;
                gravity_get_up_direction(collisionPosition, direction, 0);
                scale = state->motion.f[3];
                if (scale != 0.0f) scale = -scale;
                else scale = 0.009072f;
                FastVecScale(direction, direction, scale);
                FastVecAdd(&state->motion, &state->motion, direction);
            } else {
                float acceleration = state->motion.f[3];
                if (acceleration != 0.0f) state->motion.f[2] += acceleration;
                else state->motion.f[2] += -0.009072f;
            }
        }
    }
    if (state->alpha <= 0.0f ||
        FastDecTimer(&particle->timer) ||
        particle->size < 0.0f ||
        next.f[0] < 0.01f || next.f[1] < 0.01f || next.f[2] < 0.01f) {
        part_kill(particle);
        return;
    }
    if (!negative) {
        r += -0.012f;
        if (r < 0.0f) r = 0.0f;
        g += -0.036012f;
        if (g < 0.0f) g = 0.0f;
    } else {
        g += -0.012f;
        if (g < 0.0f) {
            g = 0.0f;
        }
        r += -0.036012f;
        if (r < 0.0f) {
            r = 0.0f;
        }
    }
    b += -0.060000002f;
    if (b < 0.0f) b = 0.0f;
    if (state->alpha < 0.0f) state->alpha = 0.0f;
    particle->colour = gfx_pack_color_floats(r, g, b, state->alpha);
    if (negative > 0) {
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
