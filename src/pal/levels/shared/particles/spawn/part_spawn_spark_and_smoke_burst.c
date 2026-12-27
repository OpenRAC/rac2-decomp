#include "common.h"
#include "structs/moby.h"

#include "structs/vector.h"
#include "vector_math.h"

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    s32 padC;
    VecQuad vec_10;
} Stack;
extern void *part_spawn_streak_pal(s32, void *, s32, f32, f32, s32);
extern void *part_spawn_spinning_debris_pal(s32, void *, s32, s32, s32);

/* Spawns a burst of sparks around a point, and unless skip_smoke is set a few smoke puffs too;
   scale sets how many (PAL: 50 Hz-tuned counts). */
void part_spawn_spark_and_smoke_burst_pal(s32 owner, VecQuad *position, s32 skip_smoke, Moby *offset, f32 intensity) {
    Stack vectors;
    VecQuad copy_value  = *(VecQuad *)position;
    s32 spark_index = 0;
    s32 piece_index;
    Moby *piece;

    vectors.vec_10 = copy_value;
    FastVecSub(&vectors, owner, (int)offset->position);
    vec_scale_to_length(&vectors, &vectors, 0.01f);
    while (spark_index < FloatToInt(intensity * 30.0f)) {
        spark_index += 1;
        vectors.f0 += math_random_signed_float_range(0.01f, 0.03f);
        vectors.f4 += math_random_signed_float_range(0.01f, 0.015f);
        vectors.f8 += math_random_signed_float_range(0.01f, 0.02f);
        FastVecScale(&vectors.vec_10, &vectors.vec_10, 0.6f);
        FastVecAdd(&vectors, &vectors, &vectors.vec_10);
        part_spawn_streak_pal(owner, &vectors, 0xF, 0.004f, intensity, 0x7FFFFFFF);
    }
    if (skip_smoke == 0) {
        piece_index = 0;
        while (piece_index < FloatToInt(intensity * 5.0f)) {
            piece_index += 1;
            piece = part_spawn_spinning_debris_pal(owner, &vectors, math_random_int_range(25, 50), 0, 0);
            *(f32 *)((u8 *)piece + 0x2C) *= math_random_float_range(0.2f, 0.4f);
        }
    }
}
