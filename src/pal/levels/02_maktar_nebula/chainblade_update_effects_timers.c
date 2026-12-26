#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct ChainbladePalVars {
    /* 0x00 */ u8 pad_00[0x32A];
    /* 0x32A */ u16 unk_32A;
    /* 0x32C */ u8 pad_32C[0x2];
    /* 0x32E */ u16 unk_32E;
} ChainbladePalVars;

extern void value_set_and_smooth(char *, char *, int, int, float);
extern void gfx_add_draw_callback_third(void (*)(char *), char *);
extern void SpawnJointParticleBursts(char *, int, int);
extern void chainblade_draw_glows(char *);

/* Per-frame upkeep for the Chainblade: jet puffs while flying, glow drawing, timers, and a timer reset when it is the target. */
void chainblade_update_effects_timers_pal(Moby *self) {
    ChainbladePalVars *state = self->pvars;

    if (self->behavior == 2 ||
        self->state == 0x12) {
        SpawnJointParticleBursts(self, 2, 0);
        SpawnJointParticleBursts(self, 3, 1);
    }
    gfx_add_draw_callback_third(chainblade_draw_glows, self);
    if (self->state_time < 0xFFFF) {
        (self->state_time)++;
    }
    if (g_hero.damage_source_moby != 0 &&
        (g_hero.damage_source_moby == self || g_hero.damage_source_moby->oclass == 0x9F8)) {
        *(short *)((char *)state + 0x32A) = -1;
    }
    state->unk_32A = state->unk_32A + 1;
    state->unk_32E = state->unk_32E + 1;
    value_set_and_smooth(self, (char *)state + 0x340, 6, 1, 2.5f);
}

