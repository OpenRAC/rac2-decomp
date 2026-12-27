#include "common.h"
#include "pal_frames.h"
#include "game/render.h"
#include "game/particles.h"
#include "vector_math.h"
#include "game/math.h"

#include "structs/vector.h"
extern int g_level_frame_count __attribute__((sda));

/* Updates a trailing spark: it falls, changes colour, and now and then leaves a short-lived spark behind it (PAL: 50 Hz timings). */
void part_update_trailing_spark_pal(char *p)
{
    char *s = p + 0x20;
    float inv;
    float len;
    float keep[4] __attribute__((aligned(16)));
    float v[4] __attribute__((aligned(16)));
    float w[4] __attribute__((aligned(16)));

    if (FastDecTimer((short *)(p + 0xA))) {
        part_kill(p);
        return;
    }
    inv = 1.0f / IntToFloat(*(short *)(s + 0x18));
    *(float *)(p + 0xC) = IntToFloat(*(short *)(p + 0xA)) * *(float *)(s + 0x1C) * inv;
    *(int *)(p + 4) = color_tween(*(int *)(s + 0x14), *(int *)(s + 0x10), IntToFloat(*(short *)(p + 0xA)) * inv);
    FastVecAdd((p + 0x10), (p + 0x10), s);
    *(float *)(s + 8) -= 0.0014400001f;
    qcopy(keep, p + 0x10);
    if (*(short *)(s + 0x1A) != 0 && (g_level_frame_count & 1)) {
        *(VecQuad *)w = 0;
        w[0] = math_random_float_range(-1.0f, 1.0f);
        w[1] = math_random_float_range(-1.0f, 1.0f);
        w[2] = math_random_float_range(-1.0f, 1.0f);
        vec_copy(v, w);
        len = FastVecLength(s);
        vec_scale_to_length(v, v, len * math_random_float_range(0.21f, 0.25f));
        FastVecAdd(v, v, s);
        FastVecScale(v, v, math_random_float_range(0.75f, 0.95f));
        part_spawn_trailing_spark((p + 0x10), v, *(int *)(p + 4), *(int *)(s + 0x14), PAL_FRAMES(math_random_int_range(15, 20)), 0, *(float *)(p + 0xC));
    } else {
        FastVecScale(s, s, 0.96f);
    }
}
