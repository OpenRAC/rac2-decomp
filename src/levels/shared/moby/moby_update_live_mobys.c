#include "names.h"
/* Links the live entries of the object table into the update list, then runs
   each live object: animation unless flag 0x40 is set, its update hook
   (call_hook, as in RAC1's update_visible_resident_objects), and bounds refresh
   unless flag 4 is set. Built with -G8 -g. */
#include "common.h"
#include "structs/moby.h"

extern int g_target_l00_list __attribute__((nosda));
extern char *g_moby_l00_list_head;
extern char *D_L00_001B1EA8_1 __attribute__((sda));
extern char *g_moby_array_base;
extern void func_002A05A8(void *object);
extern void func_002A0F48(void *object);

/* Updates every live object in the table each frame. */
void moby_update_live_mobys(void)
{
    char *scan;
    Moby *object;
    char *last = 0;

    g_target_l00_list = 0;
    g_moby_l00_list_head = 0;
    for (scan = g_moby_array_base; *(unsigned char *)(scan + 0x20) != 255; scan += 0x100) {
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
    object = g_moby_l00_list_head;
    while (object != 0) {
        if ((signed char)object->state >= 0) {
            if ((object->flags & MOBY_NO_ANIM) == 0)
                func_002A05A8(object);
            call_hook(object->update, object);
            if ((object->flags & MOBY_NO_BOUNDS) == 0)
                func_002A0F48(object);
        }
        object = object->next;
    }
}
