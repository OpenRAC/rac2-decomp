#include "common.h"
#include "structs/level_chunks.h"
#include "structs/draw.h"
#include "enums/game_mode.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/render.h"
#include "structs/disc_table.h"

extern void level_update_object_visibility();
extern void ReloadSoundBank();
extern void level_reset_tfrag_occlusion();
extern void level_relocate_header_blocks();
extern void initialize_tfrag_render_data();
extern int fast_decompress_pal();
extern int load_read_disc_with_pause_pal(char *, int, int);
extern void level_flush_table_entry_offsets();
extern void gfx_configure_screen_effect();
extern LevelChunks g_level_chunks_l00;
extern int g_packet_buffer_table_l00[];
extern int g_packet_buffer_index_l00 __attribute__((section(".sdata")));
extern int g_tfrag_count __attribute__((section(".sdata")));
extern DiscTable g_disc_table;
extern int g_dma_packet_cursor_l00 __attribute__((section(".sdata")));
extern unsigned char *g_tfrag_render_data __attribute__((section(".sdata")));

/* Loads a scene chunk, initializes its geometry and batches tfrag lighting. */
void load_scene_chunk_pal(int index, int argument)
{
    LevelChunks *chunks = &g_level_chunks_l00;
    int *block, *first, *second;
    int i;
    if (chunks->current == index)
        return;
    gfx_configure_screen_effect(0, 0, 0, 0, 0);
    snd_clear_all_voices();
    snd_wait_for_music_idle();
    VU1_syncChain(CHAIN_END);
    chunks->current = index;
    block = (int *)g_packet_buffer_table_l00[0];
    g_dma_packet_cursor_l00 = g_packet_buffer_table_l00[g_packet_buffer_index_l00];
    level_flush_table_entry_offsets();
    load_read_disc_with_pause_pal((char *)block, g_disc_table.level_chunks[index].sector + g_disc_table.level_base, g_disc_table.level_chunks[index].size);
    first = (int *)((char *)block + block[0]);
    second = (int *)((char *)block + block[1]);
    FlushCache(0);
    fast_decompress_pal(first, chunks->tfrags);
    fast_decompress_pal(second, chunks->collision);
    FlushCache(0);
    initialize_tfrag_render_data(chunks->tfrags, chunks->tfrag_textures);
    level_relocate_header_blocks(chunks->collision);
    {
        int count = g_tfrag_count;
        if (count > 0) {
            unsigned short *p = (unsigned short *)(g_tfrag_render_data + 0x36);
            do {
                *p = 0xffff;
                p += 32;
            } while (--count);
        }
    }
    i = 0;
    while (i < g_tfrag_count) {
        unsigned short *p = (unsigned short *)0x70003000;
        int n = 0;
        while (n < 1023 && i < g_tfrag_count) {
            *p++ = i;
            n++;
            i++;
        }
        *p = 0xffff;
        LightTfrags((void *)0x70003000);
    }
    gfx_reset_record_list();
    level_reset_tfrag_occlusion();
    ReloadSoundBank(index);
    level_update_object_visibility(index);
    snd_start_music_stream_no_loop(argument, 1, 1024);
    if (game_mode_is_requested(GAME_MODE_CUTSCENE))
        music_Pause(0);
}
