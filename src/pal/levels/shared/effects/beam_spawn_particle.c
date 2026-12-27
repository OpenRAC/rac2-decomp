/* beam_spawn_particle_pal, the PAL copy of beam_spawn_particle (flags in config/cflags.txt: -O2 -G8 -ffunction-sections -g). */
#include "common.h"
#include "moby_classes.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/gameplay.h"
extern float g_beam_particle_spin_min __attribute__((sda));
extern float g_beam_particle_spin_max __attribute__((sda));
extern float g_beam_particle_scale_max __attribute__((sda));
extern float g_beam_particle_scale_min __attribute__((sda));
extern float g_beam_particle_speed_min __attribute__((sda));
extern float g_beam_particle_speed_max __attribute__((sda));
extern int g_beam_particle_duration_min __attribute__((sda));
extern int g_beam_particle_duration_max __attribute__((sda));
extern float g_beam_particle_drift_min __attribute__((sda));
extern float g_beam_particle_drift_high_a __attribute__((sda));
extern float g_beam_particle_drift_high_b __attribute__((sda));

/* The pool's measured stride is 112 bytes, including both nine-float arrays. */
typedef struct {
    VecQuad position;
    short duration, active;
    float angle, spin, scale, reciprocal, drift;
    float phase[9], speed[9];
} BeamParticle;

/* Takes a free slot in the beam particle pool and gives it a random angle, spin, size, lifetime and drift (PAL: lifetimes at 50 Hz). */
void beam_spawn_particle_pal(VecQuad *position, int index)
{
    char *base = level_get_slot_body(MOBY_CLASS_PULSE_RIFLE, index);
    BeamParticle *entry;
    int i, j;
    for (i = 0, entry = (BeamParticle *)base; i < 80; ++i, ++entry) {
        if (entry->active == 0) {
            float high;
            entry->active = 1;
            qcopy(&entry->position, position);
            entry->angle = math_random_angle();
            entry->spin = math_random_signed_float_range(g_beam_particle_spin_min, g_beam_particle_spin_max) * DEG(1);
            entry->scale = math_random_float_range(g_beam_particle_scale_min, g_beam_particle_scale_max);
            entry->duration = PAL_FRAMES(math_random_int_range(g_beam_particle_duration_min, g_beam_particle_duration_max));
            entry->reciprocal = 1.0f / IntToFloat(entry->duration);
            if (g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON)
                high = g_beam_particle_drift_high_b;
            else
                high = g_beam_particle_drift_high_a;
            entry->drift = math_random_float_range(g_beam_particle_drift_min, high) * PAL_SPEED(PER_SEC(1));
            for (j = 0; j < 9; j++) {
                ((BeamParticle *)base)[i].phase[j] = 0.0f;
                ((BeamParticle *)base)[i].speed[j] = math_random_float_range(g_beam_particle_speed_min, g_beam_particle_speed_max);
            }
            return;
        }
    }
}
