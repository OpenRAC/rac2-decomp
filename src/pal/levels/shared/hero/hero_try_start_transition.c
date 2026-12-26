#include "structs/hero.h"
#include "include_asm.h"
#include "names.h"

extern int hero_l00_set_move_state(int a0, int a1);
extern void cancel_hero_item_animation(void);

/* Gates the level transition on the shared block: the state word must be 0, 2 or 3, the byte at
 * +0x22B8 non-zero, the counter at +0x1D8 below 6 and the timer at +0x24B8 below 0.7. */
int hero_try_start_transition_pal(void)
{
    Hero *p = &g_hero;
    int state = p->state.current;

    if (state != 2 && state != 3 && state != 0)
        return 0;
    if (p->item_anim_active == 0)
        return 0;
    if (p->item_anim_frames >= 5)
        return 0;
    if (p->stick_magnitude < 0.7f) {
        if (p->item_hands != 0)
            return 0;
        cancel_hero_item_animation();
        p->item_anim_fade = 2;
        hero_l00_set_move_state(HERO_STATE_GLOVE_THROW, 1);
        return 1;
    }
    return 0;
}

