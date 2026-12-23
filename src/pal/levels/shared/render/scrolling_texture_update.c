#include "include_asm.h"
#include "names.h"

typedef struct {
    char pad[0x30];
    float f30;
    float f34;
    char pad2[8];
} PhaseEntry;
extern PhaseEntry *g_scrolling_l09_texture_entries;
extern PhaseEntry *g_scrolling_l09_texture_entries_gp __attribute__((sda));

/* Scrolls the texture offsets of a shared texture entry while the speeds are above zero (PAL: 50 Hz timings). */
void scrolling_l09_texture_update_pal(char *object) {
    char *state = *(char **)(object + 0x68);

    switch (*(unsigned char *)(object + 0x20)) {
    case 0:
        *(unsigned char *)(object + 0x30) = 0xFF;
        *(unsigned char *)(object + 0x20) = 1;
        break;
    case 1:
        if (*(float *)(state + 4) > 0.0f) {
            g_scrolling_l09_texture_entries[*(int *)state].f30 += *(float *)(state + 4) * (0.020000001f);
            while (g_scrolling_l09_texture_entries[*(int *)state].f30 > 1.0f)
                g_scrolling_l09_texture_entries[*(int *)state].f30 -= 1.0f;
            while (g_scrolling_l09_texture_entries[*(int *)state].f30 < -1.0f)
                g_scrolling_l09_texture_entries[*(int *)state].f30 += 1.0f;
        }
        if (*(float *)(state + 8) > 0.0f) {
            g_scrolling_l09_texture_entries_gp[*(int *)state].f34 += *(float *)(state + 8) * (0.020000001f);
            while (g_scrolling_l09_texture_entries_gp[*(int *)state].f34 > 1.0f)
                g_scrolling_l09_texture_entries_gp[*(int *)state].f34 -= 1.0f;
            while (g_scrolling_l09_texture_entries[*(int *)state].f34 < 1.0f)
                g_scrolling_l09_texture_entries[*(int *)state].f34 += 1.0f;
        }
        break;
    }
}
