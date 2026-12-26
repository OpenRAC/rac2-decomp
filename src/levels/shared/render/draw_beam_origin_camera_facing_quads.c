#include "common.h"
#include "vector_math.h"
#include "game/render.h"
/* The complete 64-byte corner table needs -G64 -Wa,-G64 for GP addressing.
 * Same packet and traversal as DrawTwoPassCameraQuad, with this effect's data.
 */
#include "structs/hero.h"
#include "structs/world_quad.h"
#include "structs/vector.h"
extern float g_quad_l00_corner_table[4][4] __attribute__((sda));
extern float g_quad_inner_corner_scale __attribute__((sda));
extern float g_quad_outer_corner_scale __attribute__((sda));
extern float g_quad_offset_length __attribute__((sda));
extern int g_quad_l00_color __attribute__((sda));
extern char g_lightning_beam_points[];
extern char g_camera_l00_position[];
typedef struct {
    Vec4 points[4];
    unsigned int colours[4];
    float params[8];
    u64 regs[4];
} DrawPacket83E0;
extern unsigned int g_lightning_spark_color __attribute__((sda));
extern int g_lightning_spark_active[] __attribute__((sda));
extern float g_lightning_spark_alphas[] __attribute__((sda));
extern float g_lightning_spark_sizes[] __attribute__((sda));
extern Vec4 g_lightning_spark_positions[] __attribute__((sda));
extern Vec4 g_lightning_spark_directions[] __attribute__((sda));
/* Two passes of a camera-facing quad placed from object + 0xD0 (scaled by g_quad_offset_length) and
   g_lightning_beam_points: first with colour g_quad_l00_color and corner scale g_quad_inner_corner_scale, then
   white with corner scale g_quad_outer_corner_scale. */
void DrawBeamOriginCameraFacingQuads(char *object)
{
    WorldQuad packet;
    float basis[4][4];
    float vertex[4], offset[4];
    int i;
    packet.tex0 = GetEffectTextureDescriptor(11);
    packet.alpha = 0x8000000048ULL;
    packet.tex1 = 0xFF9000000260ULL;
    packet.clamp = 0;
    packet.uv[0][0] = 0; packet.uv[0][1] = 0; packet.uv[1][0] = 0; packet.uv[1][1] = 1;
    packet.uv[2][0] = 1; packet.uv[2][1] = 0; packet.uv[3][0] = 1; packet.uv[3][1] = 1;
    packet.colors[0] = packet.colors[1] =
        packet.colors[2] = packet.colors[3] = g_quad_l00_color;
    vec_scale_to_length(offset, object + 0xD0, g_quad_offset_length);
    FastVecAdd(basis[3], g_lightning_beam_points, offset);
    FastVecSub(offset, g_camera_l00_position, basis[3]);
    vec_scale_to_length(basis[0], offset, 1.0f);
    FastVecCross(basis[1], basis[0], g_hero.gravity_dir);
    vec_scale_to_length(basis[1], basis[1], -1.0f);
    FastVecCross(basis[2], basis[1], basis[0]);
    for (i = 3; i >= 0; i--) {
        FastVecScale(vertex, g_quad_l00_corner_table[3 - i], g_quad_inner_corner_scale);
        transform_vector(packet.corners[3 - i], vertex, basis);
    }
    draw_world_quad(&packet, 0, 0);
    *(int *)((u8 *)&packet + 0x4C) = -1; *(int *)((u8 *)&packet + 0x48) = -1; *(int *)((u8 *)&packet + 0x44) = -1; *(int *)((u8 *)&packet + 0x40) = -1;
    for (i = 3; i >= 0; i--) {
        FastVecScale(vertex, g_quad_l00_corner_table[3 - i], g_quad_outer_corner_scale);
        transform_vector(packet.corners[3 - i], vertex, basis);
    }
    draw_world_quad(&packet, 0, 0);
}

/* Twin of DrawLightningArcSparks with this level code's data: a quad for each of the three active
   sparks of lightning_l00_beam_update's table, basis from the spark's direction g_lightning_spark_directions[i] and
   the up vector g_hero_state_block, placed at g_lightning_spark_positions[i], corners g_quad_l00_corner_table scaled by
   g_lightning_spark_sizes[i], alpha from g_lightning_spark_alphas[i] and colour g_lightning_spark_color. The spark tables
   are incomplete sda arrays, which gives retail's unsplit lui/addiu addresses. */
void DrawLightningArcSparks2(void)
{
    DrawPacket83E0 packet;
    Vec4 basis[4], vertex;
    Vec4 *corner;
    unsigned int color, c;
    int i, j;

    packet.regs[1] = GetEffectTextureDescriptor(8);
    packet.regs[3] = 0x8000000048ULL;
    packet.regs[2] = 0xFF9000000260ULL;
    color = g_lightning_spark_color & 0xFFFFFF;
    packet.regs[0] = 0;
    packet.params[0] = 0; packet.params[1] = 0; packet.params[2] = 0; packet.params[3] = 1;
    packet.params[4] = 1; packet.params[5] = 0; packet.params[6] = 1; packet.params[7] = 1;
    for (i = 0; i < 3; i++) {
        if (g_lightning_spark_active[i]) {
            c = color | (FloatToInt(g_lightning_spark_alphas[i]) << 24);
            packet.colours[0] = packet.colours[1] = packet.colours[2] = packet.colours[3] = c;
            qcopy(&basis[3], &g_lightning_spark_positions[i]);
            qcopy(basis, &g_lightning_spark_directions[i]);
            FastVecScale(&basis[2], g_hero.gravity_dir, -1.0f);
            FastVecCross(&basis[1], basis, &basis[2]);
            vec_scale_to_length(&basis[1], &basis[1], 1.0f);
            FastVecCross(&basis[2], &basis[1], basis);
            corner = (Vec4 *)g_quad_l00_corner_table;
            for (j = 3; j >= 0; corner++, j--) {
                FastVecScale(&vertex, corner, g_lightning_spark_sizes[i]);
                transform_vector(&packet.points[3 - j], &vertex, basis);
            }
            draw_world_quad(&packet, 0, 0);
        }
    }
}
