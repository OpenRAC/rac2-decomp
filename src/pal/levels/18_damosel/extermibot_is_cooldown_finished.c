#include "common.h"
#include "structs/vector.h"
#include "pvars/extermibot.h"
#include "structs/moby.h"
#include "game/math.h"
#include "game/collision.h"

extern Moby *g_moby_pool_start_l18[] __attribute__((sda));
extern s32 g_moby_group_count_l18[] __attribute__((sda));
extern Moby *g_moby_pool_start_l18[] __attribute__((sda));
extern s32 g_moby_group_count_l18[] __attribute__((sda));

/* Returns 1 unless the flag is set and its counter is still below 0x7E (PAL: 50 Hz timings). */
s32 extermibot_is_cooldown_finished_pal(Moby *moby) {
    ExtermibotVars *vars = (u8 *)(s32)moby->pvars;
    s32 result = 0;
    if (vars->cable_state != 0) {
        if (vars->cable_frames < 0x7E) goto done;
    }
    result = 1;
done:
    return result;
}
