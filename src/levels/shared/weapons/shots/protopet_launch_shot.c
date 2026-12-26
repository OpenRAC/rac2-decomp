#include "common.h"
#include "pvars/protopet.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern s32 moby_set_table_entry_byte(u8 *, s32, s32);
extern void moby_set_state(u8 *, u8, s32);

/* Activates the waiting object at its supplied position and saves its impulse. */
void protopet_launch_shot(Moby *self, void *position, void *impulse) {
    ProtopetVars *state;
    if ((u32)(self->state - 1) >= 2) return;
    state = self->pvars;
    state->info.morph = 1;
    state->info.health = state->info.max_health;
    self->unk_7F = 0;
    self->flags = (self->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
    self->collision = self->pclass->collision;
    self->in_view = 0;
    self->flags = (self->flags & ~MOBY_NO_UPDATE) | MOBY_HIDDEN;
    moby_set_table_entry_byte(self, 0, 3);
    moby_set_state(self, 3, 0);
    self->collision = self->pclass->collision;
    self->flags |= MOBY_IS_TARGET;
    *(VecQuad *)self->position = *(VecQuad *)position;
    *(VecQuad *)state->move.velocity = *(VecQuad *)impulse;
    state->move.clearance = 0.009999999776482582f;
    state->move.radius = 0.49000000953674316f;
    state->move.max_step_up = 2.0f;
    state->move.max_step_down = 5.0f;
    state->move.blocked_frames = 0;
}
