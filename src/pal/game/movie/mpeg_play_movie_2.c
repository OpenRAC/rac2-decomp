#include "include_asm.h"
#include "names.h"
extern char *g_movie_player_state[] __attribute__((sda));
extern char *g_movie_buffer_pool[] __attribute__((sda));
extern char g_movie_play_message[];
extern void STUB_printf(void *, ...);
extern void BuildAspectBlitStrips(int, int);
extern int GetThreadId(void);
extern void ChangeThreadPriority(int, int);
extern int mpeg_start_player(void *, void *, int);
extern int read_mpeg(void *, void *, void *);

/* Plays a full-motion video: sets up the player, plays the stream until it ends or is skipped, then cleans up. Returns 1 if the player skipped it (PAL). */
int mpeg_play_movie_2_pal(void *stream_source, void *source_mode, char *pool, char *state, int mode, int volume)
{
    int result = 0;
    g_movie_buffer_pool[0] = pool;
    g_movie_player_state[0] = state;
    STUB_printf(g_movie_play_message, 0x38cac0);
    BuildAspectBlitStrips(volume, volume);
    ChangeThreadPriority(GetThreadId(), 1);
    if (mpeg_start_player(stream_source, source_mode, mode)) {
        result = read_mpeg(g_movie_player_state[0] + 0xd9048, g_movie_player_state[0], g_movie_player_state[0] + 0xd9040);
    }
    mpeg_shutdown_player();
    g_movie_buffer_pool[0] = 0;
    g_movie_player_state[0] = 0;
    return result;
}
