#include "common.h"

/* func_L04_003FBEF8 has a unit of its own because it needs -g: retail pads its first
   division (lo's div.s) against the statement's line label, see the div.s floor in
   docs/build/compiler-notes.md. */

typedef int QuadWord __attribute__((mode(TI)));

/* The dome's state (L04_C678Vars in L04_003C8380.c): a height per band segment, then the
   radius, the owner, the fade timer and the age the radius and heights are scaled by. */
typedef struct {
    float heights[28];
    float radius;
    void *owner;
    int timer;
    float age;
} L04_DomeVars;

extern int g_game_tick_counter MACRO_ADDR;
extern unsigned long GetEffectTextureDescriptor(int);
extern void draw_world_quad(void *, void *, int);
extern float math_fast_sin_or_cos_a(float);
extern float math_fast_sin_or_cos_b(float);
extern void euler_to_matrix(void *, void *);
extern float math_fast_float_g(float);
extern float IntToFloat(int);
extern int FloatToInt(float);
extern float fast_fmod(float, float);
extern unsigned int FastTweenColor(unsigned int, unsigned int, float);
extern float math_random_float_range(float, float);
extern void vec_build_spherical_offset(void *, float, float, float);

/* Draws the shield dome: ten rings of sixteen quads over the upper sphere, fading in at the
   seam, then three rings of a jagged band of twenty-eight quads around its base. */
void DrawDomeEffect(unsigned char *moby)
{
    struct {
        float vertices[4][4];
        unsigned int colors[4];
        float uv[8];
        unsigned long packet[4];
    } quad;
    float matrix[16];
    union { QuadWord q; float f[4]; } rotation;
    L04_DomeVars *dome = *(L04_DomeVars **)(moby + 0x68);
    float radius = dome->radius * dome->age;
    float u_scroll = fast_fmod(IntToFloat(g_game_tick_counter), 30.0f) * (1.0f / 30.0f);
    int i, j, band_ring, segment;

    rotation.q = *(QuadWord *)(moby + 0xF0);
    rotation.f[0] = 0;
    euler_to_matrix(matrix, &rotation);
    *(QuadWord *)(matrix + 12) = *(QuadWord *)(moby + 0x10);
    quad.packet[1] = GetEffectTextureDescriptor(21);
    quad.packet[2] = 0xFF9000000260UL;
    quad.packet[3] = 0x8000000048UL;
    quad.packet[0] = 0;
    for (i = 0; i < 10; i++) {
        float elevation_low = IntToFloat(i) * 0.17453295f / IntToFloat(10) - 0.087266475f;
        float elevation_high = IntToFloat(i + 1) * 0.17453295f / IntToFloat(10) - 0.087266475f;
        for (j = 0; j < 16; j++) {
            float left = math_fast_float_g(IntToFloat(j) * 1.3962636f / IntToFloat(16)) - 0.6981318f;
            float right = math_fast_float_g(IntToFloat(j + 1) * 1.3962636f / IntToFloat(16)) - 0.6981318f;
            float alpha, base_alpha;
            int alpha_low, alpha_high;
            quad.uv[0] = u_scroll + (math_fast_sin_or_cos_a(left) + 1.0f) * 0.5f;
            quad.uv[2] = u_scroll + (math_fast_sin_or_cos_a(right) + 1.0f) * 0.5f;
            quad.uv[4] = u_scroll + (math_fast_sin_or_cos_a(left) + 1.0f) * 0.5f;
            quad.uv[6] = u_scroll + (math_fast_sin_or_cos_a(right) + 1.0f) * 0.5f;
            quad.uv[1] = (math_fast_sin_or_cos_b(elevation_low) + 1.0f) * 0.5f;
            quad.uv[3] = (math_fast_sin_or_cos_b(elevation_low) + 1.0f) * 0.5f;
            quad.uv[5] = (math_fast_sin_or_cos_b(elevation_high) + 1.0f) * 0.5f;
            quad.uv[7] = (math_fast_sin_or_cos_b(elevation_high) + 1.0f) * 0.5f;
            base_alpha = IntToFloat(64);
            if (dome->timer) alpha = IntToFloat(dome->timer) * (base_alpha * (1.0f / 15.0f));
            else alpha = base_alpha;
            alpha_low = FloatToInt(alpha * math_fast_sin_or_cos_b(IntToFloat(i) * 3.141593f / IntToFloat(10)));
            alpha_high = FloatToInt(alpha * math_fast_sin_or_cos_b(IntToFloat(i + 1) * 3.141593f / IntToFloat(10)));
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
            float left = math_fast_float_g(IntToFloat(segment) * 0.04986656f) - 0.6981318f;
            float right = math_fast_float_g(IntToFloat(segment + 1) * 0.04986656f) - 0.6981318f;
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
            height = (dome->heights[segment] * (math_random_float_range(-1, 1) * 0.017453294f)) * dome->age;
            if (height > 0.069813184f) height = 0.069813184f;
            if (height < -0.069813184f) height = -0.069813184f;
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
