#include "common.h"
#include "structs/path.h"
#include "globals/request_queue.h"
#include "structs/camera.h"
#include "game/moby.h"
#include "game/text.h"
#include "game/math.h"

#include "moby_classes.h"
#include "structs/moby.h"
extern void anim_start_blended_pal(void *, s32, s32, s32);
extern Moby *g_moby_pool_start_l12 __attribute__((sda));
extern u16 *g_moby_group_lists_l12[];
extern LevelPath *g_paths_l12[];
extern void anim_start_blended_pal(void *, s32, s32, s32);

/* Finds the mutant squirrel in the group whose zone contains the object, wakes it and sends it after the object. Returns the squirrel or 0. */
u8 *squirrel_alert_for_object_pal(s32 group_id, u8 *moby)
{
    u16 *list = g_moby_group_lists_l12[group_id];
    u16 *entry;
    Moby *found = 0;

    if (list == 0) {
        return 0;
    }
    entry = list;
    do {
        Moby *squirrel = &g_moby_pool_start_l12[*entry & 0x7FFF];

        if (squirrel->oclass == MOBY_CLASS_MUTANT_TEST_SQUIRREL) {
            u8 *vars = squirrel->pvars;
            LevelPath *zone = g_paths_l12[*(s32 *)(vars + 0x138)];

            if (point_in_path_xy(moby + 0x10, zone->points, zone->count) != 0) {
                if (squirrel->state == 9) {
                    squirrel->flags = (squirrel->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
                    squirrel->collision = squirrel->pclass->collision;
                    if (squirrel->next_seq != 5) {
                        anim_start_blended_pal(squirrel, 5, 0, 8);
                    }
                    moby_set_state(squirrel, 10, -1);
                } else if (squirrel != 0 && squirrel->state != MOBY_FREE && squirrel->state != MOBY_DELETED) {
                    moby_set_state(squirrel, 11, 4);
                    if (squirrel->next_seq != 7) {
                        anim_start_blended_pal(squirrel, 7, 0, 0x11);
                    }
                }
                *(u8 **)(vars + 0x374) = moby;
                found = squirrel;
                break;
            }
        }
    } while ((s16)*entry++ >= 0);
    return (unsigned char *)found;
}
