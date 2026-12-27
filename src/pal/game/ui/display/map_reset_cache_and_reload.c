#include "common.h"
#include "structs/map_overlay.h"
#include "structs/menu.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/render.h"
#include "structs/disc_table.h"
#include "game/ui.h"
#include "game/moby.h"

/* map_reset_cache_and_reload_pal, the PAL copy of map_reset_cache_and_reload: the same C, where rename load_read_disc_with_pause becomes load_read_disc_with_pause_pal; rename snd_pump_music_and_disc_read becomes snd_pump_music_and_disc_read_pal. */
/* Map cache reset: calls the boot-only stub map_empty_stub, which is defined
 * in load_start_disc_entry_by_id.c, so this level-placed body lives in a unit of its own. */
extern unsigned char g_map_overlay_flag __attribute__((section(".sdata")));
extern int g_current_map_index_small __attribute__((sda));
extern MapOverlay g_map_overlay_state;

extern MenuSystem g_menu_system;
extern int load_read_disc_with_pause_pal(void *, int, int);
extern short snd_pump_music_and_disc_read_pal(int);

extern DiscTable g_disc_table;

/* Resets the map cache and reloads the map data from the disc. */
void map_reset_cache_and_reload_pal(void)
{
    int first_block, second_block, picture_buffer;
    int record_count;
    MapOverlay *map_state;

    map_empty_stub();
    map_layout_markers(g_map_overlay_state.level, 1);
    first_block = g_menu_system.free_memory;
    second_block = g_menu_system.free_memory_2;
    g_map_overlay_state.unpacked = first_block;
    picture_buffer = first_block + 0x9A800;
    g_map_overlay_state.pictures[0] = 0;
    g_map_overlay_state.pictures[1] = picture_buffer;
    g_menu_system.free_memory = picture_buffer + 0x48000;
    g_map_overlay_state.pictures[2] = second_block;
    g_menu_system.free_memory_2 = second_block + 0x48000;
    g_map_overlay_state.pictures[3] = 0;
    g_map_overlay_state.pictures[4] = 0;
    g_map_overlay_state.picture_ids[0] = -1;
    g_map_overlay_state.picture_ids[1] = -1;
    g_map_overlay_state.picture_ids[2] = -1;
    g_map_overlay_state.picture_ids[3] = -1;
    g_map_overlay_state.picture_ids[4] = -1;
    g_map_overlay_state.reading = -1;
    if (g_map_overlay_state.own_picture == -1) goto empty;
    if (g_map_overlay_state.own_is_full == 0 && g_map_overlay_flag != 0) {
        int size = g_disc_table.full_maps[g_map_overlay_state.level].size;
        record_count = size << 7;
        load_read_disc_with_pause_pal((void *)picture_buffer, g_disc_table.full_maps[g_map_overlay_state.level].sector + g_disc_table.menu_base, size);
        snd_pump_music_and_disc_read_pal(1);
        g_map_overlay_state.own_is_full = 1;
        g_map_overlay_state.own_size = record_count;
        gfx_send_buffer_slot_records(g_map_overlay_state.pictures[1], g_map_overlay_state.own_picture, 0, record_count);
        g_map_overlay_state.loaded_level = -2;
        g_map_overlay_state.enabled = 1;
        g_map_overlay_state.picture_ids[1] = g_current_map_index_small + 0x100;
    } else {
        int size;
        map_state = &g_map_overlay_state;
        if (map_state->own_picture == -1) goto empty;
        size = map_state->own_size;
        map_state->picture_sizes[1] = size;
        gfx_upload_records_to_buffer_slot(map_state->pictures[1], map_state->own_picture, 0, size, 0);
        map_state->enabled = 1;
        map_state->picture_ids[1] = g_current_map_index_small + (g_map_overlay_flag ? 0x100 : 0);
        map_state->loaded_level = -2;
    }
    goto done;
empty:
    g_map_overlay_state.enabled = 0;
done:
    snd_play_from_global_bank(0x11, 0, 0);
}
