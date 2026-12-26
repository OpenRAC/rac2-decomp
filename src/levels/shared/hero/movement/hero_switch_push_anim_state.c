#include "common.h"
#include "pvars/spinning_object.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern void set_hero_animation(int, int, float);

/* Switches the player between the push animation states depending on the object's value. */
void hero_switch_push_anim_state(Moby *object)
{
    SpinningObjectVars *state = object->pvars;
    if ((g_hero.anim_flags & 2) && g_hero.moby->next_seq == 0x44)
        set_hero_animation(0x3f, 0, 7.0f);
    else if (g_hero.moby->next_seq == 0x3f && state->roll_speed != 0.0f)
        set_hero_animation(0x40, 0, 10.0f);
    else if (g_hero.moby->next_seq == 0x40) {
        if (state->roll_speed > 0.05000000447f)
            set_hero_animation(0x41, 0, 10.0f);
        else if (state->roll_speed == 0.0f)
            set_hero_animation(0x3f, 0, 10.0f);
        else
            goto finalTest;
    } else {
finalTest:
        /* This path tests the current state again after the float checks. */
        if (g_hero.moby->next_seq == 0x41 && state->roll_speed < 0.05000000447f)
            set_hero_animation(0x40, 0, 10.0f);
    }
}
