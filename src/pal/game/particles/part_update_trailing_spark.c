#include "common.h"
#include "pal_frames.h"
#include "game/render.h"
#include "game/particles.h"
#include "vector_math.h"
#include "game/math.h"

#include "structs/vector.h"
#include "structs/particle.h"
extern int g_level_frame_count __attribute__((sda));

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 pad_0C[0x4];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s16 unk_18;
    /* 0x1A */ s16 unk_1A;
    /* 0x1C */ f32 unk_1C;
} PartUpdateTrailingSpark;

/* Updates a trailing spark: it falls, changes colour, and now and then leaves a short-lived spark behind it (PAL: 50 Hz timings). */
void part_update_trailing_spark_pal(Particle *particle)
{
    PartUpdateTrailingSpark *spark = particle->data;
    float inv;
    float speed;
    float keep[4] __attribute__((aligned(16)));
    float trail_velocity[4] __attribute__((aligned(16)));
    float random[4] __attribute__((aligned(16)));

    if (FastDecTimer(&particle->timer)) {
        part_kill(particle);
        return;
    }
    inv = 1.0f / IntToFloat(spark->unk_18);
    particle->size = IntToFloat(particle->timer) * spark->unk_1C * inv;
    particle->color = color_tween(spark->unk_14, spark->unk_10, IntToFloat(particle->timer) * inv);
    FastVecAdd((particle->position), (particle->position), spark);
    spark->unk_08 -= 0.0014400001f;
    qcopy(keep, particle->position);
    if (spark->unk_1A != 0 && (g_level_frame_count & 1)) {
        *(VecQuad *)random = 0;
        random[0] = math_random_float_range(-1.0f, 1.0f);
        random[1] = math_random_float_range(-1.0f, 1.0f);
        random[2] = math_random_float_range(-1.0f, 1.0f);
        vec_copy(trail_velocity, random);
        speed = FastVecLength(spark);
        vec_scale_to_length(trail_velocity, trail_velocity, speed * math_random_float_range(0.21f, 0.25f));
        FastVecAdd(trail_velocity, trail_velocity, spark);
        FastVecScale(trail_velocity, trail_velocity, math_random_float_range(0.75f, 0.95f));
        part_spawn_trailing_spark((particle->position), trail_velocity, particle->color, spark->unk_14, PAL_FRAMES(math_random_int_range(15, 20)), 0, particle->size);
    } else {
        FastVecScale(spark, spark, 0.96f);
    }
}
