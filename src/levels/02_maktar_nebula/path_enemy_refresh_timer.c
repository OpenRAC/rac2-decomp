#include "common.h"
#include "pvars/path_follower_ai.h"
#include "structs/moby.h"

extern int D_L02_gp10B0 __attribute__((sda));
extern unsigned int g_path_enemy_refresh_range __attribute__((nosda));

extern int func_002F1BE0(void *);
extern s16 func_0031E7B0(int, unsigned int);
extern void func_00366B30(int, int, void *);

/* When a timer on the enemy runs out, picks a new timer value and sends a notice. */
void path_enemy_refresh_timer(Moby *self) {
    PathFollowerAiVars *state = self->pvars;

    if (func_002F1BE0(&state->refresh_delay) != 0) {
        state->refresh_delay = func_0031E7B0(D_L02_gp10B0, g_path_enemy_refresh_range);
        func_00366B30(1, 0, self);
    }
}
