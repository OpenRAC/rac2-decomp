#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct LargeSparkVars {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ u8 pad_34[0x4];
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ u8 pad_40[0x10];
    /* 0x50 */ f32 unk_50[4];
} LargeSparkVars;

typedef int EffectVectorWord __attribute__((mode(TI)));
typedef union { float v[4]; EffectVectorWord word; } EffectVector;
typedef struct {
    u8 pad[0x70];
    long f70;
    long f78;
    long f80;
    long f88;
} QuadPacket;
typedef union {
    QuadPacket header;
    struct {
        EffectVector vertex[4];
        u32 color[4];
        float uv[8];
        long control[4];
    } fields;
} EffectPacket;
#define VERTEX(p, i) (&(p).fields.vertex[i])
#define COLORS(p) ((p).fields.color)
#define UV(p) ((p).fields.uv)
extern float IntToFloat(int);
extern int FloatToInt(float);
extern float FastSin(float);
extern void gfx_init_quad_packet_state(QuadPacket *, int, int, int);
extern void FastVecSub(void *, void *, void *);
extern void FastVecScale(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecCross(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void draw_world_quad(void *, void *, int);
extern char g_camera_l00_position[];
extern float g_large_spark_ribbon_width_a __attribute__((sda));
extern float g_large_spark_ribbon_width_b __attribute__((sda));
extern float g_large_spark_ribbon_width_c __attribute__((sda));
extern float g_large_spark_ribbon_width_d __attribute__((sda));
extern u32 g_large_spark_ribbon_color_a __attribute__((sda));
extern u32 g_large_spark_ribbon_color_b __attribute__((sda));
extern u32 g_large_spark_ribbon_edge_color_a __attribute__((sda));
extern u32 g_large_spark_ribbon_fade_color __attribute__((sda));
extern u32 g_large_spark_ribbon_edge_color_b __attribute__((sda));

/* Draw three bands of the emitter's camera-facing ribbon. */

void large_spark_trail_draw_ribbon(Moby *object) {
    EffectPacket packet;
    EffectVector camera_delta;
    EffectVector segment;
    EffectVector midpoint;
    EffectVector normal;
    LargeSparkVars *state = object->pvars;
    char *position;
    float life;
    float alpha;
    int i;
    float *uv;
    u32 color;

    /* Frames left times pvars +0x3C, probably the fraction of life remaining; it fades the
       ribbon. */
    life = IntToFloat(state->unk_38) * state->unk_3C;
    gfx_init_quad_packet_state(&packet.header, 23, 0, 0x80);
    alpha = life * 128.0f;
    COLORS(packet)[0] = COLORS(packet)[1] = COLORS(packet)[2] = COLORS(packet)[3] =
        g_large_spark_ribbon_color_a | ((u32)FloatToInt(alpha) << 24);
    COLORS(packet)[2] = COLORS(packet)[3] =
        g_large_spark_ribbon_color_b | ((u32)FloatToInt(alpha) << 24);
    UV(packet)[0] = 0.0f; UV(packet)[1] = 0.0f; UV(packet)[2] = 0.0f; UV(packet)[3] = 1.0f;
    UV(packet)[4] = 1.0f; UV(packet)[5] = 0.0f; UV(packet)[6] = 1.0f; UV(packet)[7] = 1.0f;
    for (i = 0; i < 4; i++) {
        UV(packet)[i * 2] -= state->unk_30;
        if (UV(packet)[i * 2] <= 7.0f) UV(packet)[i * 2] += 7.0f;
    }
    state->unk_30 -= 0.1f;
    if (state->unk_30 <= 4.0f) state->unk_30 += 4.0f;
    position = object->position;
    FastVecSub(&camera_delta, position, g_camera_l00_position);
    FastVecSub(&segment, state->unk_50, position);
    FastVecScale(&segment, &segment, 0.5f);
    FastVecAdd(&midpoint, position, &segment);
    FastVecCross(&normal, &camera_delta, &segment);
    vec_scale_to_length(&normal, &normal, g_large_spark_ribbon_width_a);
    FastVecAdd(VERTEX(packet,0), position, &normal);
    FastVecSub(VERTEX(packet,1), position, &normal);
    vec_scale_to_length(&normal, &normal, g_large_spark_ribbon_width_b);
    FastVecAdd(VERTEX(packet,2), &midpoint, &normal);
    FastVecSub(VERTEX(packet,3), &midpoint, &normal);
    draw_world_quad(&packet, 0, 0);
    COLORS(packet)[0] = COLORS(packet)[2];
    COLORS(packet)[1] = COLORS(packet)[3];
    COLORS(packet)[3] = g_large_spark_ribbon_edge_color_a;
    COLORS(packet)[2] = g_large_spark_ribbon_edge_color_a;
    *(EffectVectorWord *)VERTEX(packet,0) = *(EffectVectorWord *)VERTEX(packet,2);
    *(EffectVectorWord *)VERTEX(packet,1) = *(EffectVectorWord *)VERTEX(packet,3);
    FastVecAdd(VERTEX(packet,2), VERTEX(packet,2), &segment);
    FastVecAdd(VERTEX(packet,3), VERTEX(packet,3), &segment);
    draw_world_quad(&packet, 0, 0);
    gfx_init_quad_packet_state(&packet.header, 14, 1, 0x80);
    color = g_large_spark_ribbon_fade_color | ((u32)FloatToInt(life * 64.0f) << 24);
    COLORS(packet)[0] = COLORS(packet)[1] = color;
    COLORS(packet)[3] = g_large_spark_ribbon_edge_color_b;
    COLORS(packet)[2] = g_large_spark_ribbon_edge_color_b;
    UV(packet)[0] = 0.0f;
    UV(packet)[1] = 0.0f;
    UV(packet)[2] = 0.0f;
    UV(packet)[3] = 1.0f;
    UV(packet)[4] = 1.0f;
    UV(packet)[5] = 0.0f;
    UV(packet)[6] = 1.0f;
    UV(packet)[7] = 1.0f;

    vec_scale_to_length(&normal, &normal, g_large_spark_ribbon_width_c);
    FastVecAdd(VERTEX(packet,0), position, &normal);
    FastVecSub(VERTEX(packet,1), position, &normal);
    FastVecAdd(&midpoint, position, &segment);
    FastVecAdd(&midpoint, &midpoint, &segment);
    vec_scale_to_length(&normal, &normal, g_large_spark_ribbon_width_d);
    FastVecAdd(VERTEX(packet,2), &midpoint, &normal);
    FastVecSub(VERTEX(packet,3), &midpoint, &normal);
    draw_world_quad(&packet, 0, 0);
}
