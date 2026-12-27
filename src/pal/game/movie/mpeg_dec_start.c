#include "common.h"
#include "structs/movie.h"
#include "game/movie.h"

extern MovieState *g_movie_player_state[] __attribute__((sda));
/* Starts the video decoder: resets its buffers, runs the decode loop, and waits until it is told to stop (PAL). */
void mpeg_dec_start_pal(unsigned char *object)
{
    MovieState *base;
    mpeg_vibuf_reset(object + 0x48);
    mpeg_vobuf_reset(&g_movie_player_state[0]->output);
    mpeg_dec_run_loop(object);
    base = g_movie_player_state[0];
    while (base->output.count) {
        if (videoDecGetState(object) == 1) break;
        base = g_movie_player_state[0];
    }
    mpeg_dec_swap_state(object, 3);
}
