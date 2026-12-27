#include "common.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/particles.h"
#include "structs/particle.h"

typedef struct {
    f32 velocity[4];
    s32 alpha; /* fades in up to this; counts down while it fades out */
    s32 has_timer; /* 0: it sways, and Particle.timer is the period, a power of 2 */
} FadingSpin;

extern CameraSystem g_camera;
extern int g_particle_spin_counter[] __attribute__((sda));
extern int D_001B1DD4_sda __attribute__((sda));
extern int g_level_frame_count[] __attribute__((sda));
extern char g_particle_spin_vector[] __attribute__((sda));

/* Spinning particle that fades out below the water level and otherwise fades in, then drifts
   and sways. */
void part_update_fading_spin_pal(Particle *particle)
{
    float sway_step[4];
    FadingSpin *data = (FadingSpin *)particle->data;
    float *position;
    int alpha;
    int color;

    if ((particle->position[2] - g_camera.pos[2] < -7.0f)
        || ((data->has_timer != 0) && FastDecTimer(&particle->timer))) {
        alpha = data->alpha - 1;
        data->alpha = alpha;
        if (alpha <= 0) {
            part_kill(particle);
            D_001B1DD4_sda = g_particle_spin_counter[0] - 1;
            return;
        }
        particle->color = (particle->color & PARTICLE_RGB) + (alpha << 24);
    } else {
        color = particle->color;
        if ((color >> 24) < data->alpha) {
            particle->color = color + (1 << 24);
        }
    }
    /* Every other pair of particles in memory turns the other way. */
    if (((int)particle & 0x80) == 0) {
        particle->spin += 2;
    } else {
        particle->spin -= 2;
    }
    position = particle->position;
    FastVecAdd(position, position, data->velocity);
    FastVecAdd(position, position, g_particle_spin_vector);
    if (data->has_timer == 0) {
        s16 period = particle->timer;
        float sway = FastSin((float)(g_level_frame_count[0] & (period - 1)) / (float)period
                                            * 6.2831855f /* 360 degrees */);

        FastVecScale(sway_step, g_camera.matrix[1], sway * PAL_SPEED(PER_SEC(1)));
        FastVecAdd(position, sway_step, position);
    }
}
