#include "common.h"
#include "pal_units.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/particles.h"
#include "structs/particles/slowing_fade_2.h"

typedef struct {
    f32 velocity[4];
    f32 floor_z; /* it is gone below this */
    u8 spin_speed;
    u8 unk_15[3];
    f32 gravity; /* works from the end of the timer on */
    f32 *carry_velocity; /* added to its own */
} FallingDrift;

extern u8 *g_part_tex_falling_drift_table[];
extern float g_falling_spin_param __attribute__((sda));

/* Falling drift particle: moves by its velocity plus a shared vector, spins, and is freed when
   it passes its height limit. */
void part_update_falling_drift_pal(Particle *particle)
{
    FallingDrift *drift = (FallingDrift *)particle->data;

    if (FastDecTimer(&particle->timer)) {
        drift->velocity[2] -= drift->gravity;
    }
    FastVecAdd(particle->position, particle->position, drift->velocity);
    FastVecAdd(particle->position, particle->position, drift->carry_velocity);
    particle->spin += drift->spin_speed;
    if (particle->texture == g_part_tex_falling_drift_table[0][0]) {
        particle->size += g_falling_spin_param * PAL_SPEED(3500.0002f);
    }
    if (particle->position[2] < drift->floor_z) {
        part_kill(particle);
    }
}
