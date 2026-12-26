#include "include_asm.h"
#include "common.h"
#include "structs/music.h"
extern MusicStreamState g_music_state;
extern void snd_update_music_system(void);
extern void snd_release_command_batches(void);
extern int snd_Pump(void);
extern void snd_hold_command_batches(void);
extern void spin_wait(s32);

/* Runs the music and disc read steps once, or repeatedly until the disc read is idle when asked. Returns the read state (PAL). */
s16 snd_pump_music_and_disc_read_pal(s32 wait_until_idle) {
    MusicStreamState *state;

    if (wait_until_idle != 0) {
        while (1) {
            snd_update_music_system();
            snd_release_command_batches();
            snd_Pump();
            snd_hold_command_batches();
            if (g_music_state.read_state == CD_READ_IDLE) {
                break;
            }
            spin_wait(10000);
            if (g_music_state.read_state == CD_READ_IDLE) {
                break;
            }
        }
    } else {
        snd_update_music_system();
        snd_release_command_batches();
        snd_Pump();
        snd_hold_command_batches();
    }
    state = &g_music_state;
    return state->read_state;
}
