/* KEPT: built with -G8, because the tuning floats are small data, and with -g, which keeps two nops in front of each
   division. The two sizes stay two whole LERP statements; the compiler merges their common end. */
#include "structs/particle.h"
#include "vector_math.h"

/* The type's own data, at Particle.data. */
typedef struct {
    f32 velocity[4];
    f32 distance_left; /* how far it still flies */
    s32 color_start;
    s32 color_end;
    u8 unk_1C;
    u8 life; /* what the timer started with */
    u8 spin_speed;
    u8 flags;
} DriftingMotion;

#define DRIFTING_SMALL 1 /* DriftingMotion.flags: it uses the second pair of sizes (small: assumed) */

extern float g_drift_decel_param __attribute__((sda));
extern float g_drift_rise_param __attribute__((sda));
extern float g_drift_scale_start_b __attribute__((sda));
extern float g_drift_scale_end_b __attribute__((sda));
extern float g_drift_scale_start_a __attribute__((sda));
extern float g_drift_scale_end_a __attribute__((sda));

extern float math_step_value_toward_target(void *value, float *speed, float target, float step, float acceleration,
                                           float max_speed);

#define LERP(from, to, amount) (((to) - (from)) * (amount) + (from))

/* Updates a drifting particle: it slows down until it has flown its distance, rises, and goes from one size and
   colour to another. It dies when its time is over or it leaves the level, sooner when it stands still. */
void part_update_drifting(Particle *particle)
{
    DriftingMotion *motion = (DriftingMotion *)particle->data;
    float speed;
    float time_left;
    float life;
    float life_ratio;

    particle->spin += motion->spin_speed;
    FastVecAdd(particle->position, particle->position, motion->velocity);
    speed = -FastVecLength(motion->velocity);
    math_step_value_toward_target(&motion->distance_left, &speed, 0.0f, 0.0f, g_drift_decel_param * 0.00027777778f,
                                  speed);
    vec_scale_to_length(motion->velocity, motion->velocity, -speed);
    particle->position[2] += g_drift_rise_param * 0.016666667f;
    time_left = IntToFloat(particle->timer);
    life = IntToFloat(motion->life);
    life_ratio = time_left / life;
    if (motion->flags & DRIFTING_SMALL) {
        particle->size = LERP(g_drift_scale_start_b, g_drift_scale_end_b, life_ratio) * 210000.0f;
    } else {
        particle->size = LERP(g_drift_scale_start_a, g_drift_scale_end_a, life_ratio) * 210000.0f;
    }
    particle->color = FastTweenColor(motion->color_end, motion->color_start, life_ratio);
    if (particle->timer < 15) {
        time_left = IntToFloat(particle->timer);
        life = IntToFloat(10);
        particle->color = FastTweenColor(particle->color & PARTICLE_RGB, particle->color, time_left / life);
    }
    if ((particle->position[0] < 2.0f) || (particle->position[0] > 1021.0f)
        || (particle->position[1] < 2.0f) || (particle->position[1] > 1021.0f)
        || (particle->position[2] < 2.0f) || (particle->position[2] > 1021.0f)
        || FastDecTimer(&particle->timer)) {
        part_kill(particle);
        return;
    }
    if (motion->distance_left < 0.01f) {
        particle->timer--;
    }
}
