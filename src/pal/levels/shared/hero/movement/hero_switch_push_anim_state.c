#include "include_asm.h"

#include "common.h"
#include "pvars/spinning_object.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern void set_hero_animation_pal(int, int, float);

/* Switches the player between the push animation states depending on the object's value (PAL). */
void hero_switch_push_anim_state_pal(Moby *object)
{
    SpinningObjectVars *vars = object->pvars;
    if ((g_hero.anim_flags & 2) && g_hero.moby->next_seq == 0x44)
        set_hero_animation_pal(0x3f, 0, 6.0f);
    else if (g_hero.moby->next_seq == 0x3f && vars->roll_speed != 0.0f)
        set_hero_animation_pal(0x40, 0, 8.0f);
    else if (g_hero.moby->next_seq == 0x40) {
        if (vars->roll_speed > 0.060000002f)
            set_hero_animation_pal(0x41, 0, 8.0f);
        else if (vars->roll_speed == 0.0f)
            set_hero_animation_pal(0x3f, 0, 8.0f);
        else
            goto final_test;
    } else {
final_test:
        /* This path tests the current vars again after the float checks. */
        if (g_hero.moby->next_seq == 0x41 && vars->roll_speed < 0.060000002f)
            set_hero_animation_pal(0x40, 0, 8.0f);
    }
}

