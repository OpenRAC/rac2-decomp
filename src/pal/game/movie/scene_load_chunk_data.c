#include "common.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "globals/scene_playback_state.h"
#include "structs/disc_table.h"

extern ScenePlaybackState g_scene_playback_state;
extern DiscTable g_disc_table;

/* Loads the data for one chunk of the current scene. */
int scene_load_chunk_data_pal(int index)
{
    DiscTable *table = &g_disc_table;
    int row = g_scene_playback_state.selected * sizeof(DiscScene);
    int destination = g_scene_playback_state.destination;
    int base = (int)table->scenes[0].chunks;
    int first = *(int *)((index << 2) + row + base);
    int count = *(int *)(((index + 1) << 2) + row + base) - first;
    if (count > 0) {
        load_start_disc_read(destination, first + table->scene_base, count);
        snd_pump_music_and_disc_read(0);
    }
    return 1;
}
