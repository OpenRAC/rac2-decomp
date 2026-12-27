#include "common.h"
#include "structs/path.h"
#include "globals/request_queue.h"
#include "structs/camera.h"
#include "game/moby.h"
#include "game/text.h"
#include "game/math.h"

#include "moby_classes.h"
#include "structs/moby.h"

typedef struct {
    /* 0x000 */ u8 pad_000[0x138];
    /* 0x138 */ s32 path_index;
    /* 0x13C */ u8 pad_13C[0x238];
    /* 0x374 */ u8 *unk_374;
} SquirrelAlertForObjectVars;

extern void anim_start_blended_pal(void *, s32, s32, s32);
extern Moby *g_moby_pool_start_l12 __attribute__((sda));
extern u16 *g_moby_group_lists_l12[];
extern LevelPath *g_paths_l12[];
extern void anim_start_blended_pal(void *, s32, s32, s32);

/* Finds the mutant squirrel in the group whose zone contains the object, wakes it and sends it after the object. Returns the squirrel or 0. */
u8 *squirrel_alert_for_object_pal(s32 index, Moby *obj)
{
    u16 *list = g_moby_group_lists_l12[index];
    u16 *entry;
    Moby *found = 0;

    if (list == 0) {
        return 0;
    }
    entry = list;
    do {
        Moby *rec = &g_moby_pool_start_l12[*entry & 0x7FFF];

        if (rec->oclass == MOBY_CLASS_MUTANT_TEST_SQUIRREL) {
            SquirrelAlertForObjectVars *vars = rec->pvars;
            LevelPath *zone = g_paths_l12[vars->path_index];

            if (point_in_path_xy(obj->position, zone->points, zone->count) != 0) {
                if (rec->state == 9) {
                    rec->flags = (rec->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
                    rec->collision = rec->pclass->collision;
                    if (rec->next_seq != 5) {
                        anim_start_blended_pal(rec, 5, 0, 8);
                    }
                    moby_set_state(rec, 10, -1);
                } else if (rec != 0 && rec->state != MOBY_FREE && rec->state != MOBY_DELETED) {
                    moby_set_state(rec, 11, 4);
                    if (rec->next_seq != 7) {
                        anim_start_blended_pal(rec, 7, 0, 0x11);
                    }
                }
                vars->unk_374 = obj;
                found = rec;
                break;
            }
        }
    } while ((s16)*entry++ >= 0);
    return (unsigned char *)found;
}
