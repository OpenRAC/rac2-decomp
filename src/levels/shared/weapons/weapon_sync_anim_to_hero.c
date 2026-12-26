#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/ui.h"
#include "game/animation.h"


/* Makes the weapon object copy the hero's current swing animation, or go back to idle. */
void weapon_sync_anim_to_hero(Moby *target)
{
    Hero *globals = &g_hero;
    int state;
    Moby *source;
    int oldState;
    if (globals->state.current == HERO_STATE_CRANK) {
        source = (unsigned char *)globals->moby;
        oldState = source->next_seq;
        state = 0xB;
        if (oldState == 0x40) state = 0x13;
        if (oldState == 0x41) state = 0x12;
        if ((unsigned int)(state - 0x12) < 2) {
            unsigned char flag;
            target->seq = state;
            target->next_seq = state;
            target->anim_time = globals->moby->anim_time;
            target->frame = globals->moby->frame;
            flag = globals->moby->next_frame;
            target->next_frame = flag;
            if (globals->moby->seq != globals->moby->next_seq)
                target->frame = flag;
            update_moby_animation_state(target);
        } else anim_start_blended(target, state, 0, 7);
    } else {
        int old = target->next_seq;
        if (old == 0xB || old == 0x13 || old == 0x12)
            anim_start_blended(target, 1, 0, 0x11);
    }
}
