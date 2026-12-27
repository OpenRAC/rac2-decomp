/* DrawDomeEffect_pal, the PAL copy of DrawDomeEffect: the same C. */
#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/render.h"
#include "structs/gs_packet.h"

/* DrawDomeEffect_pal has a unit of its own because it needs -g: retail pads its first
   division (lo's div.s) against the statement's line label, see the div.s floor in
   docs/build/compiler-notes.md. */


/* The dome's state (L04_C678Vars in part_spawn_paired_sparks.c): a height per band segment, then the
   radius, the owner, the fade timer and the age the radius and heights are scaled by. */
typedef struct {
    float heights[28];
    float radius;
    void *owner;
    int timer;
    float age;
} L04_DomeVars;

extern int g_level_frame_count_l04 MACRO_ADDR;

/* Draws the shield dome: ten rings of sixteen quads over the upper sphere, fading in at the
   seam, then three rings of a jagged band of twenty-eight quads around its base. */
void DrawDomeEffect_pal(Moby *moby)
{
    struct {
        float vertices[4][4];
        unsigned int colors[4];
        float uv[8];
        unsigned long packet[4];
    } quad;
    float matrix[16];
    union { VecQuad q; float f[4]; } rotation;
    L04_DomeVars *dome = moby->pvars;
    float radius = dome->radius * dome->age;
    float u_scroll = fast_fmod(IntToFloat(g_level_frame_count_l04), 25.333334f) * (1.0f / 25.333334f);
    int i, j, band_ring, segment;

    rotation.q = *(VecQuad *)moby->rot;
    rotation.f[0] = 0;
    euler_to_matrix(matrix, &rotation);
    vec_copy(matrix + 0xC, moby->position);
    quad.packet[1] = GetEffectTextureDescriptor(21);
    quad.packet[2] = GS_TEX1_SMOOTH;
    quad.packet[3] = GS_BLEND_ADD | GS_BLEND_FIXED(128);
    quad.packet[0] = 0;
    for (i = 0; i < 10; i++) {
        float elevation_low = IntToFloat(i) * DEG(10) / IntToFloat(10) - DEG(5);
        float elevation_high = IntToFloat(i + 1) * DEG(10) / IntToFloat(10) - DEG(5);
        for (j = 0; j < 16; j++) {
            float left = FastNormalizeAngle(IntToFloat(j) * DEG(80) / IntToFloat(16)) - DEG(40);
            float right = FastNormalizeAngle(IntToFloat(j + 1) * DEG(80) / IntToFloat(16)) - DEG(40);
            float alpha, base_alpha;
            int alpha_low, alpha_high;
            quad.uv[0] = u_scroll + (FastCos(left) + 1.0f) * 0.5f;
            quad.uv[2] = u_scroll + (FastCos(right) + 1.0f) * 0.5f;
            quad.uv[4] = u_scroll + (FastCos(left) + 1.0f) * 0.5f;
            quad.uv[6] = u_scroll + (FastCos(right) + 1.0f) * 0.5f;
            quad.uv[1] = (FastSin(elevation_low) + 1.0f) * 0.5f;
            quad.uv[3] = (FastSin(elevation_low) + 1.0f) * 0.5f;
            quad.uv[5] = (FastSin(elevation_high) + 1.0f) * 0.5f;
            quad.uv[7] = (FastSin(elevation_high) + 1.0f) * 0.5f;
            base_alpha = IntToFloat(64);
            if (dome->timer) alpha = IntToFloat(dome->timer) * (base_alpha * (1.0f / 15.0f));
            else alpha = base_alpha;
            alpha_low = FloatToInt(alpha * FastSin(IntToFloat(i) * DEG(180) / IntToFloat(10)));
            alpha_high = FloatToInt(alpha * FastSin(IntToFloat(i + 1) * DEG(180) / IntToFloat(10)));
            quad.colors[0] = j ? ((unsigned)alpha_low << 24) | 0xA06060 : 0xA06060;
            quad.colors[1] = j != 15 ? ((unsigned)alpha_low << 24) | 0xA06060 : 0xA06060;
            quad.colors[2] = j ? ((unsigned)alpha_high << 24) | 0xA06060 : 0xA06060;
            quad.colors[3] = j != 15 ? ((unsigned)alpha_high << 24) | 0xA06060 : 0xA06060;
            vec_build_spherical_offset(quad.vertices[0], radius, left, elevation_low);
            vec_build_spherical_offset(quad.vertices[1], radius, right, elevation_low);
            vec_build_spherical_offset(quad.vertices[2], radius, left, elevation_high);
            vec_build_spherical_offset(quad.vertices[3], radius, right, elevation_high);
            quad.vertices[0][3] = 1.0f;
            quad.vertices[1][3] = 1.0f;
            quad.vertices[2][3] = 1.0f;
            quad.vertices[3][3] = 1.0f;
            draw_world_quad(&quad, matrix, 0);
        }
    }
    quad.packet[1] = GetEffectTextureDescriptor(14);
    for (band_ring = 0; band_ring < 3; band_ring++) {
        float previous_height = 0, previous_angle = 0;
        for (segment = 0; segment < 28; segment++) {
            float left = FastNormalizeAngle(IntToFloat(segment) * 0.04986656f) - DEG(40);
            float right = FastNormalizeAngle(IntToFloat(segment + 1) * 0.04986656f) - DEG(40);
            float next_angle = math_random_float_range(left, right);
            float alpha, height;
            unsigned int color;
            if (segment == 0) previous_angle = left;
            else if (segment == 27) next_angle = right;
            quad.uv[0] = IntToFloat(segment) * (1.0f / 28.0f);
            quad.uv[2] = IntToFloat(segment + 1) * (1.0f / 28.0f);
            quad.uv[4] = IntToFloat(segment) * (1.0f / 28.0f);
            quad.uv[6] = IntToFloat(segment + 1) * (1.0f / 28.0f);
            quad.uv[1] = 0;
            quad.uv[3] = 0;
            quad.uv[5] = 1;
            quad.uv[7] = 1;
            if (dome->timer) alpha = 1.0f - IntToFloat(dome->timer) * (1.0f / 15.0f);
            else alpha = 0;
            if (alpha < 0) alpha = 0;
            color = FastTweenColor(0x7FC04070, 0xFF0000, alpha);
            quad.colors[0] = quad.colors[1] = quad.colors[2] = quad.colors[3] = color;
            height = (dome->heights[segment] * (math_random_float_range(-1, 1) * DEG(1))) * dome->age;
            if (height > PER_SEC(DEG(240))) height = PER_SEC(DEG(240));
            if (height < -PER_SEC(DEG(240))) height = -PER_SEC(DEG(240));
            if (segment == 0) previous_height = 0;
            vec_build_spherical_offset(quad.vertices[0], radius, previous_angle, previous_height);
            vec_build_spherical_offset(quad.vertices[1], radius, next_angle, height);
            vec_build_spherical_offset(quad.vertices[2], radius, previous_angle, previous_height);
            vec_build_spherical_offset(quad.vertices[3], radius, next_angle, height);
            previous_height = height;
            previous_angle = next_angle;
            quad.vertices[2][2] -= 0.15f;
            quad.vertices[3][2] -= 0.15f;
            quad.vertices[0][3] = 1.0f;
            quad.vertices[1][3] = 1.0f;
            quad.vertices[2][3] = 1.0f;
            quad.vertices[3][3] = 1.0f;
            draw_world_quad(&quad, matrix, 0);
        }
    }
}
