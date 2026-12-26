#include "common.h"
#include "structs/moby.h"

extern char g_hero_state[];
extern void update_moby_animation_state(void *);
extern void anim_start_blended_pal(void *, int, int, int);

/* Makes the weapon object copy the hero's current swing animation, or go back to idle (PAL). */
void weapon_sync_anim_to_hero_pal(Moby *target)
{
    char *globals = g_hero_state;
    int state;
    Moby *source;
    int old_state;
    if (*(int *)(globals + 0x2294) == 0x37) {
        source = *(unsigned char **)(globals + 0x2290);
        old_state = source->next_seq;
        state = 0xB;
        if (old_state == 0x40) state = 0x13;
        if (old_state == 0x41) state = 0x12;
        if ((unsigned int)(state - 0x12) < 2) {
            unsigned char flag;
            target->seq = state;
            target->next_seq = state;
            target->anim_time = *(float *)(*(char **)(globals + 0x2290) + 0x44);
            target->frame = (*(unsigned char **)(globals + 0x2290))[0x40];
            flag = (*(unsigned char **)(globals + 0x2290))[0x41];
            target->next_frame = flag;
            if ((*(unsigned char **)(globals + 0x2290))[0x42] != (*(unsigned char **)(globals + 0x2290))[0x43])
                target->frame = flag;
            update_moby_animation_state(target);
        } else anim_start_blended_pal(target, state, 0, 6);
    } else {
        int old = target->next_seq;
        if (old == 0xB || old == 0x13 || old == 0x12)
            anim_start_blended_pal(target, 1, 0, 0xE);
    }
}

