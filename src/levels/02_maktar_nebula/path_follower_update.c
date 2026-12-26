#include "common.h"
#include "pvars/maktar_path_follower.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/pad.h"

/* func_L02_003EE938 is a unit of its own: it needs the opt-in quadword-copy profile and its
   scheduling barrier (-frac2-qcopy -frac2-qcopy-barrier, config/cflags.txt), which give retail's grouped `lq`/`sq`
   with register addresses and keep the instructions around the copy on their own side of it. */

extern void DeleteMoby(char *);
extern void path_init_bounds(char *);
extern int FloatToInt(float);
extern void moby_set_state(char *, int, int);
extern int path_is_hero_near_point(char *);
extern float path_update_progress(char *);
extern void path_update_hero_heading(char *);
extern float ApproachValue(float *, float, float);
extern int g_frame_l02_counter __attribute__((sda));
extern PadState g_pad_state;

/* The actor's state machine (byte at +0x20): 0 prepares it, 1 waits for the target to come within
   range on its own frame of eight, 2 follows the pad until the state asks to restart. */
void path_l02_follower_update(Moby *actor) {
    MaktarPathFollowerVars *state = actor->pvars;
    int value;

    switch (actor->state) {
    case 0:
        if (state->unk_000 == -1) {
            DeleteMoby(actor);
            return;
        }
        path_init_bounds(actor);
        *(VecQuad *)actor->position = *(VecQuad *)state->unk_020;
        value = FloatToInt(state->unk_020[3] * 1.5f);
        if (value >= 256)
            value = 255;
        actor->update_dist = value;
        moby_set_state(actor, 1, -1);
        return;
    case 1:
        if ((g_frame_l02_counter & 7) == (((int)actor >> 8) & 7)) {
            if (path_is_hero_near_point(actor)) {
                moby_set_state(actor, 2, -1);
                state->unk_034 = 0;
            }
        }
        return;
    case 2:
        state->unk_044 = path_update_progress(actor);
        path_update_hero_heading(actor);
        if (0.2f < g_pad_state.analog[0] + g_pad_state.analog[1])
            ApproachValue(&state->unk_034, 0.0f, 0.33333334f);
        if (state->unk_004 + 1.0f < state->unk_044)
            moby_set_state(actor, 1, -1);
        return;
    }
}
