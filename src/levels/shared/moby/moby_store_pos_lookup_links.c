#include "common.h"
#include "pvars/keyed_group.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern int g_moby_l14_pool __attribute__((sda));

/* Stores the object's position in its state and looks up the table entries it links to. */
void moby_store_pos_lookup_links(Moby *obj, int c) {
    KeyedGroupVars *state = obj->pvars;
    VecQuad *src = (VecQuad *)obj->position;
    int v;

    *(VecQuad *)state->unk_50 = *src;
    *(VecQuad *)state->unk_60 = *src;
    v = state->unk_1C;
    if (v >= 0) {
        *(s32 *)&state->child_28 = g_moby_l14_pool + (v << 8);
    }
    v = state->unk_20;
    if (v >= 0) {
        *(s32 *)&state->child_2C = g_moby_l14_pool + (v << 8);
    }
    v = state->unk_24;
    if (v >= 0) {
        *(s32 *)&state->linked = g_moby_l14_pool + (v << 8);
    }
    v = state->unk_38;
    if (v >= 0) {
        *(s32 *)&state->unk_3C = g_moby_l14_pool + (v << 8);
    }
}
