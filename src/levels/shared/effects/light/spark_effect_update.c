#include "common.h"
#include "structs/collision.h"
#include "pvars/spark_records.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/collision.h"

extern char g_spark_l00_records[];
extern CollisionHit g_collision_hit_l00;
extern void part_emit_spark_burst_at_moby(char *);
extern void spark_record_claim(char *, void *, int);
extern void spark_records_update(char *);
extern void part_spawn_drifting_particles(char *);
extern void beam_glow_sprites_update_owned(char *);
extern void ref_L00_004170A8_00(void (*)(char *), char *);

/* Updates the spark effect object (moby class 5022). Each frame it picks a random spot nearby for a new spark, and when its time is up it frees all the sparks and removes itself. */
void spark_l00_effect_update(Moby *object)
{
    SparkRecordsVars *state = object->pvars;
    VecQuad target;
    float randA, randB;
    int i;
    char *record;
    if (fast_dec_word_timer(state) == 0) {
        if (state->is_started == 0)
            part_emit_spark_burst_at_moby(object);
        if (state->is_started == 0) {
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
            target = *(VecQuad *)((u8 *)&g_collision_hit_l00 + 0x20);
        spark_record_claim(object, &target, 20);
        spark_records_update(object);
        ref_L00_004170A8_00(beam_glow_sprites_update_owned, object);
    } else {
        record = g_spark_l00_records;
        record += 0x106C;
        for (i = 23; i >= 0; --i, record -= 0xB0)
            *(int *)record = 0;
        if (state->is_started == 0)
            part_spawn_drifting_particles(object);
        DeleteMoby(object);
    }
}
