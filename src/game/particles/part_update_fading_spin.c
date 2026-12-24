#include "structs/particle.h"
#include "vector_math.h"

/* The type's own data, at Particle.data. */
typedef struct {
    f32 velocity[4];
    s32 alpha; /* fades in up to this; counts down while it fades out */
    s32 has_timer; /* 0: it sways, and Particle.timer is the period, a power of 2 */
} FadingSpin;

extern float g_water_level_threshold; /* the height of the camera: the z of g_camera_eye_state */
extern int g_particle_spin_counter[] __attribute__((sda));
/* KEPT: a second name for g_particle_spin_counter. The game stores it through $gp but reads it by its address. */
extern int D_001B1DD4_sda __attribute__((sda));
extern int g_game_time[] __attribute__((sda));
extern char g_particle_spin_vector[] __attribute__((sda));
extern char g_sway_vector[];

extern float math_fast_sin_or_cos_b(float angle);

/* Updates a drifting, spinning particle: it fades in, may sway, and fades out when its time is up or it is more than 7
   below the camera. */
void part_update_fading_spin(Particle *particle)
{
    float sway_step[4];
    FadingSpin *data = (FadingSpin *)particle->data;
    float *position;
    int alpha;
    int color;

    if ((particle->position[2] - g_water_level_threshold < -7.0f)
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
        float sway = math_fast_sin_or_cos_b((float)(g_game_time[0] & (period - 1)) / (float)period
                                            * 6.2831855f /* 360 degrees */);

        FastVecScale(sway_step, g_sway_vector, sway * 0.016666668f);
        FastVecAdd(position, sway_step, position);
    }
}
