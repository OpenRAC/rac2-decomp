#include "common.h"
#include "pal_units.h"
#include "structs/moby.h"
#include "pvars/armed_enemy.h"
#include "structs/vector.h"
#include "game/math.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/particles.h"

extern void part_spawn_masked_debris_pal(char *, int, char *, float, float, float, float, int);
extern void moby_set_anim_type_three_pal(char *, int, int);
extern void armed_enemy_release_held_object_pal(char *, VecQuad *);
extern void enemy_release_effect_record(char *);

/* armed_enemy_drop_held_and_reset_pal, the PAL copy of armed_enemy_drop_held_and_reset: the same C, where 1/60 and 0.05 become 0.02 and 0.06,
   and the 0x1000 flag at +0x34 is cleared after the word at +0x98. */
void armed_enemy_drop_held_and_reset_pal(Moby *self, int flag1, int flag2) {
    ArmedEnemyVars *state = self->pvars;
    float vec[4];

    if ((void *)state->child != 0) {
        vec_copy(vec, state->child->position);
        armed_enemy_release_held_object_pal(self, (VecQuad *)vec);
    }
    if (state->joint3_part.attached == 0) {
        FastMemSet(&state->joint3_part, 0, 0x40);
        AttachManipulator(self, 3, &state->joint3_part);
        state->joint3_part.scale.f[0] = state->joint3_part.scale.f[1] = state->joint3_part.scale.f[2] = 0.0001f;
        state->joint3_part.scale_on = 1;
        vec_random_direction((char *)vec, PAL_SPEED(PER_SEC(1)), 0.060000002f);
        part_spawn_masked_debris_pal(self, 0x20, (char *)vec, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF);
    }
    self->collision = 0;
    self->flags &= ~MOBY_IS_TARGET;
    if (flag1 == 0)
        moby_set_anim_type_three_pal(self, 0, -1);
    if (flag2 == 0)
        part_queue_moby_for_glow(self, 0, enemy_release_effect_record);
    else
        enemy_release_effect_record(self);
}
