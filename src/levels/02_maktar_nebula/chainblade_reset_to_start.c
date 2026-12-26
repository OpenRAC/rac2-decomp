#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/chainblade.h"
#include "structs/vector.h"

/* func_L02_003D47B0 is a unit of its own: it needs the opt-in quadword-copy profile and its
   scheduling barrier (-frac2-qcopy -frac2-qcopy-barrier, config/cflags.txt), which give
   retail's grouped `lq`/`sq` with register addresses and keep the instructions around the
   copy on their own side of it. */


extern float math_random_float_range(float, float);

extern void moby_set_state(char *, int, int);

extern void set_moby_color(char *, int, int, int);

extern void chainblade_pick_idle_anim(char *, int);

extern void chainblade_spawn_chain_links(char *);

extern float fast_arc_tan(float, float);



extern int g_chainblade_start_waypoint __attribute__((sda));

/* Puts the Chainblade back at its start spot facing the hero and resets its timers and phase. */
void chainblade_reset_to_start(Moby *self, int hitCooldown) {
    ChainbladeVars *state = self->pvars;
    float randomAngle;
    Hero *hero;

    state->info.health = (float)state->info.max_health;
    randomAngle = math_random_float_range(0.0f, 1.5707965f);
    state->orbit_speed = 0.0f;
    state->is_blocked = 0;
    *(int *)&state->child = 0;
    state->throw_frames = 0;
    state->reaction.flags = 0;
    state->random_angle = randomAngle;
    moby_set_state(self, 2, 1);
    chainblade_pick_idle_anim(self, 1);
    state->reaction.phase = 0;
    state->info.morph = 1;
    self->in_view = 1;
    self->flags = self->flags & ~MOBY_HIDDEN;
    self->collision = self->pclass->collision;
    self->flags = (self->flags | MOBY_IS_TARGET) & ~MOBY_NO_UPDATE;
    self->unk_7F = 0;
    /* The destination is named so that its address is formed first, as in retail: written
       inline, the source's small-data address goes into a register while the right-hand side
       is expanded, before the destination's, and the two address registers swap. */
    {
        VecQuad *dst = (VecQuad *)self->position;

        *dst = *(VecQuad *)&g_chainblade_start_waypoint;
    }
    hero = &g_hero;
    self->rot[2] = fast_arc_tan(hero->motion.pos[0] - self->position[0],
                                            hero->motion.pos[1] - self->position[1]);
    *(int *)&state->boss = 0;
    state->was_hit = 0;
    state->phase = 0;
    chainblade_spawn_chain_links(self);
    if (state->reaction.fade.timer != 0) {
        state->reaction.fade.timer = 0;
        set_moby_color(self, state->reaction.fade.normal[0],
                      state->reaction.fade.normal[1],
                      state->reaction.fade.normal[2]);
        state->reaction.fade.goes_back = 1;
    }
    *(s16 *)&state->hit_cooldown = hitCooldown;
}
