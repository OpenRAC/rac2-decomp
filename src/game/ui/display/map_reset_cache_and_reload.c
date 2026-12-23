#include "names.h"
/* Map cache reset: calls the boot-only stub func_00298170, which is defined
 * in 00294BC8.c, so this level-placed body lives in a unit of its own. */
extern unsigned char g_map_overlay_flag __attribute__((section(".sdata")));
extern int g_current_map_index_small __attribute__((sda));
extern int g_map_overlay_state[];

extern void map_empty_stub(void);
extern int g_pause_menu_state[];
extern void map_layout_markers(int, int);
extern int load_read_disc_with_pause(void *, int, int);
extern short snd_pump_music_and_disc_read(int);
extern int gfx_send_buffer_slot_records(int, int, int, int);
extern int gfx_upload_records_to_buffer_slot(int, int, int, int, int);
extern int snd_play_from_global_bank(int, unsigned int, void *);

/* resets the map's cache slots and reloads the current level's entry */
typedef struct { int sector, size; } MapFile;
typedef struct {
    char pad0[0x36C];
    int base;           /* 0x36C */
    char pad370[0x14F0 - 0x370];
    MapFile files0[28]; /* 0x14F0 */
    MapFile files1[28]; /* 0x15D0 */
} MapToc;
extern MapToc g_copy_setup_data;

/* Resets the five-slot map picture cache, giving slots 1 and 2 buffers in the pause menu's
   memory, then puts the current map's picture back into its buffer slot: read from disc when the
   second picture variant is wanted and not yet loaded, otherwise uploaded from the cache buffer.
   Turns the map display off when no buffer slot was allocated, and plays a sound. */
void map_reset_cache_and_reload(void)
{
    int *pause_state;
    int first_block, second_block, picture_buffer;
    int record_count;
    int *map_state;

    map_empty_stub();
    map_layout_markers(g_map_overlay_state[0x230 / 4], 1);
    pause_state = g_pause_menu_state;
    first_block = pause_state[0x10C / 4];
    second_block = pause_state[0x110 / 4];
    g_map_overlay_state[0x248 / 4] = first_block;
    picture_buffer = first_block + 0x9A800;
    g_map_overlay_state[0x288 / 4] = 0;
    g_map_overlay_state[0x28C / 4] = picture_buffer;
    pause_state[0x10C / 4] = picture_buffer + 0x48000;
    g_map_overlay_state[0x290 / 4] = second_block;
    pause_state[0x110 / 4] = second_block + 0x48000;
    g_map_overlay_state[0x294 / 4] = 0;
    g_map_overlay_state[0x298 / 4] = 0;
    g_map_overlay_state[0x29C / 4] = -1;
    g_map_overlay_state[0x2A0 / 4] = -1;
    g_map_overlay_state[0x2A4 / 4] = -1;
    g_map_overlay_state[0x2A8 / 4] = -1;
    g_map_overlay_state[0x2AC / 4] = -1;
    g_map_overlay_state[0x2B0 / 4] = -1;
    if (g_map_overlay_state[0x238 / 4] == -1) goto empty;
    if (g_map_overlay_state[0x23C / 4] == 0 && g_map_overlay_flag != 0) {
        MapToc *toc = &g_copy_setup_data;
        int size = toc->files1[g_map_overlay_state[0x230 / 4]].size;
        record_count = size << 7;
        load_read_disc_with_pause((void *)picture_buffer, toc->files1[g_map_overlay_state[0x230 / 4]].sector + toc->base, size);
        snd_pump_music_and_disc_read(1);
        g_map_overlay_state[0x23C / 4] = 1;
        g_map_overlay_state[0x240 / 4] = record_count;
        gfx_send_buffer_slot_records(g_map_overlay_state[0x28C / 4], g_map_overlay_state[0x238 / 4], 0, record_count);
        g_map_overlay_state[0x234 / 4] = -2;
        g_map_overlay_state[0x24 / 4] = 1;
        g_map_overlay_state[0x2A0 / 4] = g_current_map_index_small + 0x100;
    } else {
        int size;
        map_state = g_map_overlay_state;
        if (map_state[0x238 / 4] == -1) goto empty;
        size = map_state[0x240 / 4];
        map_state[0x2B8 / 4] = size;
        gfx_upload_records_to_buffer_slot(map_state[0x28C / 4], map_state[0x238 / 4], 0, size, 0);
        map_state[0x24 / 4] = 1;
        map_state[0x2A0 / 4] = g_current_map_index_small + (g_map_overlay_flag ? 0x100 : 0);
        map_state[0x234 / 4] = -2;
    }
    goto done;
empty:
    g_map_overlay_state[0x24 / 4] = 0;
done:
    snd_play_from_global_bank(0x11, 0, 0);
}
