#include "common.h"
#include "globals/scene_playback_state.h"
#include "game/audio.h"
#include "game/math.h"
#include "structs/disc_table.h"

extern int load_start_disc_read(int value, char *target);
extern ScenePlaybackState g_scene_playback_state_l00;
extern DiscTable g_disc_table;

/* Reads a record count from a per-level data root, indexes a fixed 332-byte-stride table with it, and when the int after position index is greater than the one at position index calls two helpers with the entry value added to a per-level base; returns 1. */
int load_queue_level_data_chunk_pal(int index)
{
    int next_index = index + 1;
    ScenePlaybackState *context = &g_scene_playback_state_l00;
    DiscTable *disc = &g_disc_table;
    int *chunk_offsets = disc->level_scenes[0].chunks;
    int n = context->selected * 332;
    int dest_buffer = context->destination;
    int next_byte_offset = next_index * 4;
    int start_sector = *(int *)((char *)chunk_offsets + (n + index * 4));
    int end_sector = *(int *)((char *)chunk_offsets + (next_byte_offset + n));

    n = end_sector - start_sector;
    if (n > 0) {
        load_start_disc_read(dest_buffer, (char *)(start_sector + disc->level_scene_base));
        snd_pump_music_and_disc_read(0);
    }
    return 1;
}

typedef struct Table2 { char pad[52]; s32 slots[4]; } Table2;
extern Table2 g_load_slots;

/* Clears the whole chunk table and marks its slots as unused. */
void level_clear_chunk_table_pal(void)
{
    Table2 *table = &g_load_slots;
    int i;
    FastMemSet((unsigned int *)table, 0, 0x35840);
    *(short *)((char *)table + 0x14) = -1;
    for (i = 2; i >= 0; --i)
        table->slots[i] = -1;
}
