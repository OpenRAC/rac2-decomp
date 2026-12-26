#include "common.h"
#include "pvars/armed_enemy.h"
#include "structs/moby.h"
#include "structs/vector.h"

/* A unit of its own so that the call to func_L02_003D1ED0 goes through its symbol: PAL has has
   that function as assembly at an address of its own, and a call within one object can only
   reach the object's own copy. */

extern void func_31E6A0(char *, int, int);
extern void func_31E3C0(char *, int, int, int);
extern void armed_enemy_release_held_object(char *, VecQuad *);
extern void enemy_release_effect_record(Moby *);
extern void func_3FC1B0(char *, int);
extern void func_315348(char *, char *);
extern void func_2F1CC8(char *, int, int);
extern void func_316220(char *);

/* Rebuilds the actor's shared effect record after the sub-object has gone. */
void enemy_release_effect_record(Moby *self) {
    ArmedEnemyVars *state = self->pvars;

    if ((void *)state->child != 0) {
        VecQuad pos = *(VecQuad *)state->child->position;

        armed_enemy_release_held_object(self, &pos);
    }
    if (state->unk_2F6 == 1)
        func_3FC1B0(self->parent, 0x9CA);
    state->unk_2F6 = 0;
    *(s32 *)&state->partner = 0;
    if (state->joint3_part.attached != 0) {
        state->joint3_part.scale_on = 0;
        state->joint3_part.scale[0] = state->joint3_part.scale[1] = state->joint3_part.scale[2] = 1.0f;
        func_315348(self, &state->joint3_part);
        func_2F1CC8(&state->joint3_part, 0, 0x40);
    }
    func_31E3C0(self, 0, 0, 3);
    func_316220(self);
    func_31E6A0(self, 1, 0);
    self->in_view = 0;
    self->collision = 0;
    self->flags = (self->flags & ~MOBY_IS_TARGET) | MOBY_HIDDEN | MOBY_NO_UPDATE | MOBY_NO_BOUNDS | MOBY_NO_ANIM;
}
