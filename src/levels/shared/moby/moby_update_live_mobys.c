#include "common.h"
#include "game/moby.h"
/* Links the live entries of the object table into the update list, then runs
   each live object: animation unless flag 0x40 is set, its update hook
   (call_hook, as in RAC1's update_visible_resident_objects), and bounds refresh
   unless flag 4 is set. Built with -G8 -g. */
#include "structs/moby.h"

extern Moby *g_target_list_l00 __attribute__((nosda));
extern char *g_moby_list_head_l00;
extern char *D_L00_001B1EA8_1 __attribute__((sda));
extern Moby *g_moby_pool_start_l00;

/* Updates every live object in the table each frame. */
void moby_update_live_mobys(void)
{
    char *scan;
    Moby *object;
    char *last = 0;

    g_target_list_l00 = 0;
    g_moby_list_head_l00 = 0;
    for (scan = g_moby_pool_start_l00; *(unsigned char *)(scan + 0x20) != 255; scan += 0x100) {
        if ((*(unsigned char *)(scan + 0x20) & 0x80) == 0 &&
            (*(unsigned short *)(scan + 0x34) & 2) == 0) {
            if (last != 0)
                *(char **)(last + 0x28) = scan;
            else
                D_L00_001B1EA8_1 = scan;
            last = scan;
        }
    }
    if (last != 0)
        *(char **)(last + 0x28) = 0;
    object = g_moby_list_head_l00;
    while (object != 0) {
        if ((signed char)object->state >= 0) {
            if ((object->flags & MOBY_NO_ANIM) == 0)
                MobyAnimAdvance(object);
            call_hook(object->update, object);
            if ((object->flags & MOBY_NO_BOUNDS) == 0)
                refresh_moby_spatial_bounds(object);
        }
        object = object->next;
    }
}
