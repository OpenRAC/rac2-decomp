#include "common.h"
#include "pal_frames.h"
#include "pvars/path_follower_ai.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/math.h"

/* path_enemy_refresh_timer_pal, the PAL copy of path_enemy_refresh_timer: the same C, where scale func_0031E7B0(D_L02_gp10B0, g_path_enemy_refresh_range); rename func_002F1BE0 becomes FastDecTimer; rename func_0031E7B0 becomes math_random_int_range; rename func_00366B30 becomes PlayMobySound. */

extern int D_L02_gp10B0 __attribute__((sda));
extern unsigned int g_path_enemy_refresh_range __attribute__((nosda));


/* When a timer on the enemy runs out, picks a new timer value and sends a notice (PAL: 50 Hz timer). */
void path_enemy_refresh_timer_pal(Moby *self) {
    PathFollowerAiVars *state = self->pvars;

    if (FastDecTimer(&state->refresh_delay) != 0) {
        state->refresh_delay = PAL_FRAMES(math_random_int_range(D_L02_gp10B0, g_path_enemy_refresh_range));
        PlayMobySound(1, 0, self);
    }
}
