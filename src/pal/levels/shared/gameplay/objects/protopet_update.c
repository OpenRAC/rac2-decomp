#include "common.h"
#include "enums/game_mode.h"
#include "structs/moby.h"

extern int g_level_l18_mode_word;
extern int g_current_game_mode_l18;
extern void protopet_init(void *);
extern void protopet_check_hit_target(void *);
extern void protopet_run_state_machine(void *);
extern void enemy_update_move_by_type(void *);
extern void protopet_update_step(void *);

/* Per-frame update for the Protopet: sets it up on the first frame, then runs its checks and behavior. */
void protopet_update_pal(char *moby)
{
    Moby *mobyAlias = moby;
    unsigned char stateId;

    if (g_level_l18_mode_word == 0x13) {
        if (g_current_game_mode_l18 == GAME_MODE_CUTSCENE) {
            mobyAlias->collision = 0;
            mobyAlias->flags = (mobyAlias->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xEFFF;
        } else {
            MobyClass *classInfo = mobyAlias->pclass;

            mobyAlias->flags = (mobyAlias->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
            mobyAlias->collision = classInfo->collision;
        }
    }
    stateId = mobyAlias->state;
    if (stateId == 0) {
        protopet_init(mobyAlias);
    } else if (stateId != 1 && stateId != 0x13) {
        protopet_check_hit_target(mobyAlias);
        protopet_run_state_machine(mobyAlias);
        enemy_update_move_by_type(mobyAlias);
        protopet_update_step(mobyAlias);
    }
}
