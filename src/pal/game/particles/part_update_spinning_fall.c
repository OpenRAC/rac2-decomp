#include "common.h"
#include "pal_units.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/particles.h"
#include "structs/particle.h"
#include "structs/particles/spinning_fall.h"

extern u8 *g_part_tex_spinning_fall_table[];
extern float g_falling_spin_param __attribute__((sda));

/* Spinning particle that falls with growing speed once its timer ends and is freed when it
   passes its height limit. (PAL: 50 Hz timings) */
void part_update_spinning_fall_pal(Particle *particle)
{
    SpinningFall *fall = (SpinningFall *)particle->data;

    if (FastDecTimer(&particle->timer)) {
        fall->velocity[2] -= fall->gravity;
    }
    FastVecAdd(particle->position, particle->position, fall->velocity);
    particle->spin += fall->spin_speed;
    if (particle->texture == g_part_tex_spinning_fall_table[0][0]) {
        particle->size += g_falling_spin_param * PAL_SPEED(3500.0002f);
    }
    if (particle->position[2] < fall->floor_z) {
        part_kill(particle);
    }
}
