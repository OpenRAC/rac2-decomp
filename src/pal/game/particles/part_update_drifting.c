#include "common.h"
#include "pal_units.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/particles.h"
#include "structs/particle.h"
#include "pal_frames.h"

#define DRIFTING_SMALL 1 /* DriftingMotion.flags: it uses the second pair of sizes (small: assumed) */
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

extern float g_drift_decel_param __attribute__((sda));
extern float g_drift_rise_param __attribute__((sda));
extern float g_drift_scale_start_b __attribute__((sda));
extern float g_drift_scale_end_b __attribute__((sda));
extern float g_drift_scale_start_a __attribute__((sda));
extern float g_drift_scale_end_a __attribute__((sda));
#define LERP(lo, hi, t) (((hi) - (lo)) * (t) + (lo))

/* Updates a drifting particle: it slows down, rises, shrinks and blends its colour over its life, and dies when it leaves the world bounds (PAL: 50 Hz timings). */
void part_update_drifting_pal(Particle *particle)
{
    DriftingMotion *motion = (DriftingMotion *)particle->data;
    float speed;
    float time_left;
    float life;
    float life_ratio;

    particle->spin += motion->spin_speed;
    FastVecAdd(particle->position, particle->position, motion->velocity);
    speed = -FastVecLength(motion->velocity);
    math_step_value_toward_target(&motion->distance_left, &speed, 0.0f, 0.0f, g_drift_decel_param * PAL_ACCEL(PER_SEC_SQ(1)),
                                  speed);
    vec_scale_to_length(motion->velocity, motion->velocity, -speed);
    particle->position[2] += g_drift_rise_param * PAL_SPEED(PER_SEC(1));
    time_left = IntToFloat(particle->timer);
    life = IntToFloat(motion->life);
    life_ratio = time_left / life;
    if (motion->flags & DRIFTING_SMALL) {
        particle->size = LERP(g_drift_scale_start_b, g_drift_scale_end_b, life_ratio) * 210000.0f;
    } else {
        particle->size = LERP(g_drift_scale_start_a, g_drift_scale_end_a, life_ratio) * 210000.0f;
    }
    particle->color = FastTweenColor(motion->color_end, motion->color_start, life_ratio);
    if (particle->timer < PAL_FRAMES(15)) {
        time_left = IntToFloat(particle->timer);
        life = IntToFloat(PAL_FRAMES(10));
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
