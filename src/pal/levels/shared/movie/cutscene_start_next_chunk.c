#include "common.h"
#include "globals/scene_playback_state.h"
#include "game/audio.h"
#include "structs/disc_table.h"

extern int load_start_disc_read(int value, char *target);
extern ScenePlaybackState g_scene_playback_state_l00;
extern DiscTable g_disc_table;

/* Same body as load_queue_level_data_chunk: compares two words of a 332-byte-stride table and calls the
 * two helpers when the entry ahead is greater; returns 1. */
int cutscene_start_next_chunk_pal(int index)
{
    int j = index + 1;
    ScenePlaybackState *d = &g_scene_playback_state_l00;
    DiscTable *disc = &g_disc_table;
    int *t = disc->scenes[0].chunks;
    int n = d->selected * 332;
    int hold = d->destination;
    int j4 = j * 4;
    int cur = *(int *)((char *)t + (n + index * 4));
    int next = *(int *)((char *)t + (j4 + n));

    n = next - cur;
    if (n > 0) {
        load_start_disc_read(hold, (char *)(cur + disc->scene_base));
        snd_pump_music_and_disc_read(0);
    }
    return 1;
}
