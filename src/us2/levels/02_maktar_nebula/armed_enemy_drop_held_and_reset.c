#include "common.h"
#include "structs/moby.h"
#include "pvars/armed_enemy.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "game/particles.h"
#include "game/math.h"
#include "vector_math.h"


extern void armed_enemy_release_held_object(char *, VecQuad *);
extern void enemy_release_effect_record(char *);
extern void part_spawn_masked_debris(char *, int, char *, float, float, float, float, int);

/* armed_enemy_drop_held_and_reset_us2, the USA v2.00 copy of armed_enemy_drop_held_and_reset: the same C, plus clearing
   bit 0x1000 of the halfword at +0x34. */
void armed_enemy_drop_held_and_reset_us2(Moby *self, int flag1, int flag2) {
    ArmedEnemyVars *state = self->pvars;
    float vec[4];

    if ((void *)state->child != 0) {
        *(VecQuad *)vec = *(VecQuad *)state->child->position;
        armed_enemy_release_held_object(self, (VecQuad *)vec);
    }
    if (state->joint3_part.attached == 0) {
        FastMemSet(&state->joint3_part, 0, 0x40);
        AttachManipulator(self, 3, &state->joint3_part);
        state->joint3_part.scale.f[0] = state->joint3_part.scale.f[1] = state->joint3_part.scale.f[2] = 0.0001f;
        state->joint3_part.scale_on = 1;
        vec_random_direction((char *)vec, 0.016666668f, 0.050000004f);
        part_spawn_masked_debris(self, 0x20, (char *)vec, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF);
    }
    self->collision = 0;
    self->flags &= ~MOBY_IS_TARGET;
    if (flag1 == 0)
        moby_set_anim_type_three(self, 0, -1);
    if (flag2 == 0)
        part_queue_moby_for_glow(self, 0, enemy_release_effect_record);
    else
        enemy_release_effect_record(self);
}
