#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/chainblade.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "game/render.h"
#include "game/animation.h"

extern void SpawnJointParticleBursts(char *, int, int);

extern void chainblade_draw_glows(char *);

/* Per-frame upkeep for the Chainblade: jet puffs while flying, glow drawing, timers, and a timer reset when it is the target. */
void chainblade_update_effects_timers_pal(Moby *self) {
    ChainbladeVars *state = self->pvars;

    if (self->behavior == CHAINBLADE_IN_AIR ||
        self->state == CHAINBLADE_IS_HIT_IN_AIR) {
        SpawnJointParticleBursts(self, 2, 0);
        SpawnJointParticleBursts(self, 3, 1);
    }
    gfx_add_draw_callback_third(chainblade_draw_glows, self);
    if (self->state_time < 0xFFFF) {
        self->state_time++;
    }
    if (g_hero.damage_source_moby != 0 &&
        (g_hero.damage_source_moby == self || g_hero.damage_source_moby->oclass == MOBY_CLASS_CHAINBLADE)) {
        state->throw_frames = -1;
    }
    state->throw_frames = (unsigned short)state->throw_frames + 1;
    state->timer = state->timer + 1;
    joint_turn_set_cheat_scale(self, &state->joint6_turn, 6, 1, 2.5f);
}
