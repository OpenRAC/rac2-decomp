#include "common.h"
#include "game/gameplay.h"

extern short snd_pump_music_and_disc_read_pal(int);

/* Calls one callee with the argument 1, then a second callee with (first, second, third argument) keeping its result, calls the first callee again with 1, and returns the kept result. */
int load_read_disc_with_pause_pal(char *dest, int sector, int sector_count)
{
    int result;

    snd_pump_music_and_disc_read_pal(1);
    result = load_start_disc_read(dest, sector, sector_count);
    snd_pump_music_and_disc_read_pal(1);
    return result;
}
