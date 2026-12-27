#include "common.h"
#include "pal_units.h"
#include "structs/gs_packet.h"
#include "game/math.h"
#include "game/render.h"


#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/world_quad.h"
typedef struct { s16 a; s16 b; } Pair;
typedef struct { float angle; s32 fix; } Vars;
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
extern void FastVecScale(float, void *, void *);

/* Updates the spin state at +0x68 and draws the 40 spinning quads of the table around the mothership boss (PAL). */
void gfx_draw_spinning_quad_table_pal(Moby *moby) {
    WorldQuad quad;
    float matrix[12];
    float center[4];
    float offset[4];
    float temp_vec[4];
    float spin_matrix[12];
    u64 alpha;
    float wave;
    s32 alpha_value;
    s32 alpha_base;
    Vars *payload;
    s32 period;
    s32 i;
    s32 j;
    s32 uv;

    if (g_mothership_boss_moby != 0) {
        payload = moby->pvars;
        g_spinning_quad_scale = g_mothership_scale_factor * 1.1f;
        payload->angle = FastAddRotations(payload->angle, (float)g_spinning_quad_turn_speed * PAL_SPEED(DEG_PER_SEC(1)));
        period = g_spinning_quad_period;
        wave = FastSin((float)(s32)(moby->state_time % period) * (1.0f / (float)period) * PI);
        alpha_value = g_spinning_quad_alpha_base;
        alpha_base = alpha_value;
        alpha_value = (s32)(wave * g_spinning_quad_alpha_scale) + alpha_base;
        payload->fix = alpha_value;
        alpha = (u64)g_quad_alpha_a | ((u64)g_quad_alpha_b << 2);
        alpha |= (u64)g_quad_alpha_c << 4;
        alpha |= (u64)g_quad_alpha_d << 6;
        quad.alpha = alpha | ((u64)payload->fix << 32);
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
        qcopy_nc(center, g_mothership_boss_moby->position);
        *(VecQuad *)temp_vec = 0;
        temp_vec[3] = 1.0f;
        temp_vec[2] = g_quad_l23_depth;
        vec_copy(offset, temp_vec);
        multiply_vectors_xyz(offset, offset, g_mothership_boss_moby->rot_rows[2]);
        FastVecAdd(center, g_mothership_boss_moby->position, offset);
        qzero_nc(temp_vec);
        temp_vec[2] = payload->angle;
        euler_rotation_basis(spin_matrix, temp_vec);
        multiply_matrix3x3(matrix, matrix, spin_matrix);
        center[3] = 1.0f;
        quad.colors[3] = g_quad_l23_color;
        quad.colors[2] = g_quad_l23_color;
        quad.colors[1] = g_quad_l23_color;
        quad.colors[0] = g_quad_l23_color;
        for (i = 0; i < 40; i++) {
            for (j = 0; j < 4; j++) {
                uv = g_spinning_quad_corner_pairs[i][j].b;
                FastVecScale(g_spinning_quad_scale, &quad.corners[j], g_spinning_quad_vertices[g_spinning_quad_corner_pairs[i][j].a]);
                quad.uv[j][0] = g_spinning_quad_uvs[uv][0];
                quad.uv[j][1] = g_spinning_quad_uvs[uv][1];
            }
            draw_world_quad(&quad, matrix, 0);
        }
    }
}
