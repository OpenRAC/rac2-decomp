#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct DrawScrollingQuadMeshVars {
    /* 0x00 */ u8 pad_00[0x74];
    /* 0x74 */ f32 unk_74;
} DrawScrollingQuadMeshVars;

/* The level's copies of three boot routines: the texture word of a texture id, a vector
 * scaled into the packet, and the packet's submission. */
extern u64 GetEffectTextureDescriptor(s32 texture);
extern void FastVecScale(void *dst, void *src, f32 scale);
extern void draw_world_quad(void *packet, s32 a, s32 b);

/* The quad set's draw settings, all reached through $gp: the four selectors and the fixed
 * value of the packet's blend word, the texture id, the colour and the vertex scale. */
extern s32 g_help_effect_mode_a __attribute__((sda));
extern s32 g_help_effect_mode_b __attribute__((sda));
extern s32 g_help_effect_mode_c __attribute__((sda));
extern s32 g_help_effect_mode_d __attribute__((sda));
extern s32 g_help_effect_mode_e __attribute__((sda));
extern s32 g_help_effect_texture_id __attribute__((sda));
extern s32 g_help_effect_color __attribute__((sda));
extern f32 g_vec_scale_factor __attribute__((sda));

/* 36 vertices, 25 quads of four (vertex, uv, colour) index triples, the uv pairs and the
 * colours they name. */
extern f32 g_fx_vertex_table[][4];
extern s16 g_fx_index_table[];
extern f32 g_fx_uv_table[][2];
extern s32 g_fx_color_table[];

/* The quad packet func_00280B90 takes, followed by the entity's matrix. */
typedef struct {
    f32 positions[4][4];
    s32 colors[4];
    f32 uv[4][2];
    u64 zero, texture, tag, mode;
    f32 matrix[4][4];
} DrawPacket;

/* Draws a scrolling textured shape made of quads, such as flowing water or goo. */
/* Flattens the 36 vertices, scrolls the uv offset at state+0x74 and draws the 25 quads
 * through the entity's matrix. */
void DrawScrollingQuadMesh(Moby *moby) {
    DrawPacket packet;
    DrawScrollingQuadMeshVars *vars = moby->pvars;
    f32 *u_base, *v_base;
    s32 i, j;
    s32 *color_base;
    u64 mode;
    packet.texture = GetEffectTextureDescriptor(g_help_effect_texture_id);
    packet.tag = 0xFF9000000260ULL;
    mode = (u64)g_help_effect_mode_a | ((u64)g_help_effect_mode_b << 2);
    mode |= (u64)g_help_effect_mode_c << 4;
    mode |= (u64)g_help_effect_mode_d << 6;
    mode |= (u64)g_help_effect_mode_e << 32;
    packet.mode = mode;
    packet.zero = 0;
    qcopy(packet.matrix[0], moby->rot_rows);
    qcopy(packet.matrix[1], moby->rot_rows[1]);
    qcopy(packet.matrix[2], moby->rot_rows[2]);
    packet.matrix[3][0] = moby->position[0];
    packet.matrix[3][1] = moby->position[1];
    packet.matrix[3][2] = moby->position[2];
    packet.matrix[3][3] = 1;
    packet.colors[0] = packet.colors[1] = packet.colors[2] = packet.colors[3] = g_help_effect_color;
    vars->unk_74 -= 0.00045f;
    if (vars->unk_74 <= -8.0f) vars->unk_74 += 8.0f;
    u_base = &packet.uv[0][0];
    v_base = u_base + 1;
    for (i = 0; i < 36; i++) g_fx_vertex_table[i][2] = 0;
    i = 0;
    color_base = packet.colors;
    for (; i < 25; i++) {
        s32 *color_out = color_base;
        f32 *v_out = v_base;
        f32 *u_out = u_base;
        f32 *position_out = packet.positions[0];
        s32 offset = i * 24;
        s16 *indices = (s16 *)((u8 *)g_fx_index_table + offset);
        s16 *uv_indices = (s16 *)((u8 *)g_fx_index_table + (offset | 2));
        for (j = 3; j >= 0; j--) {
            s32 uv_index = *uv_indices;
            s32 color_index = indices[2];
            FastVecScale(position_out, g_fx_vertex_table[*indices], g_vec_scale_factor);
            *u_out = g_fx_uv_table[uv_index][0] + vars->unk_74;
            *v_out = g_fx_uv_table[uv_index][1];
            *color_out = g_fx_color_table[color_index];
            indices += 3;
            uv_indices += 3;
            position_out += 4;
            u_out += 2;
            v_out += 2;
            color_out++;
        }
        draw_world_quad(&packet, 0, 0);
    }
}
