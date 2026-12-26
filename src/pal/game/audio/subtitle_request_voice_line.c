#include "common.h"
#include "enums/game_mode.h"
#include "structs/music.h"
#include "structs/usage_stat.h"
#include "globals/voice_line_request.h"

extern VoiceLineRequest g_voice_line_request;
extern UsageStat g_subtitle_history[];
extern int g_current_game_mode __attribute__((sda));
extern int g_game_time __attribute__((sda));
/* Queues a voice line for the subtitle system if nothing is playing and the line is valid. */
int subtitle_request_voice_line_pal(int key, int selection)
{
    VoiceLineRequest *state = &g_voice_line_request;
    if (state->active == 0 && state->key == -1 && g_music_state.secondary.handle == 0 &&
        g_music_state.queued_secondary_track == -1 && g_subtitle_history[selection].count != 65535 &&
        g_current_game_mode != GAME_MODE_SPACE && g_game_time >= 6) {
        state->key = key;
        state->selection = selection;
        state->unk_040 = 0;
        state->unk_044 = 0;
        return 1;
    }
    return 0;
}
