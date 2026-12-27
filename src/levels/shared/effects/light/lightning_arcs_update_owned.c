#include "common.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/particles.h"
typedef struct {
    char pad0[0x7C];
    char *owner;
    char pad80[0x88 - 0x80];
    int busy;
} LightningArcsOwnedPart;

typedef struct {
    char pad0[0x30];
    LightningArcsOwnedPart sub;
    char pad[0xD0 - 0x30 - sizeof(LightningArcsOwnedPart)];
} LightningArcsOwnedEntry;

extern LightningArcsOwnedEntry g_lightning_arc_records[];

/* Redraws each lightning arc owned by this object and adds glow sprites while the arc is idle. */
void lightning_arcs_update_owned(char *moby)
{
    LightningArcsOwnedEntry *entry;
    int i;

    for (i = 0; i < 0x30; i++) {
        entry = &g_lightning_arc_records[i];
        if (entry->sub.owner == moby) {
            lightning_bolt_build_jittered(moby, (char *)entry);
            if (entry->sub.busy == 0) {
                gfx_draw_billboard_quad(&entry->sub, 0x31, (math_random_int_range(0x50, 0x60) << 24) | 0x103080, 1, 0.5f, 0.1f, math_random_angle());
                gfx_draw_billboard_quad(&entry->sub, 0x31, (math_random_int_range(0x50, 0x60) << 24) | 0xFFFFFF, 1, 0.5f, 0.1f, math_random_angle());
            }
        }
    }
}
