#include "common.h"

extern int g_scene_playback_state[];
extern int g_disc_table[];

/* Reads the part of the current chunk between this entry and the next one from the disc, when it is not empty. Always returns 1. */
int load_chunk_part_from_disc_pal(int index)
{
    int nextIndex = index + 1;
    int *state = g_scene_playback_state;
    int *toc = g_disc_table;
    int *offsetTable = (int *)((char *)toc + 0x6348);
    int size = state[12] * 332;
    int buffer = state[28];
    int nextOffset = nextIndex * 4;
    int startOffset = *(int *)((char *)offsetTable + (size + index * 4));
    int endOffset = *(int *)((char *)offsetTable + (nextOffset + size));

    size = endOffset - startOffset;
    if (size > 0) {
        load_start_disc_read(buffer, (char *)(startOffset + toc[6341]));
        snd_pump_music_and_disc_read(0);
    }
    return 1;
}
