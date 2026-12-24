#include "structs/particle.h"
#include "vector_math.h"

/* The type's own data, at Particle.data. Speeds and distances are in 1/128 units. */
typedef struct {
    f32 direction[3];
    s32 color; /* without its alpha */
    u8 spin_speed;
    u8 life; /* what the timer started with */
    u8 alpha;
    u8 flags; /* DRIFT_* */
    u8 max_distance;
    u8 speed_start;
    u8 speed_end;
    u8 distance; /* flown so far */
    f32 size_start;
    f32 size_end;
} DriftMotion;

/* DriftMotion.flags */
#define DRIFT_FADES_OUT 1 /* its life is over */
#define DRIFT_STANDS_STILL 2 /* it has flown max_distance */

#define DRIFT_FADE_TIME 20 /* frames */

extern void vec_transform_or_copy(void *out, void *vector);
extern float math_square(float value);

/* Updates a flying particle: it changes its colour, size and speed over its life, and stops after a set distance.
   Then it fades out over 20 more frames. */
void part_update_drift(Particle *particle)
{
    float direction[4];
    float step[4];
    DriftMotion *motion = (DriftMotion *)particle->data;
    float speed;
    float speed_end;
    float max_distance;
    float distance;
    float time_left;
    float progress;

    direction[0] = motion->direction[0];
    direction[1] = motion->direction[1];
    direction[2] = motion->direction[2];
    direction[3] = 0.0f;
    speed = IntToFloat(motion->speed_start) * 0.0078125f;
    speed_end = IntToFloat(motion->speed_end) * 0.0078125f;
    max_distance = IntToFloat(motion->max_distance) * 0.0078125f;
    distance = IntToFloat(motion->distance) * 0.0078125f;
    vec_transform_or_copy(particle->position, particle->position);
    time_left = IntToFloat(particle->timer);
    time_left /= IntToFloat(motion->life);
    progress = 1.0f - time_left;

    if (!(motion->flags & DRIFT_FADES_OUT)) {
        particle->color = FastTweenColor(0x103080, motion->color, progress) | (motion->alpha << 24);
        speed += (speed_end - speed) * progress;
        particle->size = motion->size_start + (motion->size_end - motion->size_start) * progress;
    } else {
        float alpha;
        float alpha_lost;

        speed = speed_end;
        alpha = IntToFloat(motion->alpha);
        alpha_lost = IntToFloat(motion->alpha);
        alpha_lost *= math_square(progress);
        particle->color = motion->color | (FloatToInt(alpha - alpha_lost) << 24);
    }

    if (!(motion->flags & DRIFT_STANDS_STILL)) {
        FastVecScale(step, direction, speed);
        distance += speed;
        FastVecAdd(particle->position, particle->position, step);
        if (distance <= max_distance) {
            motion->distance = FloatToInt(distance * 128.0f);
        } else {
            /* It went too far; put it back to max_distance. */
            motion->flags |= DRIFT_STANDS_STILL;
            FastVecScale(step, direction, max_distance - distance);
            FastVecAdd(particle->position, step, particle->position);
        }
    }

    particle->spin += motion->spin_speed;
    if (FastDecTimer(&particle->timer)) {
        if (!(motion->flags & DRIFT_FADES_OUT)) {
            motion->flags |= DRIFT_FADES_OUT;
            motion->life = DRIFT_FADE_TIME;
            particle->timer = DRIFT_FADE_TIME;
        } else {
            part_kill(particle);
        }
    }
}
