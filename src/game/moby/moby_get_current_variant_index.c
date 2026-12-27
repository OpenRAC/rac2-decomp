#include "common.h"

typedef struct {
    char pad0[170];
    short kind;
} MobyCurrentVariantObject;

extern MobyCurrentVariantObject *g_turret_target_moby_l00 __attribute__((sda));

/* Tells which of four related objects is current (0 to 3), or -1 if none. */
int moby_get_current_variant_index(void)
{
    MobyCurrentVariantObject *p = g_turret_target_moby_l00;

    if (p) {
        switch (p->kind) {
        case 4569 /* moby class 4569 */: return 0;
        case 4570 /* moby class 4570 */: return 1;
        case 4571 /* moby class 4571 */: return 2;
        case 4572 /* moby class 4572 */: return 3;
        }
    }
    return -1;
}
