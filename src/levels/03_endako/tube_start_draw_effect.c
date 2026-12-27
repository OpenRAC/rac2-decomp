#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/hero.h"
#include "vector_math.h"
#include "game/render.h"


extern u32 g_tube_pulse_colors[] __attribute__((sda));
extern u8   g_tube_quad_packet_flag __attribute__((sda));
extern f32  g_tube_quad_data[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ f32 fade;
    /* 0x1C */ u8 pad_1C[0x14];
    /* 0x30 */ f32 unk_30;
} TubeStartDrawEffectVars;

/* Builds the actor's effect object: the track the level keeps, the two vectors
   the aim is folded into, and the level's own tables. */
void tube_start_draw_effect(Moby *moby)
{
    u8 packet[0x1A0];
    s32 vars;
    s32 color;
    f32 fade;

    vars = (s32)moby->pvars;
    copy_matrix_rotation(packet + 0x150, moby->rot_rows);
    qcopy(packet + 0x180, moby->position);
    *(VecQuad *)(packet + 0x190) = 0;
    *(f32 *)(packet + 0x18C) = 1.0f;
    *(f32 *)(packet + 0x198) = 0.19634954f;
    euler_rotation_basis(packet + 0x120, packet + 0x190);
    color = PulseColor(g_tube_pulse_colors[0], g_tube_pulse_colors[1], ((TubeStartDrawEffectVars *)vars)->unk_30);
    fade = ((TubeStartDrawEffectVars *)vars)->fade;
    if (fade < 1.0f)
        color = FastTweenColor(color & 0xFFFFFF, color, fade);
    FillQuadPacket(packet, 5, color, &g_tube_quad_packet_flag, g_tube_quad_data, 1);
    FillQuadPacket(packet + 0x90, 5, color, &g_tube_quad_packet_flag, g_tube_quad_data + 0x10, 1);
    gfx_transform_and_draw_entries(packet, 2, packet + 0x120, 0x20, packet + 0x150);
}
