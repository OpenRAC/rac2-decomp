/* func_PAL_L02_003D62B8, the PAL copy of func_L02_003D2248: the same C, where
   0.0055555556900799274f becomes 0.008f; 0.10333333909511566f becomes 0.124000005f;
   0.0034906589426100254f becomes 0.005026549f; 0.41887909173965454f becomes 0.5026549f; 0xA
   becomes 0x8. */
#include "common.h"
#include "structs/moby.h"
#include "pvars/armed_enemy.h"

extern void func_31E6A0(char *, int, int);

extern void func_31E3C0(char *, int, int, int);

extern void func_332710(float, float, float, float);

extern void func_316150(char *, int, int, int);

extern void func_316180(char *, int *, int *, int *);

extern void armed_enemy_spawn_held_object(char *self);
void armed_enemy_setup_pal(Moby *self, int delay) {
    ArmedEnemyVars *state = self->pvars;

    state->unk_2F6 = 0;
    state->info.health = (float)state->info.max_health;
    func_332710(0.008f, 0.124000005f, 0.005026549f,
                0.5026549f);
    func_31E6A0(self, 3, 1);
    if (self->next_seq != 0)
        func_31E3C0(self, 0, 0, 0x8);
    self->collision = self->pclass->collision;
    state->reaction.phase = 0;
    state->info.morph = 1;
    self->unk_7F = 0;
    self->in_view = 1;
    self->flags = (self->flags | MOBY_IS_TARGET) & ~(MOBY_HIDDEN | MOBY_NO_UPDATE | MOBY_NO_BOUNDS | MOBY_NO_ANIM);
    armed_enemy_spawn_held_object(self);
    state->delay = delay;
    state->reaction.flags = 0;
    if (state->reaction.fade.timer != 0) {
        state->reaction.fade.timer = 0;
        func_316150(self, state->reaction.fade.normal[0], state->reaction.fade.normal[1],
                    state->reaction.fade.normal[2]);
        state->reaction.fade.goes_back = 1;
    }
    if ((void *)state->child != 0) {
        int a, b, c;

        func_316180(self, &a, &b, &c);
        func_316150((void *)state->child, a, b, c);
    }
}
