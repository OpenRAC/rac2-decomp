#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "game/math.h"
#include "game/audio.h"
#include "vector_math.h"

#include "pvars/challenge_controller.h"
#include "structs/moby.h"

typedef struct {
    s32 lo;
    s32 hi;
} L02Range_C4ED8;
typedef struct {
    f32 a;
    f32 b;
} L02Pair_C4ED8;
extern L02Range_C4ED8 g_spark_l02_range NOT_SDA;
extern L02Pair_C4ED8 g_spark_speed_pair NOT_SDA;
extern f32 g_spark_origin_vector[] SDATA(D_L02_001AFE60);
extern f32 g_spark_dir_a_gp[] SDATA(D_L02_001AFE70);
extern f32 g_spark_dir_a[] __attribute__((sda));
extern f32 g_spark_dir_b[] __attribute__((sda));
extern void part_spawn_spark_burst_line_pal(void *, void *, void *, int, int, int, int, float);

/* Every so often fires two sparks from the object and plays a sound. */
void spark_emitter_update_pal(Moby *self)
{
    L02Range_C4ED8 range = g_spark_l02_range;
    L02Pair_C4ED8 speed = g_spark_speed_pair;
    f32 origin[4] __attribute__((aligned(16)));
    f32 dir0[4] __attribute__((aligned(16)));
    f32 dir1[4] __attribute__((aligned(16)));
    ChallengeControllerVars *state = self->pvars;

    if (fast_dec_word_timer(&state->timer) == 0)
        return;
    if (state->start_value != 0) {
        qcopy(origin, self->position);
    } else {
        matrix_mul_vec3(origin, g_spark_origin_vector, self->rot_rows);
        FastVecAdd(origin, origin, self->position);
    }
    matrix_mul_vec3(dir0, g_spark_dir_a_gp, self->rot_rows);
    vec_scale_to_length(dir0, dir0, speed.a * PAL_SPEED(PER_SEC(1)));
    matrix_mul_vec3(dir1, g_spark_dir_b, self->rot_rows);
    vec_scale_to_length(dir1, dir1, speed.b * PAL_SPEED(PER_SEC(1)));
    g_spark_dir_a[1] = -g_spark_dir_a[1];
    g_spark_dir_b[1] = -g_spark_dir_b[1];
    part_spawn_spark_burst_line_pal(origin, dir0, dir1, 12, 0, 0, 0, 15.0f);
    state->timer = PAL_FRAMES(math_random_int_range(range.lo, range.hi));
    snd_play_from_class_bank(4, 0, (char *)self, 0x896);
}
