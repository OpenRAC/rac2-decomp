/* draw_pulsing_glow_sphere_pal, the PAL copy of DrawPulsingGlowSphere: the same C. */
#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/render.h"
#include "structs/world_quad.h"

/* The private data of the object, as far as this file uses it. */
typedef struct DrawPulsingGlowSphere2Vars {
    /* 0x00 */ u8 pad_00[0x30C];
    /* 0x30C */ f32 unk_30C;
    /* 0x310 */ u8 pad_310[0x1A4];
    /* 0x4B4 */ f32 angle_4B4;
    /* 0x4B8 */ f32 angle_4B8;
    /* 0x4BC */ f32 angle_4BC;
    /* 0x4C0 */ f32 jitter;
    /* 0x4C4 */ u8 pad_4C4[0x180];
    /* 0x644 */ s32 size;
    /* 0x648 */ s32 texture;
} DrawPulsingGlowSphere2Vars;

extern int g_level_frame_count_l04[] __attribute__((sda));
extern void gfx_draw_billboard_sprite_l04(void *, int, unsigned int, int, float, float, float, float);
/* Integer and float arguments keep their order within each EE register bank. */
extern void gfx_draw_flash_quad(void *, int, int, float, float, float, float, float);

/* Draws the pulsing glow sphere around the bike: a colour-cycling textured sphere, three spinning
   billboard rings and a flash quad on top. alpha is -1 for full opacity (PAL). */
/* This unit is built with -g: retail's nops before the two latitude divisions
 * are the assembler's div.s floor after a line label, so keep one statement per
 * line. rows and cols must stay variables: as constants the loops' zero-trip
 * tests fold before gcse, which then hoists the vertex addresses into spill
 * slots. t is one local on purpose: its use in the inner loop, where $f12 is
 * already loaded for the next call, keeps it out of $f12 at the blend calls. */
void draw_pulsing_glow_sphere_pal(Moby *moby, int alpha)
{
    WorldQuad packet;
    float matrix[4][4] __attribute__((aligned(16)));
    DrawPulsingGlowSphere2Vars *vars = moby->pvars;
    float t, offset, lat0, lat1, lon0, lon1, u0, v0, v1, cos0, cos1;
    unsigned int color, alpha_bits, flare_color;
    int i, j;
    int rows = 10, cols = 10;

    t = FastSin(fast_fmod(IntToFloat(g_level_frame_count_l04[0]), 150.33334f) * 0.0066518844f * 6.283186f);
    t = (t + 1.0f) * 0.5f;
    if (alpha == -1) {
        color = FastTweenColor(0x1fb43264, 0x1f502800, t);
    } else {
        if (alpha < 0) {
            alpha = 0;
        }
        color = FastTweenColor(0x1fb43264, ((unsigned int)alpha << 24) | 0x502800, t);
    }
    offset = fast_fmod(IntToFloat(g_level_frame_count_l04[0]), 25.333334f) * 0.039473683f;
    euler_to_matrix(matrix, moby->rot);
    vec_copy(matrix[3], moby->position);
    vec_scale_to_length(matrix[0], matrix[0], 0.4f);
    vec_scale_to_length(matrix[1], matrix[1], 0.35f);
    vec_scale_to_length(matrix[2], matrix[2], 0.35f);
    packet.tex0 = GetEffectTextureDescriptor(21);
    packet.tex1 = GS_TEX1_SMOOTH;
    packet.alpha = GS_BLEND_ADD | GS_BLEND_FIXED(128);
    packet.clamp = GS_CLAMP_REPEAT;
    for (i = 0; i < rows; i++) {
        lat0 = IntToFloat(i) * 3.141593f / IntToFloat(rows) - 1.5707965f;
        lat1 = IntToFloat(i + 1) * 3.141593f / IntToFloat(rows) - 1.5707965f;
        v0 = (FastSin(lat0) + 1.0f) * 0.5f;
        v1 = (FastSin(lat1) + 1.0f) * 0.5f;
        for (j = 0; j < cols; j++) {
            lon0 = FastNormalizeAngle(IntToFloat(j) * 6.283186f / IntToFloat(cols));
            lon1 = FastNormalizeAngle(IntToFloat(j + 1) * 6.283186f / IntToFloat(cols));
            cos0 = FastCos(lon0);
            cos1 = FastCos(lon1);
            u0 = offset + (cos0 + 1.0f) * 0.5f;
            t = offset + (cos1 + 1.0f) * 0.5f;
            packet.uv[1][1] = v0;
            packet.uv[0][1] = v0;
            packet.uv[3][1] = v1;
            packet.uv[2][1] = v1;
            packet.colors[3] = color;
            packet.colors[2] = color;
            packet.colors[1] = color;
            packet.colors[0] = color;
            packet.uv[0][0] = u0;
            packet.uv[1][0] = t;
            packet.uv[2][0] = u0;
            packet.uv[3][0] = t;
            vec_build_spherical_offset(packet.corners[0], 1.0f, lon0, lat0);
            vec_build_spherical_offset(packet.corners[1], 1.0f, lon1, lat0);
            vec_build_spherical_offset(packet.corners[2], 1.0f, lon0, lat1);
            vec_build_spherical_offset(packet.corners[3], 1.0f, lon1, lat1);
            packet.corners[0][3] = 1.0f;
            packet.corners[1][3] = 1.0f;
            packet.corners[2][3] = 1.0f;
            packet.corners[3][3] = 1.0f;
            draw_world_quad(&packet, matrix, 0);
        }
    }
    vars->angle_4B4 = FastAddRotations(vars->angle_4B4, 0.01f);
    vars->angle_4B8 = FastAddRotations(vars->angle_4B8, -0.007f);
    vars->angle_4BC = FastAddRotations(vars->angle_4BC, 0.007f);
    vars->jitter = FastAddRotations(vars->jitter, vars->unk_30C * 0.1f);
    if (alpha == -1) {
        gfx_draw_billboard_sprite_l04(moby->position, vars->texture, 0x0fc8c8c8, 1, 0.495f, 0.35f, vars->angle_4B4, moby->rot[1]);
        gfx_draw_billboard_sprite_l04(moby->position, vars->texture, 0x0fc8c8c8, 1, 0.495f, 0.35f, vars->angle_4B8, moby->rot[1]);
        gfx_draw_billboard_sprite_l04(moby->position, 54, 0x28969600, 1, 0.385f, 0.35f, vars->angle_4BC, moby->rot[1]);
    } else {
        if (alpha < 0) {
            alpha = 0;
        }
        alpha_bits = (unsigned int)alpha << 24;
        flare_color = alpha_bits | 0xc8c8c8;
        gfx_draw_billboard_sprite_l04(moby->position, vars->texture, flare_color, 1, 0.495f, 0.35f, vars->angle_4B4, moby->rot[1]);
        gfx_draw_billboard_sprite_l04(moby->position, vars->texture, flare_color, 1, 0.495f, 0.35f, vars->angle_4B8, moby->rot[1]);
        gfx_draw_billboard_sprite_l04(moby->position, 54, alpha_bits | 0x969600, 1, 0.385f, 0.35f, vars->angle_4BC, moby->rot[1]);
    }
    gfx_draw_flash_quad(moby->position, vars->size, 0, 0.32f, 0.5f, vars->jitter, 0.0f, 0.0f);
}
