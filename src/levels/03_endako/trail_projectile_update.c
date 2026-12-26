#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct EndakoTrailProjectileVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10[4];
    /* 0x20 */ u8 pad_20[0x10];
    /* 0x30 */ s32 timer;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ s32 unk_38;
} EndakoTrailProjectileVars;

typedef int TI128 __attribute__((mode(TI)));

extern float g_trail_projectile_trace_length __attribute__((sda));
extern char g_effect_descriptor_default[] __attribute__((sda));
typedef struct {
    char pad[0x1C];
    int count;
    float pos[4];
    char pad2[0x10];
    float normal[4];
} HitResult;
extern HitResult g_hero_ground_collision;
extern void FastVecAdd(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void make_hit_descriptor(void *, void *, int, void *, float);
extern void FastVecScale(void *, void *, float);
extern float math_random_float_range(float, float);
extern int math_random_int_below(int);
extern void vec_random_direction(void *, float, float);
extern void *part_spawn_gravity_fade(void *, void *, int, int, int, int, int, float, float, float, int);
extern int CollLine(void *, void *, int, void *, void *);
extern void part_l00_spawn_spark_burst_3(void *, int, int);
extern void moby_set_state(void *, int, int);
extern int fast_dec_word_timer(void *);
extern float vec_length_xy(void *);
extern float fast_arc_tan(float, float);
extern void StepAngleTowardTarget(void *, int, float, float);
extern float ApproachValue(void *, float, float);
extern float FastAddRotations(float, float);
extern void DeleteMoby(void *);

/* Advances the trail, resolves a collision, then settles and fades the object. */
void trail_l03_projectile_update(Moby *moby)
{
    float nextPosition[4], traceEnd[4], matrix[12], particlePosition[4], trailPosition[4], trailStep[4];
    int i, color;

    EndakoTrailProjectileVars *vars = moby->pvars;
    switch (moby->state) {
    case 0: {
        float value;
        FastVecAdd(nextPosition, moby->position, vars);
        vec_scale_to_length(traceEnd, moby->rot_rows, g_trail_projectile_trace_length);
        FastVecAdd(traceEnd, traceEnd, nextPosition);
        make_hit_descriptor(matrix, moby, 1, g_effect_descriptor_default, (float)vars->unk_38);
        *(TI128 *)(trailPosition) = *(TI128 *)moby->position;
        FastVecScale(trailStep, vars, -0.2f);
        i = 4;
        do {
            i--;
            value = math_random_float_range(0.1f, 0.3f);
            color = math_random_int_below(255);
            vec_random_direction(particlePosition, 0.0f, 0.1f);
            FastVecAdd(particlePosition, particlePosition, trailPosition);
            part_spawn_gravity_fade(particlePosition, g_effect_descriptor_default, 15, 0x808080, color, 32, 0, value*210000.0f, value*42000.0f, 0.0f, 0);
            FastVecAdd(trailPosition, trailPosition, trailStep);
        } while (i >= 0);
        if (CollLine(nextPosition, traceEnd, 0, moby, matrix) && g_hero_ground_collision.count > 0) {
            *(TI128 *)((char *)vars + 0x20) = *(TI128 *)(g_hero_ground_collision.pos);
            *(TI128 *)vars->unk_10 = *(TI128 *)(g_hero_ground_collision.normal);
            vars->unk_34 = g_trail_projectile_trace_length;
            part_l00_spawn_spark_burst_3(g_hero_ground_collision.pos, 10, 1);
            moby_set_state(moby, 1, -1);
        }
        *(TI128 *)moby->position = *(TI128 *)(nextPosition);
        if (fast_dec_word_timer(&vars->timer)) DeleteMoby(moby);
        break;
    }
    case 1: {
        void *rotation = &moby->rot[1];
        float value;
        value = fast_arc_tan(vec_length_xy(vars->unk_10), vars->unk_10[2]);
        StepAngleTowardTarget(rotation, 0, value, 0.104719773f);
        *(TI128 *)moby->position = *(TI128 *)((char *)vars + 0x20);
        vec_scale_to_length(nextPosition, moby->rot_rows, -vars->unk_34);
        FastVecAdd(moby->position, moby->position, nextPosition);
        ApproachValue(&vars->unk_34, 0.0f, 0.00500000035f);
        { float amount = vars->unk_34;
          value = amount*1.0471977f;
          moby->rot[0] = FastAddRotations(moby->rot[0], value); }
        if (vars->unk_34 <= 0.0f) {
            moby_set_state(moby, 2, -1);
            vars->timer = 60;
        }
        break;
    }
    case 2:
        if (fast_dec_word_timer(&vars->timer)) goto finish;
        break;
    }
    return;
finish:
    if (moby->alpha < 4) DeleteMoby(moby);
    else moby->alpha-=4;
}
