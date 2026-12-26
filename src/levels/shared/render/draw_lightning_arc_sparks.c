#include "common.h"
#include "vector_math.h"
#include "game/render.h"
/* DrawLightningArcSparks needs -G64 -Wa,-G64: its 64-byte corner table g_beam_l00_corner_table is reached
   through $gp. Same packet layout as DrawTwoPassCameraQuad and gfx_l00_draw_billboard_flare. The packet's GS
   registers are set in RAC1's order (texture, flags, mode, primitive); the record is reached by
   pointer arithmetic (product + base, as retail adds them) and the colour is masked in the
   loop, where loop.c hoists the mask into the preheader as retail does. */
#include "structs/weapon_row.h"
#include "structs/hero.h"
#include "structs/vector.h"

typedef struct {
    Vec4 points[4];
    unsigned int colours[4];
    float params[8];
    u64 regs[4];
} DrawPacket79C8;


extern unsigned char g_weapon_active_index __attribute__((nosda));
extern unsigned int g_sheepinator_beam_color_active __attribute__((sda));
extern unsigned int g_sheepinator_beam_color_idle __attribute__((sda));
extern int g_sheepinator_spark_active[] __attribute__((sda));
extern float g_sheepinator_spark_alphas[] __attribute__((sda));
extern float g_sheepinator_spark_sizes[] __attribute__((sda));
extern Vec4 g_sheepinator_spark_positions[] __attribute__((sda));
extern Vec4 g_sheepinator_spark_directions[] __attribute__((sda));
extern Vec4 g_beam_l00_corner_table[4] __attribute__((sda));

/* Draws a quad for each of the three active sparks of sheepinator_update_beam_shape's table: basis from
   the spark's direction g_sheepinator_spark_directions[i] and the up vector g_hero_state_block, placed at
   g_sheepinator_spark_positions[i], corners g_beam_l00_corner_table scaled by g_sheepinator_spark_sizes[i], alpha from
   g_sheepinator_spark_alphas[i] and colour g_sheepinator_beam_color_active or g_sheepinator_beam_color_idle by the current record's
   active byte. */
/* Draws the three bright sparks that run along the Sheepinator beam. */
void DrawLightningArcSparks(void)
{
    DrawPacket79C8 packet;
    Vec4 basis[4], vertex;
    Vec4 *corner;
    unsigned int color, c;
    int i, j;

    packet.regs[1] = GetEffectTextureDescriptor(8);
    packet.regs[3] = 0x8000000048ULL;
    packet.regs[2] = 0xFF9000000260ULL;
    packet.regs[0] = 0;
    packet.params[0] = 0; packet.params[1] = 0; packet.params[2] = 0; packet.params[3] = 1;
    packet.params[4] = 1; packet.params[5] = 0; packet.params[6] = 1; packet.params[7] = 1;
    color = g_weapon_l00_table[g_weapon_active_index].level ? g_sheepinator_beam_color_active : g_sheepinator_beam_color_idle;
    for (i = 0; i < 3; i++) {
        if (g_sheepinator_spark_active[i]) {
            c = (color & 0xFFFFFF) | (FloatToInt(g_sheepinator_spark_alphas[i]) << 24);
            packet.colours[0] = packet.colours[1] = packet.colours[2] = packet.colours[3] = c;
            qcopy(&basis[3], &g_sheepinator_spark_positions[i]);
            qcopy(basis, &g_sheepinator_spark_directions[i]);
            FastVecScale(&basis[2], ((Vec4 *)g_hero.gravity_dir), -1.0f);
            FastVecCross(&basis[1], basis, &basis[2]);
            vec_scale_to_length(&basis[1], &basis[1], 1.0f);
            FastVecCross(&basis[2], &basis[1], basis);
            corner = g_beam_l00_corner_table;
            for (j = 3; j >= 0; corner++, j--) {
                FastVecScale(&vertex, corner, g_sheepinator_spark_sizes[i]);
                transform_vector(&packet.points[3 - j], &vertex, basis);
            }
            draw_world_quad(&packet, 0, 0);
        }
    }
}
