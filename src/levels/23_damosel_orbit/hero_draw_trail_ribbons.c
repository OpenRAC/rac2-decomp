#include "common.h"
#include "structs/gs_packet.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/math.h"
#include "game/particles.h"
#include "structs/world_quad.h"

/* hero_draw_trail_ribbons is a unit of its own: it reads its globals through $gp (-G8) and needs the
 * qcopy/qzero macros (see config/cflags.txt). */

/* the state object word, read through an absolute access */
extern u8 *g_mothership_boss_moby;

extern float g_mothership_scale_factor;

extern s32 g_spinning_quad_period;

extern float g_star_quad_scale __attribute__((sda));

extern float g_trail_ribbon_phase;

extern s16 g_effect_sound_handle_a __attribute__((sda));

extern s32 g_alpha_blend_a __attribute__((sda));

extern s32 g_alpha_blend_b __attribute__((sda));

extern s32 g_alpha_blend_c __attribute__((sda));

extern s32 g_alpha_blend_d __attribute__((sda));

extern s32 g_trail_color_start __attribute__((sda));

extern s32 g_trail_color_end __attribute__((sda));

extern float g_trail_uv_scroll_l23 __attribute__((sda));

extern float g_trail_uv_scroll_speed __attribute__((sda));

extern float g_trail_matrix_param __attribute__((sda));

extern float g_trail_length_scale __attribute__((sda));

extern s32 g_trail_effect_texture __attribute__((sda));

extern float g_trail_alpha_scale __attribute__((sda));

extern float g_trail_alpha_factor __attribute__((sda));

extern float g_trail_time_offset __attribute__((sda));

extern s32 g_trail_initial_alpha __attribute__((sda));

extern float g_trail_width_a __attribute__((sda));

extern float g_trail_width_b __attribute__((sda));

extern float g_trail_width_c __attribute__((sda));

/* the quad record handed to the draw helper */
/* the spin state at object + 0x68 */
typedef struct {
    float turn;
    s32 alpha;
} L23Spin3;

extern s32 g_effect_link_active_flags[];

extern VecQuad g_trail_ribbon_vertices[];

extern VecQuad g_trail_ribbon_dirs[];

extern VecQuad g_camera_eye_l23[];

/* releases the held handle, spawns a new one from jittered values, updates the globals, then
   draws one quad for every live entry of the 72-entry table, tilted by the spin state */
