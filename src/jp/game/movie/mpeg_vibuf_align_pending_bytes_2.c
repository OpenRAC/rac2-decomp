#include "common.h"
#include "game/ui.h"
#include "structs/movie.h"
#include "game/movie.h"

extern int mpeg_dec_run_loop_jp(struct VideoDec *dec);

/* a % b as a helper: once inlined, its zero-divisor check is tested against $0 */
static inline int ring_mod(int a, int b) { return a % b; }

extern MovieState *g_movie_player_state[] __attribute__((sda));

/* Starts the video decoder: resets its buffer, runs the decode loop, and waits until it is told to stop. */
void mpeg_dec_start_jp(VideoDec *dec)
{
    MovieState *base;
    mpeg_vibuf_reset(&dec->input);
    mpeg_vobuf_reset(&g_movie_player_state[0]->output);
    mpeg_dec_run_loop_jp(dec);
    base = g_movie_player_state[0];
    while (base->output.count) {
        if (videoDecGetState(dec) == VIDEO_ABORT) break;
        base = g_movie_player_state[0];
    }
    mpeg_dec_swap_state(dec, VIDEO_DONE);
}
