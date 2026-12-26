#include "common.h"
#include "structs/music.h"

extern void snd_run_setup_sequence(void);
extern void load_register_disc_read_callback(void);
extern void STUB_printf(void *);
extern char g_str_sound_message[];

/* Resident file-load state and three streaming channel records. */

/* Sets the music and file-load state to its starting values and registers the load callbacks. */
void InitFileLoadSystem(void)
{
    int mode;
    STUB_printf(g_str_sound_message);
    mode = -1;
    g_music_state.requested_track = mode;
    *(u8 *)&g_music_state.unk_40 = 0x20;
    *(u8 *)((u8 *)&g_music_state + 0x41) = 0;
    *(u8 *)((u8 *)&g_music_state + 0x42) = 0;
    *(u8 *)((u8 *)&g_music_state + 0x43) = 0;
    g_music_state.primary.handle = 0;
    g_music_state.primary.state = STREAM_NONE;
    g_music_state.secondary.handle = 0;
    g_music_state.secondary.state = STREAM_NONE;
    g_music_state.transition.handle = 0;
    g_music_state.transition.state = STREAM_NONE;
    g_music_state.queued_secondary_track = mode;
    snd_run_setup_sequence();
    load_register_disc_read_callback();
}
