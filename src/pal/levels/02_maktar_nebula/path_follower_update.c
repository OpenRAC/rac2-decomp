#include "common.h"
#include "pvars/maktar_path_follower.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/pad.h"

extern void DeleteMoby(char *);
extern void path_init_bounds(char *);
extern int FloatToInt(float);
extern void moby_set_state(char *, int, int);
extern int path_is_hero_near_point(char *);
extern float path_update_progress(char *);
extern void path_update_hero_heading_pal(char *);
extern float ApproachValue(float *, float, float);
extern int g_frame_l02_counter __attribute__((sda));
extern PadState g_pad_state;

/* The actor's state machine (byte at +0x20): 0 prepares it, 1 waits for the target to come within
   range on its own frame of eight, 2 follows the pad until the state asks to restart. */
void path_l02_follower_update_pal(Moby *moby) {
    MaktarPathFollowerVars *state = moby->pvars;
    int alpha;

    switch (moby->state) {
    case 0:
        if (state->unk_000 == -1) {
            DeleteMoby(moby);
            return;
        }
        path_init_bounds(moby);
        *(VecQuad *)moby->position = *(VecQuad *)state->unk_020;
        alpha = FloatToInt(state->unk_020[3] * 1.5f);
        if (alpha >= 256)
            alpha = 255;
        moby->update_dist = alpha;
        moby_set_state(moby, 1, -1);
        return;
    case 1:
        if ((g_frame_l02_counter & 7) == (((int)moby >> 8) & 7)) {
            if (path_is_hero_near_point(moby)) {
                moby_set_state(moby, 2, -1);
                state->unk_034 = 0;
            }
        }
        return;
    case 2:
        state->unk_044 = path_update_progress(moby);
        path_update_hero_heading_pal(moby);
        if (0.2f < g_pad_state.analog[0] + g_pad_state.analog[1])
            ApproachValue(&state->unk_034, 0.0f, 0.40000004f);
        if (state->unk_004 + 1.0f < state->unk_044)
            moby_set_state(moby, 1, -1);
        return;
    }
}
