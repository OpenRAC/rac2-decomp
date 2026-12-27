#include "common.h"
#include "structs/moby.h"
#include "pvars/protopet_spawn.h"
#include "structs/vector.h"
#include "game/math.h"
#include "game/moby.h"


/* Restores the saved spawn transform and starts the object in its idle state. */
void protopet_reset_to_spawn(Moby *self) {
    ProtopetSpawnVars *state = self->pvars;
    state->info.morph = 1;
    state->info.health = state->info.max_health;
    self->death_count = 0;
    vec_copy(self->position, state->start_position);
    vec_copy(self->rot, state->start_rotation);
    euler_rotation_basis(self->rot_rows, self->rot);
    moby_set_state(self, 0, -1);
}

/* Restores the second object's saved transform and collision settings. */
void moby_reset_to_saved_transform(Moby *self) {
    u8 *state = self->pvars;
    MobyClass *model = self->pclass;
    self->flags = (self->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
    self->collision = model->collision;
    self->collision = model->collision;
    vec_copy(self->position, state + 0x60);
    vec_copy(self->rot, state + 0x70);
    euler_rotation_basis(self->rot_rows, self->rot);
    moby_set_state(self, 0, -1);
}
