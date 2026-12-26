#include "common.h"
#include "structs/moby.h"
#include "pvars/protopet_spawn.h"

typedef int Quad __attribute__((mode(TI)));
extern void euler_rotation_basis(char *, char *);
extern void moby_set_state(u8 *, u8, s32);

/* Restores the saved spawn transform and starts the object in its idle state. */
void protopet_reset_to_spawn(Moby *self) {
    ProtopetSpawnVars *state = self->pvars;
    ((u8 *)state)[0x2E] = 1;
    state->unk_20 = state->unk_24;
    self->unk_7F = 0;
    *(Quad *)self->position = *(Quad *)((u8 *)state + 0x210);
    *(Quad *)self->rot = *(Quad *)((u8 *)state + 0x220);
    euler_rotation_basis(self->rot_rows, self->rot);
    moby_set_state(self, 0, -1);
}

/* Restores the second object's saved transform and collision settings. */
void moby_reset_to_saved_transform(Moby *self) {
    u8 *state = self->pvars;
    u8 *model = self->pclass;
    self->flags = (self->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
    self->collision = *(s32 *)(model + 0x10);
    self->collision = *(s32 *)(model + 0x10);
    *(Quad *)self->position = *(Quad *)(state + 0x60);
    *(Quad *)self->rot = *(Quad *)(state + 0x70);
    euler_rotation_basis(self->rot_rows, self->rot);
    moby_set_state(self, 0, -1);
}
