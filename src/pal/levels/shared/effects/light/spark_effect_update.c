#include "common.h"
#include "structs/collision.h"
#include "pvars/spark_records.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/collision.h"
#include "game/gameplay.h"
#include "game/render.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ VecQuad unk_10;
    /* 0x20 */ u8 pad_20[0x78];
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ u8 pad_9C[0xC];
    /* 0xA8 */ s32 unk_A8;
} LightningBoltBuildJitteredState;

extern char g_spark_l00_records[];
extern CollisionHit g_collision_hit_l00;
extern void part_emit_spark_burst_at_moby_pal(char *);
extern void spark_record_claim_pal(char *, void *, int);
extern void part_spawn_drifting_particles_pal(char *);
extern void beam_glow_sprites_update_owned_pal(char *);

/* Updates the spark effect object (moby class 5022). Each frame it picks a random spot nearby for a new spark, and when its time is up it frees all the sparks and removes itself. */
void spark_effect_update_l00_pal(Moby *object)
{
    SparkRecordsVars *state = object->pvars;
    VecQuad target;
    float randA, randB;
    int i;
    char *record;
    if (fast_dec_word_timer(state) == 0) {
        if (state->is_started == 0)
            part_emit_spark_burst_at_moby_pal(object);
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
        spark_record_claim_pal(object, &target, 17);
        spark_records_update(object);
        gfx_register_overlay_draw_callback(beam_glow_sprites_update_owned_pal, object);
    } else {
        record = g_spark_l00_records;
        record += 0x106C;
        for (i = 23; i >= 0; --i, record -= 0xB0)
            *(int *)record = 0;
        if (state->is_started == 0)
            part_spawn_drifting_particles_pal(object);
        DeleteMoby(object);
    }
}

extern void gfx_draw_trail_ribbon_any(void *, int, void *, int);

/* Builds a jagged lightning bolt of 25 points between two ends, with small random wobble, and draws it (PAL: lower threshold, 8). */
void lightning_bolt_build_jittered_b_pal(char *object, LightningBoltBuildJitteredState *state) {
    Vec4 points[25];
    Vec4 start, end, jitter;
    int i;
    float t;
    for (i = 0; i < 24; i++) {
        t = IntToFloat(i) / IntToFloat(23);
        start.q = *(VecQuad *)state;
        end.q = *(VecQuad *)(&state->unk_10);
        FastVecAdd(&start, &start, (u8 *)state + 0x20);
        FastVecAdd(&end, &end, (u8 *)state + 0x30);
        vec_catmull_rom(&points[i], (u8 *)state + 0x20, (u8 *)state + 0x30, &start, &end, t);
        jitter.f[3] = 0;
        jitter.f[0] = math_random_float_range(-1.0f, 1.0f);
        jitter.f[1] = math_random_float_range(-1.0f, 1.0f);
        jitter.f[2] = math_random_float_range(-1.0f, 1.0f);
        vec_scale_to_length(&jitter, &jitter, 0.075f);
        FastVecAdd(&points[i], &points[i], &jitter);
    }
    if (state->unk_98 >= 8)
        gfx_draw_trail_ribbon_any(object, math_random_int_range(0x40, 0x80), points, 25);
    else
        gfx_draw_trail_ribbon_any(object, math_random_int_range(0, 0x40), points, 25);
}