void hero_draw_trail_ribbons(Moby *moby) {
    L23Spin3 *pvars;
    WorldQuad quad;
    struct { VecQuad rows[4]; } matrix;
    VecQuad *mp;
    float *basis;
    VecQuad light_position[1];
    VecQuad axis[1];
    VecQuad rot[3];
    VecQuad base[1];
    VecQuad tip[1];
    VecQuad direction[1];
    VecQuad from_camera[1];
    VecQuad side[1];
    float light_red;
    float light_green;
    float light_blue;
    float f;
    float phase;
    float half_width;
    float scaled_distance;
    float ribbon_length;
    s32 i;
    u8 *boss;
    s64 alpha_blend;
    s64 texture;

    if (g_mothership_boss_moby != 0) {
        if (g_effect_sound_handle_a != -1) {
            gfx_free_point_light(g_effect_sound_handle_a);
        }
        FastVecScale(light_position, g_mothership_boss_moby + 0xE0, 10.0f);
        FastVecAdd(light_position, light_position, g_mothership_boss_moby + 0x10);
        f = math_random_float_range(0.0f, g_trail_width_a);
        light_red = g_trail_width_a + f;
        f = math_random_float_range(0.0f, g_trail_width_b);
        light_green = g_trail_width_b + f;
        f = math_random_float_range(0.0f, g_trail_width_c * 0.5f);
        light_blue = g_trail_width_c + f;
        g_effect_sound_handle_a = part_alloc_effect_slot_2_l00(light_position, 20.0f, 0.0f, light_red, light_green, light_blue);
        g_trail_uv_scroll_l23 = g_trail_uv_scroll_l23 - g_trail_uv_scroll_speed;
        g_star_quad_scale = g_mothership_scale_factor * 0.94f;
        pvars = moby->pvars;
        if (g_trail_uv_scroll_l23 <= -6.0f) {
            g_trail_uv_scroll_l23 = g_trail_uv_scroll_l23 + 6.0f;
        }
        i = moby->state_time % (g_spinning_quad_period >> 2);
        pvars->alpha = g_trail_initial_alpha;
        alpha_blend = g_alpha_blend_a | ((s64)g_alpha_blend_b << 2);
        alpha_blend |= (s64)g_alpha_blend_c << 4;
        alpha_blend |= (s64)g_alpha_blend_d << 6;
        alpha_blend |= (s64)pvars->alpha << 32;
        quad.alpha = alpha_blend;
        g_trail_alpha_scale = (float)pvars->alpha * g_trail_alpha_factor;
        texture = GetEffectTextureDescriptor(g_trail_effect_texture);
        quad.tex1 = GS_TEX1_SMOOTH;
        quad.tex0 = texture;
        quad.clamp = GS_CLAMP_REPEAT;
        VU1_addGSregister(GS_REG_TEST, GS_TEST_NO_ALPHA(0) | GS_FAIL_COLOUR | GS_DEPTH_CLOSER);
        boss = g_mothership_boss_moby;
        qcopy_nc(matrix.rows, boss + 0xC0);
        qcopy_nc(&matrix.rows[1], boss + 0xD0);
        qcopy_nc(&matrix.rows[2], boss + 0xE0);
        qzero_nc(&matrix.rows[3]);
        mp = matrix.rows;
        scale_matrix_rows(mp, mp, g_trail_matrix_param);
        qcopy(&matrix.rows[3], g_mothership_boss_moby + 0x10);
        ((float *)&matrix.rows[3])[3] = 1.0f;
        basis = (float *)mp;
        qzero_nc(axis);
        ((float *)axis)[2] = pvars->turn;
        euler_rotation_basis(rot, axis);
        multiply_matrix3x3(basis, basis, rot);
        quad.colors[0] = quad.colors[1] = g_trail_color_start;
        quad.colors[2] = quad.colors[3] = g_trail_color_end;
        for (i = 0; i < 0x48; i++) {
            if (g_effect_link_active_flags[i] != 0) {
                half_width = g_trail_alpha_scale;
                transform_vector(base, &g_trail_ribbon_vertices[i], &matrix);
                matrix_mul_vec3(direction, &g_trail_ribbon_dirs[i], mp);
                FastVecSub(from_camera, base, g_camera_eye_l23);
                FastVecCross(side, direction, from_camera);
                vec_scale_to_length(side, side, half_width);
                f = FastVecLength(from_camera);
                scaled_distance = f * g_trail_length_scale;
                phase = g_trail_ribbon_phase;
                ribbon_length = scaled_distance * phase;
                g_trail_ribbon_phase = phase + g_trail_time_offset;
                if (g_trail_ribbon_phase > 1.0f) {
                    g_trail_ribbon_phase = 1.0f;
                }
                FastVecScale(tip, direction, ribbon_length);
                FastVecAdd(tip, tip, base);
                FastVecAdd(quad.corners, base, side);
                FastVecSub(quad.corners[1], base, side);
                FastVecAdd(quad.corners[2], tip, side);
                FastVecSub(quad.corners[3], tip, side);
                quad.uv[0][1] = 0.0f;
                quad.uv[1][1] = 1.0f;
                quad.uv[2][1] = 0.0f;
                quad.uv[3][1] = 1.0f;
                quad.uv[2][0] = quad.uv[3][0] = g_trail_uv_scroll_l23 + 1.0f;
                quad.uv[0][0] = quad.uv[1][0] = g_trail_uv_scroll_l23;
                draw_world_quad(&quad, 0, 0);
            }
        }
    }
}
