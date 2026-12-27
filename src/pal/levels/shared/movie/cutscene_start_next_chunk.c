#include "common.h"
#include "globals/scene_playback_state.h"
#include "game/audio.h"
#include "structs/disc_table.h"

extern int load_start_disc_read(int value, char *target);
extern ScenePlaybackState g_scene_playback_state_l00;
extern DiscTable g_disc_table;

int cutscene_start_next_chunk_pal(int index)
{
    int next_index = index + 1;
    ScenePlaybackState *sequence = &g_scene_playback_state_l00;
    DiscTable *base = &g_disc_table;
    int *table = base->scenes[0].chunks;
    int row_offset = sequence->selected * 332;
    int hold = sequence->destination;
    int next_offset = next_index * 4;
    int current = *(int *)((char *)table + (row_offset + index * 4));
    int following = *(int *)((char *)table + (next_offset + row_offset));

    row_offset = following - current;
    if (row_offset > 0) {
        load_start_disc_read(hold, (char *)(current + base->scene_base));
        snd_pump_music_and_disc_read(0);
    }
    return 1;
}
