#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/ui.h"

extern void anim_start_blended_pal(void *, int, int, int);

/* Makes the weapon object copy the hero's current swing animation, or go back to idle (PAL). */
void weapon_sync_anim_to_hero_pal(Moby *target)
{
    Hero *globals = &g_hero;
    int state;
    Moby *source;
    int old_state;
    if (globals->state.current == HERO_STATE_CRANK) {
        source = (unsigned char *)globals->moby;
        old_state = source->next_seq;
        state = 0xB;
        if (old_state == 0x40) state = 0x13;
        if (old_state == 0x41) state = 0x12;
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
        } else anim_start_blended_pal(target, state, 0, 6);
    } else {
        int old = target->next_seq;
        if (old == 0xB || old == 0x13 || old == 0x12)
            anim_start_blended_pal(target, 1, 0, 0xE);
    }
}

