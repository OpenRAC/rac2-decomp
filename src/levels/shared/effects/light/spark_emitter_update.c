#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SparkEmitterVars {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u8 pad_1C[0x108];
    /* 0x124 */ s32 timer;
} SparkEmitterVars;

extern void FastVecAdd(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);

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

/* Three spark directions. Retail takes the first two by $gp address, the third by its
   absolute address, and flips the y of the last two through absolute (assembler
   macro) accesses: incomplete sda arrays for the absolute forms, SDATA views for $gp. */
extern f32 g_spark_origin_vector[] SDATA(D_L02_001AFE60);
extern f32 D_L02_001AFE70_gp[] SDATA(D_L02_001AFE70);
extern f32 g_spark_dir_a[] __attribute__((sda));
extern f32 g_spark_dir_b[] __attribute__((sda));

extern int fast_dec_word_timer(void *);
extern void matrix_mul_vec3(void *, void *, void *);
extern void part_spawn_spark_burst_line(void *, void *, void *, int, int, int, int, float);
extern int math_random_int_range(int, int);
extern int snd_play_from_class_bank(int, int, char *, int);

/* Every so often throws out a burst of sparks from the object and plays a sound, then picks a new random wait time. */
void spark_emitter_update(Moby *self)
{
    L02Range_C4ED8 range = g_spark_l02_range;
    L02Pair_C4ED8 speed = g_spark_speed_pair;
    f32 origin[4] __attribute__((aligned(16)));
    f32 dir0[4] __attribute__((aligned(16)));
    f32 dir1[4] __attribute__((aligned(16)));
    SparkEmitterVars *state = self->pvars;

    if (fast_dec_word_timer(&state->timer) == 0)
        return;
    if (state->unk_18 != 0) {
        qcopy(origin, self->position);
    } else {
        matrix_mul_vec3(origin, g_spark_origin_vector, self->rot_rows);
        FastVecAdd(origin, origin, self->position);
    }
    matrix_mul_vec3(dir0, D_L02_001AFE70_gp, self->rot_rows);
    vec_scale_to_length(dir0, dir0, speed.a * 0.016666668f);
    matrix_mul_vec3(dir1, g_spark_dir_b, self->rot_rows);
    vec_scale_to_length(dir1, dir1, speed.b * 0.016666668f);
    g_spark_dir_a[1] = -g_spark_dir_a[1];
    g_spark_dir_b[1] = -g_spark_dir_b[1];
    part_spawn_spark_burst_line(origin, dir0, dir1, 12, 0, 0, 0, 15.0f);
    state->timer = math_random_int_range(range.lo, range.hi);
    snd_play_from_class_bank(4, 0, (char *)self, 0x896);
}
