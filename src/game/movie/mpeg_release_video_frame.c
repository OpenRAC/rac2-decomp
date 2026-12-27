#include "common.h"
#include "structs/movie.h"
#include "game/movie.h"
extern volatile int g_mpeg_video_frame_state __attribute__((sda));
extern MovieState *g_movie_player_state[] __attribute__((sda));

/* Releases the last movie video frame and syncs. */
int mpeg_release_video_frame(void)
{
    if (g_mpeg_video_frame_state != 0) {
        voBufDecCount(&g_movie_player_state[0]->output);
        g_mpeg_video_frame_state = 0;
    }
    CpuSync();
    CpuEnableInt();
    return 0;
}
