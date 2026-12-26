#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SparkEffectVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
} SparkEffectVars;

typedef int Quadword __attribute__((mode(TI)));
extern char g_spark_l00_records[];
extern Quadword g_hero_l00_position;
extern int fast_dec_word_timer(void *);
extern void part_emit_spark_burst_at_moby(char *);
extern float math_random_angle(void);
extern void vec_build_spherical_offset(void *, float, float, float);
extern void FastVecAdd(void *, void *, void *);
extern int CollLine(void *, void *, int, void *, int);
extern void spark_record_claim(char *, void *, int);
extern void spark_records_update(char *);
extern void part_spawn_drifting_particles(char *);
extern void beam_glow_sprites_update_owned(char *);
extern void DeleteMoby(char *);
extern void ref_L00_004170A8_00(void (*)(char *), char *);

/* Updates the spark effect object (moby class 5022). Each frame it picks a random spot nearby for a new spark, and when its time is up it frees all the sparks and removes itself. */
void spark_l00_effect_update(Moby *object)
{
    SparkEffectVars *state = object->pvars;
    Quadword target;
    float randA, randB;
    int i;
    char *record;
    if (fast_dec_word_timer(state) == 0) {
        if (state->unk_04 == 0)
            part_emit_spark_burst_at_moby(object);
        if (state->unk_04 == 0) {
            randA = math_random_angle();
            randB = math_random_angle();
            vec_build_spherical_offset(&target, 7.0f, randA, randB);
        } else {
            randA = math_random_angle();
            randB = math_random_angle();
            vec_build_spherical_offset(&target, 5.0f, randA, randB);
        }
        FastVecAdd(&target, &target, object->position);
        if (CollLine(object->position, &target, 0, object, 0) != 0)
            target = g_hero_l00_position;
        spark_record_claim(object, &target, 20);
        spark_records_update(object);
        ref_L00_004170A8_00(beam_glow_sprites_update_owned, object);
    } else {
        record = g_spark_l00_records;
        record += 0x106C;
        for (i = 23; i >= 0; --i, record -= 0xB0)
            *(int *)record = 0;
        if (state->unk_04 == 0)
            part_spawn_drifting_particles(object);
        DeleteMoby(object);
    }
}
