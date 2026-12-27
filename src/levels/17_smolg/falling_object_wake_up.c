#include "common.h"
#include "structs/vector.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "game/audio.h"
#include "game/particles.h"

extern Vec4 g_zero_vector_l17;

/* Wakes up the object when it is still idle: starts its effect and sound, turns off its
   collision and moves it to state 1. */
void falling_object_wake_up(char *moby)
{
    Moby *self = moby;

    if (self->oclass == MOBY_CLASS_FALLING_OBJECT && self->state == 0) {
        part_spawn_effect_burst(self, 0x931, 0, 0x931, 4, 6, 0, &g_zero_vector_l17);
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
