#include "common.h"
#include "structs/moby.h"

extern int g_level_l18_mode_word;
extern int g_game_l18_mode_state;
extern void protopet_init(void *);
extern void protopet_check_hit_target(void *);
extern void protopet_run_state_machine(void *);
extern void enemy_update_move_by_type(void *);
extern void protopet_update_step(void *);

/* Per-frame update for the Protopet: sets it up on the first frame, then runs its checks and behavior. */
void protopet_update_pal(char *object)
{
    Moby *moby = object;
    unsigned char state_id;

    if (g_level_l18_mode_word == 0x13) {
        if (g_game_l18_mode_state == 2) {
            moby->collision = 0;
            moby->flags = (moby->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xEFFF;
        } else {
            char *moby_class = moby->pclass;

            moby->flags = (moby->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
            moby->collision = *(int *)(moby_class + 0x10);
        }
    }
    state_id = moby->state;
    if (state_id == 0) {
        protopet_init(moby);
    } else if (state_id != 1 && state_id != 0x13) {
        protopet_check_hit_target(moby);
        protopet_run_state_machine(moby);
        enemy_update_move_by_type(moby);
        protopet_update_step(moby);
    }
}
