#include "common.h"
#include "structs/moby.h"
#include "game/render.h"


/* -G8 unit for group_sync_counter, which reads g_level_frame_count and g_moby_pool_start absolutely and
   g_moby_group_count through $gp (moby_move_with_friction.c declares g_moby_pool_start sda). group_destroy_attached_parts, its
   neighbour in retail, must stay in front of it: this cc1's combine does not reset
   mem_last_set before its nonzero-bits scan, so the previous function's last store or
   call leaves the group byte's first load unproven, and the loop test keeps retail's
   `andi $v1,$a3,0xFF`. Compiled alone, the mask folds away and the body is 4 bytes short. */

extern void DeleteMoby(void *);

/* Removes the two attached part objects of the given entries. */
void group_destroy_attached_parts(char *object, char *entries)
{
    int count = 1;
    do {
        Moby *child = *(char **)entries;
        count--;
        entries += 4;
        if (child != 0 && child->oclass == 0xAA2 /* moby class 2722 */)
            DeleteMoby(child);
    } while (count >= 0);
}

extern int g_level_frame_count;
extern Moby *g_moby_pool_start;
extern int g_moby_group_count MACRO_ADDR;
extern unsigned short *g_moby_group_lists[];
extern void group_draw_joint_glows(char *);

/* Copies a shared counter value to every member of the object's group that has the same kind. It then schedules the group's glow effects. */
void group_sync_counter(unsigned char *object, int *field)
{
    unsigned short *p;
    Moby *e;
    int offset;

    if (*field != g_level_frame_count) {
        if (object[0x21] == 0xFF) {
            *field = g_level_frame_count;
        } else {
            offset = (char *)field - *(char **)(object + 0x68);
            for (p = g_moby_group_lists[object[0x21]];
                 object[0x21] != 0xFF && object[0x21] <= g_moby_group_count && p != 0 &&
                 ((p != 0 && (short)p[-1] >= 0) || p == g_moby_group_lists[object[0x21]]);
                 p++) {
                e = &g_moby_pool_start[*p & 0x7FFF];
                if (e == 0)
                    break;
                if (e->oclass == ((Moby *)object)->oclass)
                    *(int *)(e->pvars + ((offset >> 2) << 2)) = g_level_frame_count;
            }
        }
        gfx_register_overlay_draw_callback(group_draw_joint_glows, object);
    }
}
