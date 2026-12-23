#include "common.h"

typedef unsigned int TaboraTI __attribute__((mode(TI)));
typedef float TaboraVec[4] __attribute__((aligned(16)));
typedef struct {
    TaboraVec pos[4];
    u32 color[4];
    float uv[8];
    u64 primitive, texture, mode, flags;
} TaboraQuad;

extern u64 GetEffectTextureDescriptor(int);
extern void draw_world_quad(void *, int, int);
extern void FastVecSub(void *, void *, void *);
extern void FastVecScale(void *, void *, float);
extern void FastVecCross(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void matrix_mul_vec3(void *, void *, void *);
extern void transform_vector(void *, void *, void *);
extern float math_fast_sin_or_cos_a(float);
extern float math_fast_sin_or_cos_b(float);
extern float IntToFloat(int);
extern float math_random_float_range(float, float);
extern float math_random_signed_float_range(float, float);
extern float cubic_hermite_scalar(float, float, float, float, float);
extern int func_001163B0(void);
extern int level_is_resident_flag_clear(void);
extern char *part_spawn_short_lived(void *, void *, int, void *);
extern float g_beam_phases[] MACRO_ADDR;
extern char *g_beam_slot_key[] MACRO_ADDR;

extern TaboraVec g_beam_targets[] MACRO_ADDR;
extern TaboraVec g_slot_pane_matrices[][4];
extern TaboraVec g_hero_position_vec;
extern TaboraVec g_hero_state_block;
extern char g_ribbon_base_data[];

/* Draws a pair of ribbon strips between the supplied endpoints, with occasional
   particles at the requested segment. The two strips have independent textures.
   The named constants and argument copies are read inside the loop: gcse folds them, and
   they bring the RTL count to the 500 insns (251 hash buckets) of retail's spill slots. */
void DrawRibbonStrips(int texture0, int texture1, TaboraVec *points,
                      int alpha0, int alpha1, int slot, int particleSegment)
{
    TaboraQuad quad, glow;
    TaboraVec offsets[2], frame[4], basis[4], tangent, endpoints[2], particle;
    float width, segments, scroll, randomRadius, randomAngle, taper;
    u32 color0, color1, saved0, saved1;
    int i, corner, corner2;
    char *spark, *settings, *settings2, *visual, *base;
    char **owner;
    int entry = slot, row = slot;
    float base_width;
    int mode = 0, flags = 0;
    TaboraVec *path = points;
    int segment = particleSegment;
    int flashCount = 0x7F;
    int sparkCount = 0x40;
    int mask = 3;
    int total = 20;
    int last = 19;

    quad.texture = GetEffectTextureDescriptor(texture0);
    color0 = (alpha0 << 24) | 0x7F407F;
    quad.flags = 0x8000000048ULL;
    quad.mode = 0xFF9000000260ULL;
    quad.primitive = 0;
    quad.color[0] = quad.color[1] = quad.color[2] = quad.color[3] = color0;
    glow.texture = GetEffectTextureDescriptor(texture1);
    width = 0.6f;
    scroll = g_beam_phases[slot];
    color1 = (alpha1 << 24) | 0xFF10FF;
    glow.color[0] = glow.color[1] = glow.color[2] = glow.color[3] = color1;
    glow.flags = quad.flags;
    glow.mode = quad.mode;
    glow.primitive = quad.primitive;
    glow.uv[0] = 1; glow.uv[1] = 0; glow.uv[2] = 1; glow.uv[3] = 1;
    glow.uv[4] = 0; glow.uv[5] = 0; glow.uv[6] = 0; glow.uv[7] = 1;
    quad.uv[0] = scroll; quad.uv[1] = 0; quad.uv[2] = scroll; quad.uv[3] = 1;
    quad.uv[4] = scroll + 1; quad.uv[5] = 0; quad.uv[6] = scroll + 1; quad.uv[7] = 1;
    if (*(s16 *)(((char **)g_beam_slot_key)[slot] + 0xAA) == 0x1C /* moby class 28 */) width = 0.3f;
    base_width = width;
    *(TaboraTI *)offsets[0] = 0;
    *(TaboraTI *)offsets[1] = 0;
    offsets[0][3] = 1; offsets[0][2] = width;
    offsets[1][2] = width + width; offsets[1][3] = 1;
    qcopy(frame[0], g_slot_pane_matrices[slot][1]);
    FastVecSub(frame[1], g_hero_position_vec, g_slot_pane_matrices[slot][3]);
    FastVecScale(frame[1], frame[1], 1);
    FastVecCross(frame[2], frame[1], frame[0]);
    vec_scale_to_length(frame[2], frame[2], 1);
    FastVecCross(frame[0], frame[2], frame[1]);
    qcopy(frame[3], g_slot_pane_matrices[slot][3]);
    qcopy(basis[3], g_slot_pane_matrices[slot][3]);
    FastVecSub(tangent, g_beam_targets[slot], basis[3]);
    vec_scale_to_length(basis[0], tangent, 1);
    FastVecCross(basis[1], basis[0], g_hero_state_block);
    vec_scale_to_length(basis[1], basis[1], -1);
    FastVecCross(basis[2], basis[1], basis[0]);
    qcopy(quad.pos[0], offsets[0]);
    FastVecScale(quad.pos[1], quad.pos[0], -1);
    qcopy(glow.pos[0], offsets[1]);
    FastVecScale(glow.pos[1], glow.pos[0], -1);
    transform_vector(endpoints[0], points[0], basis);
    transform_vector(endpoints[1], points[1], basis);
    FastVecSub(frame[0], endpoints[1], endpoints[0]);
    vec_scale_to_length(frame[0], frame[0], 1);
    FastVecSub(frame[1], g_hero_position_vec, endpoints[0]);
    FastVecCross(frame[2], frame[1], frame[0]);
    vec_scale_to_length(frame[2], frame[2], 1);
    FastVecCross(frame[1], frame[0], frame[2]);
    qcopy(frame[3], endpoints[0]);
    transform_vector(quad.pos[0], quad.pos[0], frame);
    transform_vector(quad.pos[1], quad.pos[1], frame);
    transform_vector(glow.pos[0], glow.pos[0], frame);
    transform_vector(glow.pos[1], glow.pos[1], frame);
    for (i = 1; i < last; i++) {
        qcopy(quad.pos[2], offsets[0]);
        FastVecScale(quad.pos[3], quad.pos[2], -1);
        qcopy(glow.pos[2], offsets[1]);
        FastVecScale(glow.pos[3], glow.pos[2], -1);
        transform_vector(endpoints[0], path[i], basis);
        transform_vector(endpoints[1], path[i + 1], basis);
        FastVecSub(frame[0], endpoints[1], endpoints[0]);
        vec_scale_to_length(frame[0], frame[0], 1);
        FastVecSub(frame[1], g_hero_position_vec, endpoints[0]);
        FastVecCross(frame[2], frame[1], frame[0]);
        vec_scale_to_length(frame[2], frame[2], 1);
        FastVecCross(frame[1], frame[0], frame[2]);
        qcopy(frame[3], endpoints[0]);
        transform_vector(quad.pos[2], quad.pos[2], frame);
        transform_vector(quad.pos[3], quad.pos[3], frame);
        transform_vector(glow.pos[2], glow.pos[2], frame);
        transform_vector(glow.pos[3], glow.pos[3], frame);
        if (i == 1) {
            saved0 = quad.color[0]; saved1 = glow.color[0];
            quad.color[0] = quad.color[1] = 0xFFFFFF;
            glow.color[0] = glow.color[1] = 0xFF10FF;
            draw_world_quad(&quad, 0, 0);
            draw_world_quad(&glow, 0, 0);
            quad.color[0] = quad.color[1] = quad.color[2] = quad.color[3] = saved0;
            glow.color[0] = glow.color[1] = glow.color[2] = glow.color[3] = saved1;
        } else {
            draw_world_quad(&quad, mode, flags);
            draw_world_quad(&glow, mode, flags);
        }
        qcopy(quad.pos[0], quad.pos[2]); qcopy(quad.pos[1], quad.pos[3]);
        qcopy(glow.pos[0], glow.pos[2]); qcopy(glow.pos[1], glow.pos[3]);
        if (i == segment && level_is_resident_flag_clear()) {
            owner = &((char **)g_beam_slot_key)[entry];
            randomRadius = math_random_float_range(0.03f, 0.15f);
            randomAngle = math_random_signed_float_range(0.3490659f, 0.6981318f);
            *(TaboraTI *)particle = 0;
            particle[3] = particle[0] = 1;
            particle[0] = randomRadius * math_fast_sin_or_cos_a(randomAngle);
            particle[1] = randomRadius * math_fast_sin_or_cos_b(randomAngle);
            matrix_mul_vec3(particle, particle, g_slot_pane_matrices[row]);
            corner = func_001163B0() & mask;
            spark = part_spawn_short_lived(quad.pos[corner], particle, sparkCount, *owner);
            if (spark) {
                base = g_ribbon_base_data;
                visual = spark + 0x20;
                settings = *(char **)(base + 0xD4);
                spark[2] = settings[0];
                *(float *)(visual + 0x10) = 1 / IntToFloat(*(s16 *)(spark + 0xA));
                *(u32 *)(visual + 0x18) = 0x7F207F;
                *(float *)(spark + 0xC) = 150000;
                corner2 = func_001163B0() & mask;
                spark = part_spawn_short_lived(quad.pos[corner2], particle, flashCount, *owner);
                if (spark) {
                    visual = spark + 0x20;
                    settings2 = *(char **)(base + 0xD4);
                    spark[2] = settings2[0];
                    *(float *)(visual + 0x10) = 1 / IntToFloat(*(s16 *)(spark + 0xA));
                    *(u32 *)(visual + 0x18) = 0xFFFFFF;
                    *(float *)(spark + 0xC) = 30000;
                }
            }
        }
        taper = IntToFloat(i);
        segments = IntToFloat(total);
        taper = cubic_hermite_scalar(-1, 0, 1, 0, taper / segments);
        {
            float current_scroll = g_beam_phases[slot];
            quad.uv[0] = current_scroll; quad.uv[1] = 0; quad.uv[2] = current_scroll; quad.uv[3] = 1;
            quad.uv[4] = current_scroll + 1; quad.uv[5] = 0; quad.uv[6] = current_scroll + 1; quad.uv[7] = 1;
        }
        offsets[0][2] = base_width + (0.05f - base_width) * taper;
        offsets[1][2] = offsets[0][2] + offsets[0][2];
    }
}
