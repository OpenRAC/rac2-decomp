#include "common.h"
#include "game/audio.h"
#include "structs/disc_table.h"

extern int load_start_disc_read(int value, char *target);
extern int g_tutorial_probe_context[];
extern DiscTable g_disc_table;

/* Same body as load_queue_level_data_chunk: compares two words of a 332-byte-stride table and calls the
 * two helpers when the entry ahead is greater; returns 1. */
int cutscene_start_next_chunk_pal(int index)
{
    int j = index + 1;
    int *d = g_tutorial_probe_context;
    DiscTable *disc = &g_disc_table;
    int *t = disc->scenes[0].chunks;
    int n = d[12] * 332;
    int hold = d[28];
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
