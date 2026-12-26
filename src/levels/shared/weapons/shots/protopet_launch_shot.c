#include "common.h"
#include "structs/moby.h"

typedef int Quad __attribute__((mode(TI)));
extern s32 moby_set_table_entry_byte(u8 *, s32, s32);
extern void moby_set_state(u8 *, u8, s32);

/* Activates the waiting object at its supplied position and saves its impulse. */
void protopet_launch_shot(Moby *self, void *position, void *impulse) {
    u8 *state;
    if ((u32)(self->state - 1) >= 2) return;
    state = self->pvars;
    state[0x2E] = 1;
    *(f32 *)(state + 0x20) = *(s16 *)(state + 0x24);
    self->unk_7F = 0;
    self->flags = (self->flags & 0xFFBE) | 0x1000;
    self->collision = *(s32 *)(self->pclass + 0x10);
    self->in_view = 0;
    self->flags = (self->flags & ~2) | 1;
    moby_set_table_entry_byte(self, 0, 3);
    moby_set_state(self, 3, 0);
    self->collision = *(s32 *)(self->pclass + 0x10);
    self->flags |= 0x1000;
    *(Quad *)self->position = *(Quad *)position;
    *(Quad *)(state + 0x1A0) = *(Quad *)impulse;
    *(f32 *)(state + 0x104) = 0.009999999776482582f;
    *(f32 *)(state + 0x100) = 0.49000000953674316f;
    *(f32 *)(state + 0x108) = 2.0f;
    *(f32 *)(state + 0x10C) = 5.0f;
    *(s32 *)(state + 0x180) = 0;
}
