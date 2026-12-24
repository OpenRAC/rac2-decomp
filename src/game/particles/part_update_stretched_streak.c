#include "structs/particle.h"
#include "vector_math.h"

typedef struct {
    f32 velocity[3];
    f32 gravity;
} StreakMotion;

/* The type's own data, at Particle.data. */
typedef struct {
    f32 tail[4]; /* the far end of the streak; tail[3] is always 1 */
    StreakMotion motion;
} StretchedStreak;

/* Updates a streak particle that stretches along its movement and fades out. */
void part_update_stretched_streak(Particle *particle)
{
    float old_position[4] __attribute__((aligned(16)));
    float offset[4] __attribute__((aligned(16)));
    StreakMotion *motion = &((StretchedStreak *)particle->data)->motion;
    float amount;
    int color;

    if (FastDecTimer(&particle->timer)) {
        part_kill(particle);
        return;
    }
    qcopy(old_position, particle->position);
    FastVecAdd(particle->position, particle->position, motion->velocity);
    motion->velocity[2] -= motion->gravity;
    amount = FastVecLength(motion->velocity);
    vec_scale_to_length(offset, motion->velocity, amount * 0.4f);
    FastVecSub(((StretchedStreak *)particle->data)->tail, particle->position, offset);
    ((StretchedStreak *)particle->data)->tail[3] = 1.0f;
    /* This type keeps the length of its fade in spin, and the tail's colour in size. */
    if (particle->timer < particle->spin) {
        amount = IntToFloat(particle->timer) / IntToFloat(particle->spin);
        color = (FloatToInt(amount * 127.0f) << 24) | PARTICLE_RGB;
        *(int *)&particle->size = color;
        particle->color = color;
    }
}
