#include "common.h"
#include "structs/movie.h"
#include "game/movie.h"
#include "game/ui.h"

/* These four resident thunks need the -mno-split-addresses profile to come out exact:
 * without it this cc1 schedules the constant's `lui` between retail's `lui $v0,%hi` /
 * `lw $v0,%lo($v0)` pair and loads into $v1. The flag cannot cover the whole source unit
 * (load_forward_resident_address in vibration_screen_update_l00.c only matches with the default profile), so they
 * live here, in a unit of their own. */

extern MovieState *g_movie_player_state_l00[];

/* Tells if the movie player has enough sound to start. */
int level_is_movie_audio_primed(void)
{
    return mpeg_is_audio_primed(&g_movie_player_state_l00[0]->audio);
}

/* The release twin of level_is_movie_audio_primed. */
void load_call_resident_release(void)
{
    mpeg_update_audio_if_active(&g_movie_player_state_l00[0]->audio);
}

/* The same thunk with the first sub-object's lookup helper and a constant of 0xD9090. */
int load_call_first_lookup(void)
{
    mpeg_save_ipu_dma_state(&g_movie_player_state_l00[0]->video.input);
    return 1;
}

/* The twin of load_call_first_lookup with the second sub-object's lookup helper. */
int load_call_second_lookup(void)
{
    mpeg_restore_ipu_dma_state(&g_movie_player_state_l00[0]->video.input);
    return 1;
}
