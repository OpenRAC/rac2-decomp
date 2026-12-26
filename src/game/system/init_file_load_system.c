#include "common.h"
#include "structs/music.h"

extern MusicStreamState g_music_state;
extern void snd_run_setup_sequence(void);
extern void load_register_disc_read_callback(void);
extern void STUB_printf(void *);
extern char g_str_sound_message[];

/* Resident file-load state and three streaming channel records. */

/* Sets the music and file-load state to its starting values and registers the load callbacks. */
void InitFileLoadSystem(void)
{
    MusicStreamState *s;
    int mode;
    STUB_printf(g_str_sound_message);
    s = &g_music_state;
    mode = -1;
    s->requested_track = mode;
    *(u8 *)&s->unk_40 = 0x20;
    *(u8 *)((u8 *)s + 0x41) = 0;
    *(u8 *)((u8 *)s + 0x42) = 0;
    *(u8 *)((u8 *)s + 0x43) = 0;
    s->primary.handle = 0;
    s->primary.state = STREAM_NONE;
    s->secondary.handle = 0;
    s->secondary.state = STREAM_NONE;
    s->transition.handle = 0;
    s->transition.state = STREAM_NONE;
    s->queued_secondary_track = mode;
    snd_run_setup_sequence();
    load_register_disc_read_callback();
}
