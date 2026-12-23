#include "common.h"

/* func_L23_0042A018 is a unit of its own: it reads its globals through $gp (-G8) and needs
 * -frac2-hazard-labels (see config/cflags.txt). */

typedef int TI16 __attribute__((mode(TI)));

/* the state object word, read through an absolute access */
extern u8 *D_L23_001B1484_2;

extern float g_mothership_scale_factor;

extern float g_spinning_quad_alpha_scale;

extern s32 g_spinning_quad_period;

extern s32 g_spinning_quad_turn_speed;

extern s32 g_spinning_quad_alpha_base;

extern float g_star_quad_scale;

extern s32 g_boss_fight_timer;

extern s32 g_alpha_blend_a __attribute__((sda));

extern s32 g_alpha_blend_b __attribute__((sda));

extern s32 g_alpha_blend_c __attribute__((sda));

extern s32 g_alpha_blend_d __attribute__((sda));

extern s32 g_star_effect_texture __attribute__((sda));

extern s32 g_trail_color_start __attribute__((sda));

extern s32 g_trail_color_end __attribute__((sda));

extern float g_star_spin_speed __attribute__((sda));

extern float g_star_size_min __attribute__((sda));

extern float g_star_size_max __attribute__((sda));

extern float g_star_offset_a __attribute__((sda));

extern float g_star_offset_b __attribute__((sda));

extern float g_star_offset_c __attribute__((sda));

extern float g_star_offset_d __attribute__((sda));

extern float g_star_offset_e __attribute__((sda));

extern float g_star_offset_f __attribute__((sda));

extern float g_star_offset_g __attribute__((sda));

extern float g_star_offset_h __attribute__((sda));

/* the quad record handed to the draw helper */
typedef struct {
    TI16 pos[4];
    u32 col[4];
    float uv[4][2];
    s64 tail[4];
} L23Quad;

/* the spin state at object + 0x68 */
typedef struct {
    float turn;
    s32 alpha;
    float spin;
} L23Spin;

typedef struct {
    s16 a;
    s16 b;
} L23Corner;

extern L23Corner g_star_quad_corners[][4];

extern TI16 g_star_quad_vertices[];

extern float g_star_quad_uvs[][2];

extern float FastAddRotations(float, float);

extern float math_fast_sin_or_cos_b(float);

extern float math_fast_sin_or_cos_a(float);

extern float math_fast_float_g(float);

extern float math_random_float_range(float, float);

extern long long GetEffectTextureDescriptor(s32);

extern void VU1_addGSregister(u32, u64);

extern void FastVecScale(void *, void *, float);

extern void euler_rotation_basis(void *, void *);

extern void multiply_matrix3x3(void *, void *, void *);

extern void draw_world_quad(void *, void *, s32);

/* updates the spin state at +0x68 and draws 72 quads of four corners each (corner positions from
   one table, uv from another; the colour and two GS words sit in the packet), the packet's matrix
   being the object's rotation rows turned about the spin angle */
void gfx_draw_spinning_star_quads(u8 *moby) {
    L23Spin *pvars;
    L23Quad quad;
    TI16 m[4];
    TI16 axis[1];
    TI16 rot[3];
    float f;
    float u_scale;
    float u_offset;
    float v_scale;
    float v_offset;
    s32 i;
    u8 *boss;
    s32 k;
    u32 color;
    s64 alpha_blend;
    s64 texture;
    float *uvy0;
    float *uvx0;

    if (D_L23_001B1484_2 != 0) {
        pvars = *(L23Spin **)(moby + 0x68);
        g_star_quad_scale = g_mothership_scale_factor * 1.1f;
        pvars->turn = FastAddRotations(pvars->turn, (float)g_spinning_quad_turn_speed * 0.00029088825f);
        f = math_fast_sin_or_cos_b((float)(*(u16 *)(moby + 0x96) % g_spinning_quad_period) * (1.0f / (float)g_spinning_quad_period) * 3.1415927f);
        pvars->alpha = (s32)(f * g_spinning_quad_alpha_scale);
        pvars->alpha += g_spinning_quad_alpha_base;
        alpha_blend = g_alpha_blend_a | ((s64)g_alpha_blend_b << 2);
        alpha_blend |= (s64)g_alpha_blend_c << 4;
        alpha_blend |= (s64)g_alpha_blend_d << 6;
        alpha_blend |= (s64)pvars->alpha << 32;
        quad.tail[3] = alpha_blend;
        texture = GetEffectTextureDescriptor(g_star_effect_texture);
        quad.tail[2] = 0xFF9000000260LL;
        quad.tail[1] = texture;
        quad.tail[0] = 0;
        VU1_addGSregister(0x47, 0x53001);
        boss = D_L23_001B1484_2;
        qcopy_nc(&m[0], boss + 0xC0);
        qcopy_nc(&m[1], boss + 0xD0);
        qcopy_nc(&m[2], boss + 0xE0);
        qcopy(&m[3], boss + 0x10);
        ((float *)&m[3])[3] = 1.0f;
        qzero_nc(axis);
        ((float *)axis)[2] = pvars->turn;
        euler_rotation_basis(rot, axis);
        multiply_matrix3x3(m, m, rot);
        if (g_boss_fight_timer == 0) {
            color = (pvars->alpha << 24) + (g_trail_color_start & 0xFFFFFF);
            quad.col[3] = color;
            quad.col[2] = color;
            quad.col[1] = color;
            quad.col[0] = color;
        } else {
            color = (pvars->alpha << 24) + (g_trail_color_end & 0xFFFFFF);
            quad.col[3] = color;
            quad.col[2] = color;
            quad.col[1] = color;
            quad.col[0] = color;
        }
        for (i = 0, uvx0 = &quad.uv[0][0], uvy0 = &quad.uv[0][1]; i < 0x48; i++) {
            L23Corner (*corner_table)[4] = g_star_quad_corners;
            L23Corner *corner = corner_table[i];
            float *uvy = uvy0;
            float *uvx = uvx0;
            TI16 *pos = quad.pos;

            for (k = 3; k >= 0; k--) {
                s32 uv_index = corner->b;

                FastVecScale(pos, &g_star_quad_vertices[corner->a], g_star_quad_scale);
                pvars->spin = FastAddRotations(pvars->spin, g_star_spin_speed * 0.00029088825f);
                math_fast_float_g(pvars->spin);
                if (g_boss_fight_timer == 0) {
                    u_scale = math_fast_sin_or_cos_a(pvars->spin) * g_star_offset_a;
                    u_offset = math_fast_sin_or_cos_b(pvars->spin) * g_star_offset_b;
                    v_scale = math_fast_sin_or_cos_a(pvars->spin) * g_star_offset_c;
                    v_offset = math_fast_sin_or_cos_b(pvars->spin) * g_star_offset_d;
                } else {
                    u_scale = math_fast_sin_or_cos_a(pvars->spin) * g_star_offset_e;
                    u_offset = math_fast_sin_or_cos_b(pvars->spin) * g_star_offset_f;
                    v_scale = math_fast_sin_or_cos_a(pvars->spin) * g_star_offset_g;
                    v_offset = math_fast_sin_or_cos_b(pvars->spin) * g_star_offset_h;
                }
                f = math_random_float_range(g_star_size_min, g_star_size_max);
                *uvx = (g_star_quad_uvs[uv_index][0] * u_scale + u_offset) * f;
                *uvy = g_star_quad_uvs[uv_index][1] * v_scale + v_offset;
                pos++;
                corner++;
                uvx += 2;
                uvy += 2;
            }
            draw_world_quad(&quad, m, 0);
        }
    }
}
