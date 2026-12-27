#include "common.h"
#include "pvars/protopet.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/moby.h"


/* Activates the waiting object at its supplied position and saves its impulse. */
void protopet_launch_shot(Moby *self, void *position, void *impulse) {
    ProtopetVars *state;
    if ((u32)(self->state - 1) >= 2) return;
    state = self->pvars;
    state->info.morph = 1;
    state->info.health = state->info.max_health;
    self->death_count = 0;
    self->flags = (self->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
    self->collision = self->pclass->collision;
    self->in_view = 0;
    self->flags = (self->flags & ~MOBY_NO_UPDATE) | MOBY_HIDDEN;
    moby_set_table_entry_byte(self, 0, 3);
    moby_set_state(self, PROTOPET_IS_LAUNCHED, 0);
    self->collision = self->pclass->collision;
    self->flags |= MOBY_IS_TARGET;
    vec_copy(self->position, position);
    vec_copy(state->move.velocity, impulse);
    state->move.clearance = 0.01f;
    state->move.radius = 0.49f;
    state->move.max_step_up = 2.0f;
    state->move.max_step_down = 5.0f;
    state->move.blocked_frames = 0;
}
