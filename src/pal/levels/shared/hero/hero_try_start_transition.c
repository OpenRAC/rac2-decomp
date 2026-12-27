#include "common.h"
#include "enums/hero_state.h"
#include "structs/hero.h"
#include "game/hero.h"

/* Gates the level transition on the shared block: the state word must be 0, 2 or 3, the byte at
 * +0x22B8 non-zero, the counter at +0x1D8 below 6 and the timer at +0x24B8 below 0.7. */
int hero_try_start_transition_pal(void)
{
    Hero *hero = &g_hero;
    int state = hero->state.current;

    if (state != HERO_STATE_RUN && state != HERO_STATE_STOP && state != HERO_STATE_IDLE)
        return 0;
    if (hero->item_anim_active == 0)
        return 0;
    if (hero->item_anim_frames >= 5)
        return 0;
    if (hero->stick_magnitude < 0.7f) {
        if (hero->item_hands != 0)
            return 0;
        cancel_hero_item_animation();
        hero->item_anim_fade = 2;
        hero_set_move_state_l00(HERO_STATE_GLOVE_THROW, 1);
        return 1;
    }
    return 0;
}
