#include "common.h"
#include "structs/trail_node.h"
#include "structs/debris_piece.h"
#include "moby_classes.h"
#include "pvars/hero_lightning_burst.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/particles.h"

extern unsigned char *g_lightning_burst_object __attribute__((sda));
extern DebrisPiece g_debris_pieces_l00[12] __attribute__((nosda));
extern TrailNode g_trail_nodes_l00[128] __attribute__((nosda));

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
        g_debris_pieces_l00[i].owner = 0;
    for (i = 127; i >= 0; i--)
        g_trail_nodes_l00[i].owner = 0;
    state->light = part_alloc_effect_slot_2_l00(g_hero.moby->position, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    state->outer_glow = CreateMoby(MOBY_CLASS_SHAPE_A);
    state->inner_glow = CreateMoby(MOBY_CLASS_SHAPE_B);
    if (state->outer_glow) {
        *((int *)state->outer_glow->pvars) = 0;
        state->outer_glow->update_dist = 0xFF;
        state->outer_glow->draw_dist = 0xFF;
    }
    if (state->inner_glow) {
        *((int *)state->inner_glow->pvars) = 0;
        state->inner_glow->update_dist = 0xFF;
        state->inner_glow->draw_dist = 0xFF;
    }
    g_lightning_burst_object = object;
}
