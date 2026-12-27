#include "common.h"
#include "structs/moby.h"

extern int g_moby_group_lists_l05[];
extern Moby *g_moby_pool_start_l05 MACRO_ADDR;

/* Sets the active flag on every object listed in the object's link list. */
void moby_activate_link_list(Moby *obj)
{
    int base = g_moby_group_lists_l05[(unsigned char)obj->group];
    unsigned short *p;

    if (base == 0)
        return;
    p = (unsigned short *)base;
    do {
        Moby *tbl = g_moby_pool_start_l05;

        *(char *)((u8 *)tbl + 0x20 + (((int)*p & 0x7FFF)) * 256) = 1;
    } while (*(short *)p++ >= 0);
}
