#include "common.h"
#include "pvars/path_follower_ai.h"
#include "structs/moby.h"
#include "game/audio.h"
#include "vector_math.h"
#include "game/math.h"

extern int D_L02_gp10B0 __attribute__((sda));
extern unsigned int g_path_enemy_refresh_range __attribute__((nosda));


/* When a timer on the enemy runs out, picks a new timer value and sends a notice. */
void path_enemy_refresh_timer(Moby *self) {
    PathFollowerAiVars *state = self->pvars;

    if (FastDecTimer(&state->refresh_delay) != 0) {
        state->refresh_delay = math_random_int_range(D_L02_gp10B0, g_path_enemy_refresh_range);
        PlayMobySound(1, 0, self);
    }
}
