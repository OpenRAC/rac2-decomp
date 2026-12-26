#include "common.h"
#include "structs/hero.h"
#include "structs/world_quad.h"
#include "structs/vector.h"

typedef float TaboraVec[4] __attribute__((aligned(16)));

extern u64 GetEffectTextureDescriptor(int);
extern void draw_world_quad(void *, int, int);
extern void FastVecSub(void *, void *, void *);
extern void FastVecScale(void *, void *, float);
extern void FastVecCross(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void matrix_mul_vec3(void *, void *, void *);
extern void transform_vector(void *, void *, void *);
extern float FastCos(float);
extern float FastSin(float);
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
extern char g_ribbon_base_data[];

/* Draws a pair of ribbon strips between the supplied endpoints, with occasional
   particles at the requested segment. The two strips have independent textures.
   The named constants and argument copies are read inside the loop: gcse folds them, and
   they bring the RTL count to the 500 insns (251 hash buckets) of retail's spill slots. */
void DrawRibbonStrips(int texture0, int texture1, TaboraVec *points,
                      int alpha0, int alpha1, int slot, int particleSegment)
{
    WorldQuad quad, glow;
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

    quad.tex0 = GetEffectTextureDescriptor(texture0);
    color0 = (alpha0 << 24) | 0x7F407F;
    quad.alpha = 0x8000000048ULL;
    quad.tex1 = 0xFF9000000260ULL;
    quad.clamp = 0;
    quad.colors[0] = quad.colors[1] = quad.colors[2] = quad.colors[3] = color0;
    glow.tex0 = GetEffectTextureDescriptor(texture1);
    width = 0.6f;
    scroll = g_beam_phases[slot];
    color1 = (alpha1 << 24) | 0xFF10FF;
    glow.colors[0] = glow.colors[1] = glow.colors[2] = glow.colors[3] = color1;
    glow.alpha = quad.alpha;
    glow.tex1 = quad.tex1;
    glow.clamp = quad.clamp;
    glow.uv[0][0] = 1; glow.uv[0][1] = 0; glow.uv[1][0] = 1; glow.uv[1][1] = 1;
    glow.uv[2][0] = 0; glow.uv[2][1] = 0; glow.uv[3][0] = 0; glow.uv[3][1] = 1;
    quad.uv[0][0] = scroll; quad.uv[0][1] = 0; quad.uv[1][0] = scroll; quad.uv[1][1] = 1;
    quad.uv[2][0] = scroll + 1; quad.uv[2][1] = 0; quad.uv[3][0] = scroll + 1; quad.uv[3][1] = 1;
    if (*(s16 *)(((char **)g_beam_slot_key)[slot] + 0xAA) == 0x1C /* moby class 28 */) width = 0.3f;
    base_width = width;
    *(VecQuad *)offsets[0] = 0;
    *(VecQuad *)offsets[1] = 0;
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
    FastVecCross(basis[1], basis[0], (*(TaboraVec *)g_hero.gravity_dir));
    vec_scale_to_length(basis[1], basis[1], -1);
    FastVecCross(basis[2], basis[1], basis[0]);
    qcopy(quad.corners[0], offsets[0]);
    FastVecScale(quad.corners[1], quad.corners[0], -1);
    qcopy(glow.corners[0], offsets[1]);
    FastVecScale(glow.corners[1], glow.corners[0], -1);
    transform_vector(endpoints[0], points[0], basis);
    transform_vector(endpoints[1], points[1], basis);
    FastVecSub(frame[0], endpoints[1], endpoints[0]);
    vec_scale_to_length(frame[0], frame[0], 1);
    FastVecSub(frame[1], g_hero_position_vec, endpoints[0]);
    FastVecCross(frame[2], frame[1], frame[0]);
    vec_scale_to_length(frame[2], frame[2], 1);
    FastVecCross(frame[1], frame[0], frame[2]);
    qcopy(frame[3], endpoints[0]);
    transform_vector(quad.corners[0], quad.corners[0], frame);
    transform_vector(quad.corners[1], quad.corners[1], frame);
    transform_vector(glow.corners[0], glow.corners[0], frame);
    transform_vector(glow.corners[1], glow.corners[1], frame);
    for (i = 1; i < last; i++) {
        qcopy(quad.corners[2], offsets[0]);
        FastVecScale(quad.corners[3], quad.corners[2], -1);
        qcopy(glow.corners[2], offsets[1]);
        FastVecScale(glow.corners[3], glow.corners[2], -1);
        transform_vector(endpoints[0], path[i], basis);
        transform_vector(endpoints[1], path[i + 1], basis);
        FastVecSub(frame[0], endpoints[1], endpoints[0]);
        vec_scale_to_length(frame[0], frame[0], 1);
        FastVecSub(frame[1], g_hero_position_vec, endpoints[0]);
        FastVecCross(frame[2], frame[1], frame[0]);
        vec_scale_to_length(frame[2], frame[2], 1);
        FastVecCross(frame[1], frame[0], frame[2]);
        qcopy(frame[3], endpoints[0]);
        transform_vector(quad.corners[2], quad.corners[2], frame);
        transform_vector(quad.corners[3], quad.corners[3], frame);
        transform_vector(glow.corners[2], glow.corners[2], frame);
        transform_vector(glow.corners[3], glow.corners[3], frame);
        if (i == 1) {
            saved0 = quad.colors[0]; saved1 = glow.colors[0];
            quad.colors[0] = quad.colors[1] = 0xFFFFFF;
            glow.colors[0] = glow.colors[1] = 0xFF10FF;
            draw_world_quad(&quad, 0, 0);
            draw_world_quad(&glow, 0, 0);
            quad.colors[0] = quad.colors[1] = quad.colors[2] = quad.colors[3] = saved0;
            glow.colors[0] = glow.colors[1] = glow.colors[2] = glow.colors[3] = saved1;
        } else {
            draw_world_quad(&quad, mode, flags);
            draw_world_quad(&glow, mode, flags);
        }
        qcopy(quad.corners[0], quad.corners[2]); qcopy(quad.corners[1], quad.corners[3]);
        qcopy(glow.corners[0], glow.corners[2]); qcopy(glow.corners[1], glow.corners[3]);
        if (i == segment && level_is_resident_flag_clear()) {
            owner = &((char **)g_beam_slot_key)[entry];
            randomRadius = math_random_float_range(0.03f, 0.15f);
            randomAngle = math_random_signed_float_range(0.3490659f, 0.6981318f);
            *(VecQuad *)particle = 0;
            particle[3] = particle[0] = 1;
            particle[0] = randomRadius * FastCos(randomAngle);
            particle[1] = randomRadius * FastSin(randomAngle);
            matrix_mul_vec3(particle, particle, g_slot_pane_matrices[row]);
            corner = func_001163B0() & mask;
            spark = part_spawn_short_lived(quad.corners[corner], particle, sparkCount, *owner);
            if (spark) {
                base = g_ribbon_base_data;
                visual = spark + 0x20;
                settings = *(char **)(base + 0xD4);
                spark[2] = settings[0];
                *(float *)(visual + 0x10) = 1 / IntToFloat(*(s16 *)(spark + 0xA));
                *(u32 *)(visual + 0x18) = 0x7F207F;
                *(float *)(spark + 0xC) = 150000;
                corner2 = func_001163B0() & mask;
                spark = part_spawn_short_lived(quad.corners[corner2], particle, flashCount, *owner);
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
            quad.uv[0][0] = current_scroll; quad.uv[0][1] = 0; quad.uv[1][0] = current_scroll; quad.uv[1][1] = 1;
            quad.uv[2][0] = current_scroll + 1; quad.uv[2][1] = 0; quad.uv[3][0] = current_scroll + 1; quad.uv[3][1] = 1;
        }
        offsets[0][2] = base_width + (0.05f - base_width) * taper;
        offsets[1][2] = offsets[0][2] + offsets[0][2];
    }
}
