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
    int j = index + 1;
    ScenePlaybackState *d = &g_scene_playback_state_l00;
    DiscTable *disc = &g_disc_table;
    int *t = disc->level_scenes[0].chunks;
    int n = d->selected * 332;
    int hold = d->destination;
    int j4 = j * 4;
    int cur = *(int *)((char *)t + (n + index * 4));
    int next = *(int *)((char *)t + (j4 + n));

    n = next - cur;
    if (n > 0) {
        load_start_disc_read(hold, (char *)(cur + disc->level_scene_base));
        snd_pump_music_and_disc_read(0);
    }
    return 1;
}

typedef struct Table2 { char pad[52]; s32 slots[4]; } Table2;
extern Table2 Fee2b87d1_D_00152CD0;

/* Clears the whole chunk table and marks its slots as unused. */
void level_clear_chunk_table_pal(void)
{
    Table2 *table = &Fee2b87d1_D_00152CD0;
    int i;
    FastMemSet((unsigned int *)table, 0, 0x35840);
    *(short *)((char *)table + 0x14) = -1;
    for (i = 2; i >= 0; --i)
        table->slots[i] = -1;
}
