#include "common.h"
#include "pvars/armed_enemy.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/animation.h"

/* A unit of its own so that the call to armed_enemy_release_held_object goes through its symbol: PAL has has
   that function as assembly at an address of its own, and a call within one object can only
   reach the object's own copy. */

extern void armed_enemy_release_held_object(char *, VecQuad *);
extern void enemy_release_effect_record(Moby *);
extern void arena_give_back_attack_turn_l02(char *, int);

/* Rebuilds the actor's shared effect record after the sub-object has gone. */
void enemy_release_effect_record(Moby *self) {
    ArmedEnemyVars *state = self->pvars;

    if ((void *)state->child != 0) {
        VecQuad pos = *(VecQuad *)state->child->position;

        armed_enemy_release_held_object(self, &pos);
    }
    if (state->fight_kind == 1)
        arena_give_back_attack_turn_l02(self->parent, 0x9CA);
    state->fight_kind = 0;
    state->partner = 0;
    if (state->joint3_part.attached != 0) {
        state->joint3_part.scale_on = 0;
        state->joint3_part.scale.f[0] = state->joint3_part.scale.f[1] = state->joint3_part.scale.f[2] = 1.0f;
        moby_detach_manipulator(self, &state->joint3_part);
        FastMemSet(&state->joint3_part, 0, 0x40);
    }
    anim_start_blended(self, 0, 0, 3);
    MobyAnimAdvance(self);
    moby_set_state(self, 1, 0);
    self->in_view = 0;
    self->collision = 0;
    self->flags = (self->flags & ~MOBY_IS_TARGET) | MOBY_HIDDEN | MOBY_NO_UPDATE | MOBY_NO_BOUNDS | MOBY_NO_ANIM;
}
