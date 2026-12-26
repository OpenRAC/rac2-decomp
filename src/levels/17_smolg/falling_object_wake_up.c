#include "common.h"
#include "structs/moby.h"

typedef char *ptr;

extern void part_spawn_effect_burst(void *, s32, s32, s32, s32, s32, s32, void *);
extern s32 PlayMobySound(s32, s32, void *);
extern char g_effect_color_params[];

/* Wakes up the object when it is still idle: starts its effect and sound, turns off its
   collision and moves it to state 1. */
void falling_object_wake_up(char *moby)
{
    Moby *self = moby;

    if (self->oclass == 0x929 /* moby class 2345 */ && self->state == 0) {
        part_spawn_effect_burst(self, 0x931, 0, 0x931, 4, 6, 0, g_effect_color_params);
        PlayMobySound(0, 0, self);
        self->flags = self->flags | (MOBY_HIDDEN | MOBY_NO_ANIM);
        self->collision = 0;
        if (self != 0) {
            if (self->state != MOBY_FREE) {
                if (self->state != MOBY_DELETED)
                    self->state = 1;
            }
        }
    }
}
