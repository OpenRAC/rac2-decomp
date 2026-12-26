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

    *(VecQuad *)state->first_position = *src;
    *(VecQuad *)state->second_position = *src;
    v = state->key_red;
    if (v >= 0) {
        *(s32 *)&state->child_28 = g_moby_l14_pool + (v << 8);
    }
    v = state->key_green;
    if (v >= 0) {
        *(s32 *)&state->child_2C = g_moby_l14_pool + (v << 8);
    }
    v = state->key_blue;
    if (v >= 0) {
        *(s32 *)&state->linked = g_moby_l14_pool + (v << 8);
    }
    v = state->next_key;
    if (v >= 0) {
        *(s32 *)&state->member = g_moby_l14_pool + (v << 8);
    }
}
