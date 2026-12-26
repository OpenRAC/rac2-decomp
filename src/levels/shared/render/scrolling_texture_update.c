#include "common.h"
#include "pvars/scrolling_texture3334.h"
#include "structs/moby.h"
#include "globals/scrolling_texture_entry.h"

extern ScrollingTextureEntry *g_scrolling_l09_texture_entries;
extern ScrollingTextureEntry *g_scrolling_l09_texture_entries_gp __attribute__((sda));

/* Update for moby class 3334. Slowly scrolls the texture offsets of its table entry so the surface appears to move. */
void scrolling_l09_texture_update(Moby *object) {
    ScrollingTexture3334Vars *state = object->pvars;

    switch (object->state) {
    case 0:
        object->update_dist = 0xFF;
        object->state = 1;
        break;
    case 1:
        if (state->speed_u > 0.0f) {
            g_scrolling_l09_texture_entries[state->texture_index].unk_030 += state->speed_u * (1.0f / 60.0f);
            while (g_scrolling_l09_texture_entries[state->texture_index].unk_030 > 1.0f)
                g_scrolling_l09_texture_entries[state->texture_index].unk_030 -= 1.0f;
            while (g_scrolling_l09_texture_entries[state->texture_index].unk_030 < -1.0f)
                g_scrolling_l09_texture_entries[state->texture_index].unk_030 += 1.0f;
        }
        if (state->speed_v > 0.0f) {
            g_scrolling_l09_texture_entries_gp[state->texture_index].unk_034 += state->speed_v * (1.0f / 60.0f);
            while (g_scrolling_l09_texture_entries_gp[state->texture_index].unk_034 > 1.0f)
                g_scrolling_l09_texture_entries_gp[state->texture_index].unk_034 -= 1.0f;
            while (g_scrolling_l09_texture_entries[state->texture_index].unk_034 < 1.0f)
                g_scrolling_l09_texture_entries[state->texture_index].unk_034 += 1.0f;
        }
        break;
    }
}
