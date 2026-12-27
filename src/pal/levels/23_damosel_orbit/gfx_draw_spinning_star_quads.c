/* gfx_draw_spinning_star_quads_pal, the PAL copy of gfx_draw_spinning_star_quads: the same C. */
#include "common.h"
#include "pal_units.h"
#include "structs/gs_packet.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/render.h"
#include "structs/world_quad.h"

/* gfx_draw_spinning_star_quads_pal is a unit of its own: it reads its globals through $gp (-G8) and needs
 * -frac2-hazard-labels (see config/cflags.txt). */

/* the state object word, read through an absolute access */
extern u8 *g_mothership_boss_moby;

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

extern VecQuad g_star_quad_vertices[];

extern float g_star_quad_uvs[][2];

/* updates the spin state at +0x68 and draws 72 quads of four corners each (corner positions from
   one table, uv from another; the colour and two GS words sit in the packet), the packet's matrix
   being the object's rotation rows turned about the spin angle */
void gfx_draw_spinning_star_quads_pal(Moby *moby) {
    L23Spin *vars;
    WorldQuad quad;
    VecQuad m[4];
    VecQuad axis[1];
    VecQuad rot[3];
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

    if (g_mothership_boss_moby != 0) {
        vars = moby->pvars;
        g_star_quad_scale = g_mothership_scale_factor * 1.1f;
        vars->turn = FastAddRotations(vars->turn, (float)g_spinning_quad_turn_speed * PAL_SPEED(DEG_PER_SEC(1)));
        f = FastSin((float)(moby->state_time % g_spinning_quad_period) * (1.0f / (float)g_spinning_quad_period) * PI);
        vars->alpha = (s32)(f * g_spinning_quad_alpha_scale);
        vars->alpha += g_spinning_quad_alpha_base;
        alpha_blend = g_alpha_blend_a | ((s64)g_alpha_blend_b << 2);
        alpha_blend |= (s64)g_alpha_blend_c << 4;
        alpha_blend |= (s64)g_alpha_blend_d << 6;
        alpha_blend |= (s64)vars->alpha << 32;
        quad.alpha = alpha_blend;
        texture = GetEffectTextureDescriptor(g_star_effect_texture);
        quad.tex1 = GS_TEX1_SMOOTH;
        quad.tex0 = texture;
        quad.clamp = GS_CLAMP_REPEAT;
        VU1_addGSregister(GS_REG_TEST, GS_TEST_NO_ALPHA(0) | GS_FAIL_COLOUR | GS_DEPTH_CLOSER);
        boss = g_mothership_boss_moby;
        qcopy_nc(m, boss + 0xC0);
        qcopy_nc(&m[1], boss + 0xD0);
        qcopy_nc(&m[2], boss + 0xE0);
        qcopy(&m[3], boss + 0x10);
        ((float *)&m[3])[3] = 1.0f;
        qzero_nc(axis);
        ((float *)axis)[2] = vars->turn;
        euler_rotation_basis(rot, axis);
        multiply_matrix3x3(m, m, rot);
        if (g_boss_fight_timer == 0) {
            color = (vars->alpha << 24) + (g_trail_color_start & 0xFFFFFF);
            quad.colors[3] = color;
            quad.colors[2] = color;
            quad.colors[1] = color;
            quad.colors[0] = color;
        } else {
            color = (vars->alpha << 24) + (g_trail_color_end & 0xFFFFFF);
            quad.colors[3] = color;
            quad.colors[2] = color;
            quad.colors[1] = color;
            quad.colors[0] = color;
        }
        for (i = 0, uvx0 = quad.uv[0], uvy0 = &quad.uv[0][1]; i < 0x48; i++) {
            L23Corner (*corner_table)[4] = g_star_quad_corners;
            L23Corner *corner = corner_table[i];
            float *uvy = uvy0;
            float *uvx = uvx0;
            VecQuad *pos = quad.corners;

            for (k = 3; k >= 0; k--) {
                s32 uv_index = corner->b;

                FastVecScale(pos, &g_star_quad_vertices[corner->a], g_star_quad_scale);
                vars->spin = FastAddRotations(vars->spin, g_star_spin_speed * PAL_SPEED(DEG_PER_SEC(1)));
                FastNormalizeAngle(vars->spin);
                if (g_boss_fight_timer == 0) {
                    u_scale = FastCos(vars->spin) * g_star_offset_a;
                    u_offset = FastSin(vars->spin) * g_star_offset_b;
                    v_scale = FastCos(vars->spin) * g_star_offset_c;
                    v_offset = FastSin(vars->spin) * g_star_offset_d;
                } else {
                    u_scale = FastCos(vars->spin) * g_star_offset_e;
                    u_offset = FastSin(vars->spin) * g_star_offset_f;
                    v_scale = FastCos(vars->spin) * g_star_offset_g;
                    v_offset = FastSin(vars->spin) * g_star_offset_h;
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
