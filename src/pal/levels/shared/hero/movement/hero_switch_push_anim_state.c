#include "common.h"

#include "pvars/spinning_object.h"
#include "structs/moby.h"
#include "enums/hero_anim.h"
#include "structs/hero.h"

extern void set_hero_animation_pal(int, int, float);

/* Switches the player between the push animation states depending on the object's value (PAL). */
void hero_switch_push_anim_state_pal(Moby *object)
{
    SpinningObjectVars *state = object->pvars;
    if ((g_hero.anim_flags & MOBY_ANIM_ENDED) && g_hero.moby->next_seq == HERO_ANIM_CRANK)
        set_hero_animation_pal(HERO_ANIM_CRANK_WAIT, 0, 6.0f);
    else if (g_hero.moby->next_seq == HERO_ANIM_CRANK_WAIT && state->roll_speed != 0.0f)
        set_hero_animation_pal(HERO_ANIM_CRANK_PUSH, 0, 8.0f);
    else if (g_hero.moby->next_seq == HERO_ANIM_CRANK_PUSH) {
        if (state->roll_speed > 0.060000002f)
            set_hero_animation_pal(HERO_ANIM_CRANK_PUSH_FAST, 0, 8.0f);
        else if (state->roll_speed == 0.0f)
            set_hero_animation_pal(HERO_ANIM_CRANK_WAIT, 0, 8.0f);
        else
            goto final_test;
    } else {
final_test:
        /* This path tests the current vars again after the float checks. */
        if (g_hero.moby->next_seq == HERO_ANIM_CRANK_PUSH_FAST && state->roll_speed < 0.060000002f)
            set_hero_animation_pal(HERO_ANIM_CRANK_PUSH, 0, 8.0f);
    }
}
