#include "common.h"
#include "structs/music.h"

/* subtitle_request_voice_line_pal, the PAL copy of subtitle_request_voice_line: the same C, with the tests of g_current_game_mode and
 * g_game_time added before the stores. */
typedef struct { int active; char reserved04[0x20]; int key; int selection; char reserved2C[0x14]; int value40; int value44; } SelectorState;
typedef struct { unsigned short key; char reserved02[10]; } SelectorRow;
extern SelectorState g_voice_line_request;
extern SelectorRow g_subtitle_history[];
extern int g_current_game_mode __attribute__((sda));
extern int g_game_time __attribute__((sda));
/* Queues a voice line for the subtitle system if nothing is playing and the line is valid. */
int subtitle_request_voice_line_pal(int key, int selection)
{
    SelectorState *state = &g_voice_line_request;
    if (state->active == 0 && state->key == -1 && g_music_state.secondary.handle == 0 &&
        g_music_state.queued_secondary_track == -1 && g_subtitle_history[selection].key != 65535 &&
        g_current_game_mode != 6 && g_game_time >= 6) {
        state->key = key;
        state->selection = selection;
        state->value40 = 0;
        state->value44 = 0;
        return 1;
    }
    return 0;
}
