#include "common.h"
#include "structs/particle.h"
#include "game/math.h"
#include "structs/particles/simple_types.h"
#include "vector_math.h"

extern float IntToFloat(int a);
extern int color_tween(int a, int b, float f);

/* Scales a particle over its lifetime, moves it with a slowing velocity, steps its color and removes it when its time is up (PAL). */
void part_update_scaling_pal(Particle *particle)
{
    ScalingData *motion = (ScalingData *)particle->data;
    int total_life;
    int scaled_life;
    int time_left;
    float size;

    total_life = motion->life;
    time_left = particle->timer;
    scaled_life = motion->size_growth * (total_life - time_left) / total_life + motion->start_size;

    size = IntToFloat(scaled_life) * 1000.0f;
    particle->size = size;
    FastVecScale(motion->velocity, motion->velocity, 0.976f);
    FastVecAdd(particle->position, particle->position, motion->velocity);
    particle->spin = particle->spin + 1;
    size = IntToFloat(motion->life);
    particle->color = color_tween(motion->start_color, motion->end_color,
                               (float)particle->timer / size);
    if (FastDecTimer(&particle->timer) != 0)
        part_kill(particle);
}

/* Moves a particle with a transform, grows it with a step value and fades its alpha out over the last 5 frames, removing it when its timer runs out. */
void part_update_moving_fade_out_pal(u8 *part)
{
    u8 *part_ptr = part;
    u8 *data = part + 0x20;

    if (fast_dec_word_timer(data) != 0) {
        part_kill(part_ptr);
        return;
    }
    {
        u8 *pos = part_ptr + 0x10;

        vec_transform_or_copy(pos, pos);
    }
    *(f32 *)(part_ptr + 0xC) = *(f32 *)(part_ptr + 0xC) + *(f32 *)(data + 4);
    if (*(s32 *)data < 5) {
        *(unsigned int *)(part_ptr + 4) = (*(unsigned int *)(part_ptr + 4) & 0xFFFFFF)
            | ((unsigned int)(*(s32 *)data * 127 / 5) << 24);
    }
}

/* Grows a particle with a step value and fades its alpha out over the last 5 frames, removing it when its timer runs out. */
void part_update_growing_fade_out_pal(char *part)
{
    char *data = part + 32;

    if (fast_dec_word_timer(data) != 0) {
        part_kill(part);
        return;
    }
    *(float *)(part + 0xC) = *(float *)(part + 0xC) + *(float *)(data + 4);
    if (*(int *)(part + 0x20) < 5)
        *(int *)(part + 4) = (*(int *)(part + 4) & 0xFFFFFF)
                         | ((*(int *)(part + 0x20) * 127 / 5) << 24);
}
