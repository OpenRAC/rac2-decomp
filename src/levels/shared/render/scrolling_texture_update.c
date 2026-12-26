#include "common.h"
#include "pvars/scrolling_texture3334.h"
#include "structs/moby.h"

/* The table is reached twice under two names: through lui/lw for the first loop pair and
   through $gp for the second (-G8 unit). */
typedef struct {
    char pad[0x30];
    float f30;
    float f34;
    char pad2[8];
} PhaseEntry;

extern PhaseEntry *g_scrolling_l09_texture_entries;
extern PhaseEntry *g_scrolling_l09_texture_entries_gp __attribute__((sda));

/* Update for moby class 3334. Slowly scrolls the texture offsets of its table entry so the surface appears to move. */
void scrolling_l09_texture_update(Moby *object) {
    ScrollingTexture3334Vars *state = object->pvars;

    switch (object->state) {
    case 0:
        object->update_dist = 0xFF;
        object->state = 1;
        break;
    case 1:
        if (state->unk_04 > 0.0f) {
            g_scrolling_l09_texture_entries[state->unk_00].f30 += state->unk_04 * (1.0f / 60.0f);
            while (g_scrolling_l09_texture_entries[state->unk_00].f30 > 1.0f)
                g_scrolling_l09_texture_entries[state->unk_00].f30 -= 1.0f;
            while (g_scrolling_l09_texture_entries[state->unk_00].f30 < -1.0f)
                g_scrolling_l09_texture_entries[state->unk_00].f30 += 1.0f;
        }
        if (state->unk_08 > 0.0f) {
            g_scrolling_l09_texture_entries_gp[state->unk_00].f34 += state->unk_08 * (1.0f / 60.0f);
            while (g_scrolling_l09_texture_entries_gp[state->unk_00].f34 > 1.0f)
                g_scrolling_l09_texture_entries_gp[state->unk_00].f34 -= 1.0f;
            while (g_scrolling_l09_texture_entries[state->unk_00].f34 < 1.0f)
                g_scrolling_l09_texture_entries[state->unk_00].f34 += 1.0f;
        }
        break;
    }
}
