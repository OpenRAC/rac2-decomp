/* armed_enemy_setup_pal, the PAL copy of armed_enemy_setup: the same C, where
   0.0055555557f becomes 0.008f; 0.10333334f becomes 0.124000005f;
   0.003490659f becomes 0.005026549f; 0.4188791f becomes 0.5026549f; 0xA
   becomes 0x8. */
#include "common.h"
#include "pal_units.h"
#include "structs/moby.h"
#include "pvars/armed_enemy.h"
#include "game/gameplay.h"


extern void moby_set_state(char *, int, int);

extern void anim_start_blended_pal(char *, int, int, int);

extern void moby_set_controller_speed_limits(float, float, float, float);


extern void armed_enemy_spawn_held_object(char *self);
void armed_enemy_setup_pal(Moby *self, int delay) {
    ArmedEnemyVars *state = self->pvars;

    state->partner_state = 0;
    state->info.health = (float)state->info.max_health;
    moby_set_controller_speed_limits(PAL_ACCEL(PER_SEC_SQ(20)), 0.124000005f, PAL_ACCEL(DEG(0.2f)),
                PAL_SPEED(PER_SEC(DEG(1440))));
    moby_set_state(self, ARMED_ENEMY_STANDS, 1);
    if (self->next_seq != 0)
        anim_start_blended_pal(self, 0, 0, 0x8);
    self->collision = self->pclass->collision;
    state->reaction.phase = 0;
    state->info.morph = 1;
    self->death_count = 0;
    self->in_view = 1;
    self->flags = (self->flags | MOBY_IS_TARGET) & ~(MOBY_HIDDEN | MOBY_NO_UPDATE | MOBY_NO_BOUNDS | MOBY_NO_ANIM);
    armed_enemy_spawn_held_object(self);
    state->delay = delay;
    state->reaction.flags = 0;
    if (state->reaction.fade.timer != 0) {
        state->reaction.fade.timer = 0;
        set_moby_color(self, state->reaction.fade.normal[0], state->reaction.fade.normal[1],
                    state->reaction.fade.normal[2]);
        state->reaction.fade.goes_back = 1;
    }
    if ((void *)state->child != 0) {
        int red, green, blue;

        get_moby_color(self, &red, &green, &blue);
        set_moby_color(state->child, red, green, blue);
    }
}
