#include "common.h"
#include "structs/music.h"
#include "pvars/robot_guard.h"
#include "structs/moby.h"
#include "game/moby.h"

extern s32 g_moby_pool_start_l12 __attribute__((sda));

/* Tries to take the shared attack slot for this group so only one member attacks at a time. */
void group_try_claim_attack_slot_pal(Moby *moby) {
    Moby *self = moby;
    RobotGuardVars *vars = self->pvars;
    s32 ownerIndex = *vars->attacker_slot;

    if (ownerIndex != -1) {
        s32 mobyBase = g_moby_pool_start_l12;
        Moby *owner = (Moby *)((u32)mobyBase + (ownerIndex << 8));

        if (owner != 0) {
            u8 ownerState = owner->state;

            if (ownerState != MOBY_FREE) {
                if (ownerState != MOBY_DELETED) {
                    if (ownerIndex != (((s32)self - mobyBase) >> 8))
                        return;
                }
            }
        }
    }
    moby_set_state(self, 0xF, 5);
    {
        s32 selfIndex = ((s32)self - g_moby_pool_start_l12) >> 8;

        vars->attack_turn_timer = 0xFA;
        *vars->attacker_slot = selfIndex;
    }
}
