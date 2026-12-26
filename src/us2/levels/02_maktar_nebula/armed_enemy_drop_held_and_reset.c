#include "common.h"
#include "structs/moby.h"
#include "pvars/armed_enemy.h"
#include "structs/vector.h"


extern void armed_enemy_release_held_object(char *, VecQuad *);
extern void enemy_release_effect_record(char *);
extern void moby_set_anim_type_three(char *, int, int);
extern void part_queue_moby_for_glow(char *, int, void *);
extern void FastMemSet(void *, int, int);
extern void AttachManipulator(char *, int, void *);
extern void vec_random_direction(char *, float, float);
extern void part_spawn_masked_debris(char *, int, char *, float, float, float, float, int);

/* func_US2_L02_003D39E0, the USA v2.00 copy of func_L02_003D2488: the same C, plus clearing
   bit 0x1000 of the halfword at +0x34. */
void armed_enemy_drop_held_and_reset_us2(Moby *self, int flag1, int flag2) {
    ArmedEnemyVars *state = self->pvars;
    float vec[4];

    if ((void *)state->child != 0) {
        *(VecQuad *)vec = *(VecQuad *)(((char *)(void *)state->child) + 0x10);
        armed_enemy_release_held_object(self, (VecQuad *)vec);
    }
    if (state->unk_291 == 0) {
        FastMemSet((char *)state + 0x290, 0, 0x40);
        AttachManipulator(self, 3, (char *)state + 0x290);
        state->unk_2B0 = state->unk_2B4 = state->unk_2B8 = 0.0001f;
        state->unk_292 = 1;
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
