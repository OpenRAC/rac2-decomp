#include "common.h"
#include "structs/cuboid.h"
#include "units.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/math.h"

/* The private data of the object, as far as this file uses it. */
typedef struct DrawWavyBeamToTargetVars {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 phase;
} DrawWavyBeamToTargetVars;


/* The resident tuning shared with part_throw_front_sparks (see flamethrower_robot_update_common.c): the spark spread and
   fall speed, the two spark sizes, the two spark colours and the two byte ranges of the spark
   kind; then the beam's two widths, its two layer bytes and its two colours. */
typedef struct { float f[4]; } SparkRange;
typedef struct { float f[2]; } SparkSizes;
typedef struct { int i[2]; } SparkColours;
typedef struct { u8 b[4]; } SparkKinds;
typedef struct { float f[2]; } BeamWidths;
typedef struct { u8 b[2]; } BeamLayers;
typedef struct { u32 rgba[2]; } BeamColours;

extern const SparkRange g_spark_range_2_l02;
extern const SparkSizes g_spark_sizes;
extern const SparkColours g_spark_colours;
extern const SparkKinds g_spark_kinds;
extern const BeamWidths g_beam_widths;
extern const BeamLayers g_beam_layers;
extern const BeamColours g_beam_colours;
extern Cuboid *g_cuboids_l02 __attribute__((sda));
extern s32 g_current_game_mode_l02 __attribute__((sda));

extern void *part_spawn_hero_relative(void *, void *, int, float, int, int, int);

/* Draw callback that beam_emitter_update registers while the actor's fade (+0xC of its block at
   +0x68) is nonzero. A point 1.5 in front of the actor (matrix at +0xC0, position at +0x10) is
   joined to the target record (g_cuboids_l02, indexed by the block's first word, +0x30) by 13
   evenly spaced points; their z is displaced by sin(phase) * sin(j * pi / 13), the phase starting
   at the block's +0x14 and advancing by 2 * pi / 13 per point. The 13 points are drawn as a
   two-layer ribbon (DrawTwoLayerPolylineRibbon) with the two colours faded by +0xC, and while
   g_current_game_mode_l02 is zero a spark of the second kind is thrown from a random point on a random
   segment, falling at a speed drawn between the last two range words. */
/* Draws a wavy glowing beam from the object to a target object and throws off sparks along it. */
void DrawWavyBeamToTarget(Moby *moby) {
    SparkRange range = g_spark_range_2_l02;
    SparkSizes sizes = g_spark_sizes;
    SparkColours colours = g_spark_colours;
    SparkKinds kinds = g_spark_kinds;
    BeamWidths widths = g_beam_widths;
    BeamLayers layers = g_beam_layers;
    BeamColours beam = g_beam_colours;
    Vec4f points[13] __attribute__((aligned(16)));
    Vec4f segment_step __attribute__((aligned(16)));
    Vec4f beam_start __attribute__((aligned(16)));
    Vec4f spark_velocity __attribute__((aligned(16)));
    Vec4f spark_pos __attribute__((aligned(16)));
    DrawWavyBeamToTargetVars *state;
    float phase;
    float angle_step;
    float amplitude;
    float t;
    int i;
    int j;
    int color0;
    int color1;
    int segment;
    int spark_kind;

    amplitude = 1.0f;
    *(VecQuad *)&beam_start = 0;
    beam_start.z = 1.5f;
    state = moby->pvars;
    matrix_mul_vec3(&beam_start, &beam_start, moby->rot_rows);
    FastVecAdd(&beam_start, &beam_start, moby->position);
    FastVecSub(&segment_step, g_cuboids_l02[*(s32 *)state].position, &beam_start);
    FastVecScale(&segment_step, &segment_step, amplitude / IntToFloat(12));
    qcopy(points, &beam_start);
    for (i = 0; i < 12; i++) {
        Vec4f *p = &points[i + 1];

        FastVecAdd(p, &points[i], &segment_step);
        p->w = widths.f[0];
    }
    phase = state->phase;
    angle_step = 1.0f / IntToFloat(13) * PI;
    for (j = 1; j < 13; j++) {
        Vec4f *q = &points[j];

        t = FastSin(phase);
        q->z += amplitude * t * FastSin((float)j * angle_step);
        phase = FastAddRotations(phase, angle_step + angle_step);
    }
    color0 = FastTweenColor(beam.rgba[0] & 0xFFFFFF, beam.rgba[0], state->unk_0C);
    color1 = FastTweenColor(beam.rgba[1] & 0xFFFFFF, beam.rgba[1], state->unk_0C);
    DrawTwoLayerPolylineRibbon(points, layers.b[0], layers.b[1], 13, color0, color1, widths.f[0], widths.f[1],
                      state->unk_10);
    if (g_current_game_mode_l02 == 0) {
        qzero_nc(&spark_velocity);
        segment = math_random_int_below(12);
        t = math_random_float_range(0.0f, 1.0f);
        lerp_vector(&spark_pos, &points[segment], &points[segment + 1], t);
        spark_velocity.z = -(math_random_float_range(range.f[2], range.f[3]) * PER_SEC(1));
        spark_kind = (u8)math_random_int_range(kinds.b[2], kinds.b[3]);
        part_spawn_hero_relative(&spark_pos, &spark_velocity, colours.i[1], sizes.f[1], spark_kind, (u8)math_random_int_below(255), 0);
    }
}
