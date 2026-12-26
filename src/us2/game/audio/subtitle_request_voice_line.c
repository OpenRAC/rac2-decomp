#include "common.h"
#include "structs/music.h"

/* func_US2_00289840, the USA v2.00 copy of func_00288E18: the same C, plus two tests of the
 * game state and the frame counter before the selection is taken. */
typedef struct { int active; char reserved04[0x20]; int key; int selection; char reserved2C[0x14]; int value40; int value44; } SelectorState;
typedef struct { unsigned short key; char reserved02[10]; } SelectorRow;
extern SelectorState g_voice_line_request;
extern MusicStreamState g_music_state;
extern SelectorRow g_subtitle_history[];
extern int g_current_game_mode __attribute__((sda));
extern int g_game_time __attribute__((sda));
int subtitle_request_voice_line_us2(int key, int selection)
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
