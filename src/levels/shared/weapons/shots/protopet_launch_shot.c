#include "common.h"
#include "structs/moby.h"
#include "pvars/protopet_spawn.h"

typedef int Quad __attribute__((mode(TI)));
extern s32 moby_set_table_entry_byte(u8 *, s32, s32);
extern void moby_set_state(u8 *, u8, s32);

/* Activates the waiting object at its supplied position and saves its impulse. */
void protopet_launch_shot(Moby *self, void *position, void *impulse) {
    ProtopetSpawnVars *state;
    if ((u32)(self->state - 1) >= 2) return;
    state = self->pvars;
    ((u8 *)state)[0x2E] = 1;
    state->unk_20 = state->unk_24;
    self->unk_7F = 0;
    self->flags = (self->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
    self->collision = self->pclass->collision;
    self->in_view = 0;
    self->flags = (self->flags & ~MOBY_NO_UPDATE) | MOBY_HIDDEN;
    moby_set_table_entry_byte(self, 0, 3);
    moby_set_state(self, 3, 0);
    self->collision = self->pclass->collision;
    self->flags |= MOBY_IS_TARGET;
    *(Quad *)self->position = *(Quad *)position;
    *(Quad *)((u8 *)state + 0x1A0) = *(Quad *)impulse;
    state->unk_104 = 0.009999999776482582f;
    state->unk_100 = 0.49000000953674316f;
    state->unk_108 = 2.0f;
    state->unk_10C = 5.0f;
    state->unk_180 = 0;
}
