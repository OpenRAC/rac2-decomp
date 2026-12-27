#include "common.h"
#include "moby_classes.h"
#include "pvars/hero_lightning_burst.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/particles.h"

typedef struct { unsigned char prefix[0x1C]; int active; unsigned char suffix[0x10]; } EffectSlot48;
typedef struct { unsigned char prefix[0x44]; int active; unsigned char suffix[0x08]; } EffectSlot80;
extern unsigned char *g_lightning_burst_object __attribute__((sda));
extern EffectSlot48 g_debris_pieces_l00[12] __attribute__((nosda));
extern EffectSlot80 g_trail_nodes_l00[128] __attribute__((nosda));

/* Creates the single effect controller moby (class 3303) and its two helper mobys (classes
   3307 and 3308), and clears the effect slot tables. Does nothing if the controller already
   exists. */
void effect_controller_spawn(void) {
    Moby *object;
    HeroLightningBurstVars *state;
    int i;
    if (g_lightning_burst_object)
        return;
    object = CreateMoby(MOBY_CLASS_HERO_LIGHTNING_BURST);
    if (!object)
        return;
    object->update_dist = 0xFF;
    object->draw_dist = 0xFF;
    state = object->pvars;
    object->state = 0;
    for (i = 11; i >= 0; i--)
        g_debris_pieces_l00[i].active = 0;
    for (i = 127; i >= 0; i--)
        g_trail_nodes_l00[i].active = 0;
    state->light = part_alloc_effect_slot_2_l00(g_hero.moby->position, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    state->child_08 = CreateMoby(MOBY_CLASS_SHAPE_A);
    state->child_0C = CreateMoby(MOBY_CLASS_SHAPE_B);
    if ((unsigned char *)state->child_08) {
        **(int **)((unsigned char *)state->child_08 + 0x68) = 0;
        ((unsigned char *)state->child_08)[0x30] = 0xFF;
        state->child_08->draw_dist = 0xFF;
    }
    if ((unsigned char *)state->child_0C) {
        **(int **)((unsigned char *)state->child_0C + 0x68) = 0;
        ((unsigned char *)state->child_0C)[0x30] = 0xFF;
        state->child_0C->draw_dist = 0xFF;
    }
    g_lightning_burst_object = object;
}
