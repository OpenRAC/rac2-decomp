#include "common.h"
#include "pvars/scrolling_texture3334.h"
#include "structs/moby.h"
#include "globals/scrolling_texture_entry.h"

extern ScrollingTextureEntry *g_scrolling_texture_entries_l09;
extern ScrollingTextureEntry *g_scrolling_texture_entries_gp_l09 __attribute__((sda));

/* Update for moby class 3334. Slowly scrolls the texture offsets of its table entry so the surface appears to move. */
void scrolling_texture_update_l09(Moby *object) {
    ScrollingTexture3334Vars *state = object->pvars;

    switch (object->state) {
    case 0:
        object->update_dist = 0xFF;
        object->state = 1;
        break;
    case 1:
        if (state->speed_u > 0.0f) {
            g_scrolling_texture_entries_l09[state->texture_index].u += state->speed_u * (1.0f / 60.0f);
            while (g_scrolling_texture_entries_l09[state->texture_index].u > 1.0f)
                g_scrolling_texture_entries_l09[state->texture_index].u -= 1.0f;
            while (g_scrolling_texture_entries_l09[state->texture_index].u < -1.0f)
                g_scrolling_texture_entries_l09[state->texture_index].u += 1.0f;
        }
        if (state->speed_v > 0.0f) {
            g_scrolling_texture_entries_gp_l09[state->texture_index].v += state->speed_v * (1.0f / 60.0f);
            while (g_scrolling_texture_entries_gp_l09[state->texture_index].v > 1.0f)
                g_scrolling_texture_entries_gp_l09[state->texture_index].v -= 1.0f;
            while (g_scrolling_texture_entries_l09[state->texture_index].v < 1.0f)
                g_scrolling_texture_entries_l09[state->texture_index].v += 1.0f;
        }
        break;
    }
}
