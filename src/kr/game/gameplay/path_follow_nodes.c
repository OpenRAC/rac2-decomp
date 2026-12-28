#include "common.h"
#include "structs/moby_blocks.h"
#include "structs/path.h"
#include "globals/request_queue.h"
#include "structs/gs_packet.h"
#include "structs/moby.h"
#include "structs/voice.h"
#include "structs/music.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/math.h"
#include "game/moby.h"
#include "structs/disc_table.h"
#include "globals/scene_playback_state.h"

typedef struct __attribute__((packed)) { u8 mode[4]; } CdMode;

extern unsigned int g_dma_packet_cursor __attribute__((sda));
extern char *g_fs_aa_buffer_table __attribute__((section(".sdata")));
extern RequestQueue g_request_queue;
extern void text_draw_pulsing_kr(void);
extern void DrawSubtitles_kr(void);
extern char g_dma_screen_packet[];
extern ScenePlaybackState g_scene_playback_state;
extern void iFlushCache(int);

/* Starts a DMA chain at packet: two ref tags sent through VIF DIRECT (9 quadwords from
   the screen context + 0xC0, 0x25 from g_dma_screen_packet), counts the frame at g_scene_playback_state + 0x34,
   lets one of two builders append, then ends the chain and hands it to iFlushCache.
   The cursor is an integer address, so each word stored through it may alias it and it
   is read again before every store. The movie callers also supply a mode word;
   this implementation does not consume it. */
void BuildFrameDmaChain_kr(void *chain, int unusedMode)
{
    g_dma_packet_cursor = (unsigned int)chain;
    *(unsigned int *)(g_dma_packet_cursor + 0x00) = DMA_REF(9);
    *(unsigned int *)(g_dma_packet_cursor + 0x04) = (unsigned int)(g_fs_aa_buffer_table + 0xC0) & 0x0FFFFFFF;
    *(unsigned int *)(g_dma_packet_cursor + 0x08) = 0;
    *(unsigned int *)(g_dma_packet_cursor + 0x0C) = VIF_DIRECT(9);
    *(unsigned int *)(g_dma_packet_cursor + 0x10) = DMA_REF(37);
    *(unsigned int *)(g_dma_packet_cursor + 0x14) = (unsigned int)g_dma_screen_packet;
    *(unsigned int *)(g_dma_packet_cursor + 0x18) = 0;
    *(unsigned int *)(g_dma_packet_cursor + 0x1C) = VIF_DIRECT(37);
    g_dma_packet_cursor += 0x20;
    g_scene_playback_state.frame++;
    if (*(int *)((u8 *)&g_request_queue))
        text_draw_pulsing_kr();
    else
        DrawSubtitles_kr();
    *(unsigned int *)(g_dma_packet_cursor + 0x00) = 0x70000000;
    *(unsigned int *)(g_dma_packet_cursor + 0x04) = 0;
    g_dma_packet_cursor += 0x10;
    iFlushCache(0);
}
