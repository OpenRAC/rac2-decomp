#include "common.h"
#include "units.h"
#include "structs/gs_packet.h"
#include "game/math.h"
#include "game/render.h"

/* Draws 40 quads from the level's quad table at the state object: refreshes the scale, spin and
   alpha, then transforms each quad's four corners. A unit of its own: its symbols mix macro addresses
   and $gp, and -frac2-hazard-labels keeps the label of the division guard on its padding nop. The
   non-clobbering copies write only private stack rows, so the state pointer read and its +0xE0
   address stay live through to multiply_vectors_xyz's third argument. */

#include "structs/moby.h"
#include "structs/world_quad.h"
#include "structs/vector.h"

typedef struct { s16 a; s16 b; } Pair;

typedef struct { float angle; s32 alpha; } Vars;

extern Moby *g_mothership_boss_moby MACRO_ADDR;
extern s32 g_spinning_quad_turn_speed MACRO_ADDR;
extern float g_mothership_scale_factor MACRO_ADDR;
extern s32 g_spinning_quad_period MACRO_ADDR;
extern float g_spinning_quad_alpha_scale MACRO_ADDR;
extern s32 g_spinning_quad_alpha_base MACRO_ADDR;
extern float g_spinning_quad_scale MACRO_ADDR;
extern s32 g_quad_alpha_a __attribute__((sda));
extern s32 g_quad_alpha_b __attribute__((sda));
extern s32 g_quad_alpha_c __attribute__((sda));
extern s32 g_quad_alpha_d __attribute__((sda));
extern s32 g_quad_effect_texture __attribute__((sda));
extern s32 g_quad_l23_color __attribute__((sda));
extern float g_quad_l23_depth __attribute__((sda));
extern float g_spinning_quad_vertices[][4];
extern float g_spinning_quad_uvs[][2];
extern Pair g_spinning_quad_corner_pairs[][4];

extern float FastAddRotations(float, float);
extern float FastSin(float);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecScale(void *, void *, float);

/* Advances the spin angle and pulsing alpha, then draws the 40 quads of the level's quad table,
   oriented with the boss moby and lifted along its up axis. Does nothing without a boss. */
void gfx_draw_spinning_quad_table(Moby *moby) {
    WorldQuad quad;
    float matrix[12];
    float position[4];
    float offset[4];
    float v4[4];
    float spin_matrix[12];
    u64 alpha_blend;
    float wave;
    s32 alpha_value;
    s32 base_alpha;
    Vars *pvars;
    s32 period;
    s32 i;
    s32 j;
    s32 uv_index;

    if (g_mothership_boss_moby != 0) {
        pvars = moby->pvars;
        g_spinning_quad_scale = g_mothership_scale_factor * 1.1f;
        pvars->angle = FastAddRotations(pvars->angle, (float)g_spinning_quad_turn_speed * DEG_PER_SEC(1));
        period = g_spinning_quad_period;
        wave = FastSin((float)(s32)(moby->state_time % period) * (1.0f / (float)period) * PI);
        alpha_value = g_spinning_quad_alpha_base;
        base_alpha = alpha_value;
        alpha_value = (s32)(wave * g_spinning_quad_alpha_scale) + base_alpha;
        pvars->alpha = alpha_value;
        alpha_blend = (u64)g_quad_alpha_a | ((u64)g_quad_alpha_b << 2);
        alpha_blend |= (u64)g_quad_alpha_c << 4;
        alpha_blend |= (u64)g_quad_alpha_d << 6;
        quad.alpha = alpha_blend | ((u64)pvars->alpha << 32);
        quad.tex0 = GetEffectTextureDescriptor(g_quad_effect_texture);
        quad.tex1 = GS_TEX1_SMOOTH;
        quad.clamp = GS_CLAMP_REPEAT;
        VU1_addGSregister(GS_REG_TEST, GS_TEST_NO_ALPHA(0) | GS_FAIL_COLOUR | GS_DEPTH_CLOSER);
        qcopy(matrix, moby->rot_rows);
        qcopy(matrix + 4, moby->rot_rows[1]);
        qcopy(matrix + 8, moby->rot_rows[2]);
        qcopy_nc(matrix, g_mothership_boss_moby->rot_rows[0]);
        qcopy_nc(matrix + 4, g_mothership_boss_moby->rot_rows[1]);
        qcopy_nc(matrix + 8, g_mothership_boss_moby->rot_rows[2]);
        qcopy_nc(position, g_mothership_boss_moby->position);
        *(VecQuad *)v4 = 0;
        v4[3] = 1.0f;
        v4[2] = g_quad_l23_depth;
        vec_copy(offset, v4);
        multiply_vectors_xyz(offset, offset, g_mothership_boss_moby->rot_rows[2]);
        FastVecAdd(position, g_mothership_boss_moby->position, offset);
        qzero_nc(v4);
        v4[2] = pvars->angle;
        euler_rotation_basis(spin_matrix, v4);
        multiply_matrix3x3(matrix, matrix, spin_matrix);
        position[3] = 1.0f;
        quad.colors[3] = g_quad_l23_color;
        quad.colors[2] = g_quad_l23_color;
        quad.colors[1] = g_quad_l23_color;
        quad.colors[0] = g_quad_l23_color;
        for (i = 0; i < 40; i++) {
            for (j = 0; j < 4; j++) {
                uv_index = g_spinning_quad_corner_pairs[i][j].b;
                FastVecScale(&quad.corners[j], g_spinning_quad_vertices[g_spinning_quad_corner_pairs[i][j].a], g_spinning_quad_scale);
                quad.uv[j][0] = g_spinning_quad_uvs[uv_index][0];
                quad.uv[j][1] = g_spinning_quad_uvs[uv_index][1];
            }
            draw_world_quad(&quad, matrix, 0);
        }
    }
}
