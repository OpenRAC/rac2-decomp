#include "common.h"
#include "structs/particles/drift.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/particles.h"

struct DriftParameters {
    float velocity[3];
    unsigned int color;
    unsigned char frame_step, lifetime, alpha, flags;
    unsigned char distance_limit, speed_start, speed_end, distance;
    float size_start, size_end;
};
struct DriftParticle {
    unsigned char unknown0[4];
    unsigned int color;
    unsigned char frame, unknown9;
    short remaining;
    float size;
    float position[4];
    struct DriftParameters parameters;
};

/* Default game profile matches US and US2 in all 28 placements (612 bytes).
 * This particle view covers the complete 0x40-byte direct-access prefix.
 * The three velocity floats are copied to a complete local vector with w=0;
 * the adjacent packed color word is not misrepresented as a velocity w. */
void part_update_drift_pal(struct DriftParticle *particle)
{
    float direction[4], step[4];
    struct DriftParameters *motion = &particle->parameters;
    float speed, end_speed, max_distance, distance, time_left, progress;
    direction[0] = motion->velocity[0];
    direction[1] = motion->velocity[1];
    direction[2] = motion->velocity[2];
    direction[3] = 0.0f;
    speed = IntToFloat(motion->speed_start) * 0.0078125f;
    end_speed = IntToFloat(motion->speed_end) * 0.0078125f;
    max_distance = IntToFloat(motion->distance_limit) * 0.0078125f;
    distance = IntToFloat(motion->distance) * 0.0078125f;
    vec_transform_or_copy(particle->position, particle->position);
    time_left = IntToFloat(particle->remaining);
    time_left /= IntToFloat(motion->lifetime);
    progress = 1.0f - time_left;
    if (!(motion->flags & DRIFT_FADES_OUT)) {
        particle->color = FastTweenColor(0x103080, (int)motion->color, progress) | ((u32)motion->alpha << 24);
        speed += (end_speed - speed) * progress;
        particle->size = motion->size_start + (motion->size_end - motion->size_start) * progress;
    } else {
        float initial_alpha, alpha_lost;
        int alpha;
        speed = end_speed;
        initial_alpha = IntToFloat(motion->alpha);
        alpha_lost = IntToFloat(motion->alpha);
        alpha_lost *= math_square(progress);
        alpha = FloatToInt(initial_alpha - alpha_lost);
        particle->color = motion->color | ((unsigned int)alpha << 24);
    }
    if (!(motion->flags & DRIFT_STANDS_STILL)) {
        FastVecScale(step, direction, speed);
        distance += speed;
        FastVecAdd(particle->position, particle->position, step);
        if (distance <= max_distance) motion->distance = FloatToInt(distance * 128.0f);
        else {
            motion->flags |= DRIFT_STANDS_STILL;
            FastVecScale(step, direction, max_distance - distance);
            FastVecAdd(particle->position, step, particle->position);
        }
    }
    particle->frame += motion->frame_step;
    if (FastDecTimer((char *)&particle->remaining)) {
        if (!(motion->flags & DRIFT_FADES_OUT)) {
            motion->flags |= DRIFT_FADES_OUT;
            motion->lifetime = 17;
            particle->remaining = 17;
        } else part_kill(particle);
    }
}
