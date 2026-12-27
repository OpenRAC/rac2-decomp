#include "common.h"
#include "pvars/maktar_nebula_swing_platform.h"
#include "structs/cuboid.h"
#include "units.h"
#include "structs/world_quad.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/gameplay.h"
/* gfx_draw_energy_sheet is a unit of its own: it needs the quadword-copy profile with its barrier,
   -mno-split-addresses for the unsplit lui+lw and la pairs, and -g, which places the nops around
   the div.s (config/cflags.txt).

   g_energy_sheet_colors is one table of four colors and g_energy_sheet_uv_table one table of U,V pairs. Retail's
   assembler used $gp only at offset 0, so sym+N came out as lui+lw or lui+addiu; ours would use
   $gp for sym+N too, hence the second names g_energy_sheet_tints and g_energy_sheet_uv_second.

   `tint` is a real pseudo: it is not allocated, and reload substitutes the symbol at each use, so
   it leaves no code of its own. The compiler still hoists its set into the loop preheader, where
   it separates the U-destination copy from the V-source set. That live length is what gives the
   V source $s7 and the U destination $fp. Direct loads do not: they also move the lui+lw. */
#include "structs/moby.h"
#include "structs/vector.h"

extern int g_energy_sheet_textures[2] __attribute__((sda));
extern float g_energy_sheet_uv_table[][2] SDATA(D_L02_001B0D68);
extern float g_energy_sheet_uv_second[][2] __attribute__((sda));
extern unsigned int g_energy_sheet_colors __attribute__((sda));
extern unsigned int g_energy_sheet_tints[] __attribute__((sda));
extern Cuboid *g_cuboids_l02;

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ u8 pad_08[0x88];
    /* 0x90 */ f32 unk_90;
    /* 0x94 */ f32 unk_94;
} GfxDrawEnergySheetVertex;

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ u8 pad_08[0x8C];
    /* 0x94 */ f32 unk_94;
} GfxDrawEnergySheetSliceVertex;

/* Draws a glowing energy sheet made of thin slices, with its colors blending
   between two tints. */
void gfx_draw_energy_sheet(Moby *actor) {
    WorldQuad packet[2];
    typedef struct { float weights[2]; } BlendWeights;
    BlendWeights blend;
    BlendWeights calculated __attribute__((aligned(16)));
    float normal[4] __attribute__((aligned(16)));
    float matrix[16] __attribute__((aligned(16)));
    MaktarNebulaSwingPlatformVars *state = actor->pvars;
    int i, slice, count;
    float step;
    unsigned int *tint;
    unsigned int mask;
    char *vertex;
    float (*uv)[2] = packet[0].uv;
    {
        int layer;
        for (layer = 0; layer < 2; layer++) gfx_init_quad_packet_state(packet + layer, g_energy_sheet_textures[layer], 0, 0x80);
    }
    calculated.weights[0] = FastSin(state->beam_angle) * 0.5f + 0.5f;
    calculated.weights[1] = FastSin(FastAddRotations(state->beam_angle, PI)) * 0.5f + 0.5f;
    blend = calculated;
    count = FloatToInt(FastVecLength(g_cuboids_l02[state->unk_08].axes[1]));
    *(VecQuad *)normal = 0;
    normal[3] = 1.0f;
    step = 2.0f / (float)count;
    mask = 0x00FFFFFF;
    for (i = 0, vertex = (char *)&packet; i < 4; vertex += 16, i++) {
        uv[i][0] = g_energy_sheet_uv_table[i][0];
        packet[0].uv[i][1] = g_energy_sheet_uv_second[i][0];
        packet[1].uv[i][0] = g_energy_sheet_uv_table[i+4][0] + state->beam_scroll;
        packet[1].uv[i][1] = g_energy_sheet_uv_second[i+4][0];
        tint = g_energy_sheet_tints;
        packet[0].colors[i] = FastTweenColor(g_energy_sheet_colors, tint[0], blend.weights[0]);
        packet[1].colors[i] = FastTweenColor(tint[1], tint[2], blend.weights[1]);
        if (state->beam_fade < 1.0f) {
            packet[0].colors[i] = FastTweenColor(packet[0].colors[i] & mask, packet[0].colors[i], state->beam_fade);
            packet[1].colors[i] = FastTweenColor(packet[1].colors[i] & mask, packet[1].colors[i], state->beam_fade);
        }
        qcopy(vertex, normal);
        if (i >= 2) *(float *)vertex = -1.0f; else *(float *)vertex = 1.0f;
        ((GfxDrawEnergySheetVertex *)vertex)->unk_04 = (i & 1) ? -1.0f : step + -1.0f;
        qcopy(packet[1].corners[i], normal);
        if (i >= 2) ((GfxDrawEnergySheetVertex *)vertex)->unk_90 = -1.0f; else ((GfxDrawEnergySheetVertex *)vertex)->unk_90 = 1.0f;
        ((GfxDrawEnergySheetVertex *)vertex)->unk_94 = (i & 1) ? -1.0f : step + -1.0f;
    }
    copy_matrix_rotation(matrix, &g_cuboids_l02[state->unk_08]);
    qcopy(matrix + 12, g_cuboids_l02[state->unk_08].position);
    for (slice = 0; slice < count; slice++) {
        draw_world_quad(packet, matrix, 0);
        draw_world_quad(packet + 1, matrix, 0);
        {
        int j;
        char *sliceVertex = (char *)&packet;
        for (j = 0; j < 4; j++, sliceVertex += 16) {
            ((GfxDrawEnergySheetSliceVertex *)sliceVertex)->unk_04 += step;
            ((GfxDrawEnergySheetSliceVertex *)sliceVertex)->unk_94 += step;
        }
        }
    }
}
