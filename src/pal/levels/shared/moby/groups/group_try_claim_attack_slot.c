#include "common.h"
#include "structs/music.h"
#include "pvars/robot_guard.h"
#include "structs/moby.h"
#include "game/moby.h"

extern s32 g_moby_pool_start_l12 __attribute__((sda));

/* Tries to take the shared attack slot for this group so only one member attacks at a time. */
void group_try_claim_attack_slot_pal(s32 moby_addr) {
    Moby *moby = moby_addr;
    RobotGuardVars *vars = (u32)moby->pvars;
    s32 owner_index = *(s32 *)((u32)vars->attacker_slot);

    if (owner_index != -1) {
        s32 moby_base = g_moby_pool_start_l12;
        Moby *owner = (u8 *)((u32)moby_base + (owner_index << 8));

        if (owner != 0) {
            u8 state = owner->state;

            if (state != MOBY_FREE) {
                if (state != MOBY_DELETED) {
                    if (owner_index != (((s32)moby - moby_base) >> 8))
                        return;
                }
            }
        }
    }
    moby_set_state(moby, 0xF, 5);
    {
        s32 i = ((s32)moby - g_moby_pool_start_l12) >> 8;

        vars->attack_turn_timer = 0xFA;
        *(s32 *)((u32)vars->attacker_slot) = i;
    }
}
