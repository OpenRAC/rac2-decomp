#include "common.h"
#include "structs/gs_packet.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "game/math.h"

extern int g_vram_cursor __attribute__((sda));
extern int g_vram_frame_base;
extern unsigned char *g_dma_packet_cursor __attribute__((nosda));
extern char g_level_render_pass_packet[];

extern void TieProc(void);
extern void gfx_run_level_render_step(void);
extern void allocate_tie_texture_vram(void);
extern void emit_tie_draw_packets(void);
extern void emit_tie_lod_morph_packets(void);

/* Starts the display list for the level, moves the resident chain cursor and
   appends the 0x20-byte packet at g_level_render_pass_packet. */
/* Draws one frame of the level: sets up the render state, runs each render pass in order, then adds the frame's final packet. */
void DrawTies(void)
{
    VU1_addGSregister(GS_REG_TEST, GS_TEST_ALPHA(128) | GS_FAIL_COLOUR_AND_ALPHA | GS_DEPTH_CLOSER);
    g_vram_cursor = g_vram_frame_base;
    FlushCache(0);
    TieProc();
    gfx_run_level_render_step();
    FlushCache(0);
    allocate_tie_texture_vram();
    emit_tie_draw_packets();
    emit_tie_lod_morph_packets();
    FastMemCopy(g_dma_packet_cursor, g_level_render_pass_packet, 0x20);
    g_dma_packet_cursor += 0x20;
}
