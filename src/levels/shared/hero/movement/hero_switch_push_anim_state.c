#include "common.h"
#include "units.h"
#include "pvars/spinning_object.h"
#include "structs/moby.h"
#include "enums/hero_anim.h"
#include "structs/hero.h"
#include "game/hero.h"


/* Switches the player between the push animation states depending on the object's value. */
void hero_switch_push_anim_state(Moby *object)
{
    SpinningObjectVars *state = object->pvars;
    if ((g_hero.anim_flags & MOBY_ANIM_ENDED) && g_hero.moby->next_seq == HERO_ANIM_CRANK)
        set_hero_animation(HERO_ANIM_CRANK_WAIT, 0, 7.0f);
    else if (g_hero.moby->next_seq == HERO_ANIM_CRANK_WAIT && state->roll_speed != 0.0f)
        set_hero_animation(HERO_ANIM_CRANK_PUSH, 0, 10.0f);
    else if (g_hero.moby->next_seq == HERO_ANIM_CRANK_PUSH) {
        if (state->roll_speed > PER_SEC(3))
            set_hero_animation(HERO_ANIM_CRANK_PUSH_FAST, 0, 10.0f);
        else if (state->roll_speed == 0.0f)
            set_hero_animation(HERO_ANIM_CRANK_WAIT, 0, 10.0f);
        else
            goto finalTest;
    } else {
finalTest:
        /* This path tests the current state again after the float checks. */
        if (g_hero.moby->next_seq == HERO_ANIM_CRANK_PUSH_FAST && state->roll_speed < PER_SEC(3))
            set_hero_animation(HERO_ANIM_CRANK_PUSH, 0, 10.0f);
    }
}
