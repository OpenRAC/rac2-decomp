#include "common.h"
#include "game/audio.h"
#include "structs/disc_table.h"

/* Copies a block of bytes from one place to another. */
void mem_copy_bytes_2(void *dest, const void *src, int n)
{
    unsigned char *d = (unsigned char *)dest;
    const unsigned char *s = (const unsigned char *)src;
    int i = 0;

    if (n <= 0) {
        return;
    }

    do {
        d[i] = s[i];
        i++;
    } while (i < n);
}

extern int CdStartRead(int, int, void *, unsigned char *);

/* Sets up a load request with fixed settings and starts it. */
void load_start_request(int first, int second, void *third) {
    int enabled = 1;
    unsigned char mode[16];
    mode[0] = 32;
    mode[1] = enabled;
    mode[2] = 0;
    mode[3] = 0;
    CdStartRead(first, second, third, mode);
    snd_release_command_batches();
    snd_Pump();
    snd_CheckLoadInProgress(0);
}

extern void load_start_request(int, int, void *);
extern DiscTable g_disc_table;

/* Starts loading the default data set into the shared data area. */
void load_disc_table(void) {
    load_start_request(1001, 11, &g_disc_table);
}

/* Loads the three data parts for an entry and copies each into the shared data area. */
void load_level_disc_table(int index, void *buffer) {
    load_start_request(g_disc_table.levels[index].files.sector, 1, buffer);
    mem_copy_bytes_2(&g_disc_table.level_size, buffer, 0x60);
    load_start_request(g_disc_table.levels[index].sounds.sector, 3, buffer);
    mem_copy_bytes_2(&g_disc_table.level_sound_size, buffer, 0x1018);
    load_start_request(g_disc_table.levels[index].scenes.sector, 3, buffer);
    mem_copy_bytes_2(&g_disc_table.level_scene_size, buffer, 0x137C);
}
