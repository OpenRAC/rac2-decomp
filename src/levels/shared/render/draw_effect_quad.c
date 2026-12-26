#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct DrawEffectQuadVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 width_scale;
    /* 0x0C */ f32 unk_0C;
} DrawEffectQuadVars;

typedef unsigned long long U64;
typedef int TI128 __attribute__((mode(TI)));
typedef struct Vertex { float x, y, z, w; } Vertex;
typedef struct Packet { Vertex vertices[4]; int colors[4]; float uv[8]; U64 tag, texture, mode, state; } Packet;
/* The effect's tuning block: a member at its start is read as an absolute macro load. */
typedef struct Tuning {
    float rates[2];
    float speed[2];
    int alpha[2];
    int colors[2];
    float sizes[2];
    float spin[2];
    int texture;
    int blend[2];
    int pad;
    float uvs[8];
    float pad2[2];
    Vertex vertices[4];
    int fade[3];
} Tuning;
extern Tuning g_glow_effect_params[] __attribute__((sda));
extern float g_scratch_floats[];
extern float g_effect_scale_offset __attribute__((sda)), g_effect_depth_scale __attribute__((sda));
extern int g_effect_fade_color __attribute__((sda));
extern Vertex g_effect_quad_vertices[] SDATA(D_L02_001B0020);
extern float g_effect_quad_us[] SDATA(D_L02_001AFFF8);
extern float g_effect_quad_vs[] __attribute__((sda));
extern int g_effect_l02_texture_id __attribute__((sda)), g_effect_state_a __attribute__((sda)), g_effect_state_b __attribute__((sda));
extern void euler_to_matrix(void *, void *), FastVecScale(void *, void *, float), draw_world_quad(void *, void *, int);
extern int FastTweenColor(int, int, float);
extern U64 GetEffectTextureDescriptor(int);

/* Draws the effect's quad twice, scaled by the two timers and faded through three colours. */
void DrawEffectQuad(Moby *moby)
{
    Packet packet;
    float matrix[16] __attribute__((aligned(16)));
    float angles[4] __attribute__((aligned(16)));
    float spin[4] __attribute__((aligned(16)));
    DrawEffectQuadVars *vars;
    float width_scale, depth_scale, scale_boost;
    int color, i;
    float *uv_u, *uv_v;
    *(TI128 *)spin = 0;
    spin[2] = g_scratch_floats[0];
    vars = moby->pvars;
    *(TI128 *)angles = *(TI128 *)spin;
    euler_to_matrix(matrix, angles);
    width_scale = vars->width_scale;
    depth_scale = (1.0f - width_scale) * g_effect_scale_offset + 1.0f;
    scale_boost = g_effect_depth_scale * vars->unk_0C;
    width_scale += scale_boost;
    depth_scale += scale_boost;
    FastVecScale(matrix, matrix, width_scale);
    FastVecScale(matrix + 4, matrix + 4, width_scale);
    FastVecScale(matrix + 8, matrix + 8, depth_scale);
    qcopy(matrix + 12, moby->position);
    matrix[14] -= g_effect_depth_scale * vars->unk_0C * 0.5f;
    matrix[15] = 1.0f;
    if (vars->width_scale < 1.0f)
        color = FastTweenColor(g_effect_fade_color, g_glow_effect_params[0].fade[1], vars->width_scale);
    else
        color = FastTweenColor(g_glow_effect_params[0].fade[1], g_glow_effect_params[0].fade[2], vars->unk_0C);
    uv_u = packet.uv;
    uv_v = packet.uv + 1;
    for (i = 0; i < 4; i++) {
        packet.colors[i] = color;
        uv_u[i * 2] = g_effect_quad_us[i * 2];
        uv_v[i * 2] = g_effect_quad_vs[i * 2];
        qcopy(&packet.vertices[i], &g_effect_quad_vertices[i]);
    }
    packet.texture = GetEffectTextureDescriptor(g_effect_l02_texture_id);
    packet.mode = 0xFF9000000260ULL;
    packet.tag = 5;
    packet.state = ((U64)g_effect_state_a << 2) | ((U64)g_effect_state_b << 6) | 0x8000000000ULL;
    draw_world_quad(&packet, matrix, 1);
    draw_world_quad(&packet, matrix, 1);
}
