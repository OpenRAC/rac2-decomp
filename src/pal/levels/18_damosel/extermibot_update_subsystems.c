#include "common.h"
#include "structs/vector.h"
#include "structs/moby.h"
#include "pvars/extermibot.h"

extern Moby *g_moby_pool_start_l18[] __attribute__((sda));
extern void extermibot_init_parts(u8 *moby);
extern void extermibot_update_hits(u8 *moby);
extern void extermibot_update_states(u8 *moby);
extern void extermibot_aim_torso(u8 *moby);
extern void extermibot_update_parts(u8 *moby);
extern Moby *g_moby_pool_start_l18[] __attribute__((sda));

/* Runs the boss each frame: sets it up in state 0, does nothing in state 1, and otherwise runs its four sub-updates. (PAL version) */
void extermibot_update_subsystems_pal(Moby *moby) {
    u8 mode = moby->state;
    if (mode == 0) {
        extermibot_init_parts(moby);
        return;
    }
    if (mode == 1) return;
    extermibot_update_hits(moby);
    extermibot_update_states(moby);
    extermibot_aim_torso(moby);
    extermibot_update_parts(moby);
}
