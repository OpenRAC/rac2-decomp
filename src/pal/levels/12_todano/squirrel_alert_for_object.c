#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
extern u8 g_hero_prev_position[];
extern void anim_start_blended_pal(void *, s32, s32, s32);
extern u8 g_hero_l12_state_records[];
extern s32 func_315148();
extern s32 func_32D988();
extern s32 func_2F15C8(void *arg0);
extern s32 func_3205F8(void *arg0, s32 arg1, s32 arg2);
extern s32 func_364DF8(s32 arg0, s32 arg1, void *arg2);
extern s32 g_moby_list_start __attribute__((sda));
extern s32 D_L12_001B2E9C_2;
extern u16 *g_moby_l12_group_lists[];
extern s32 g_current_map_index __attribute__((sda));
extern s32 GetFirstMobyInGroup(u8 **out, s32 kind, s32 arg2, s32 arg3);
extern s32 GetNextMobyInGroup(u8 **out, u32 value, s32 arg2, s32 arg3);
extern u8 g_item_owned_flags[] __attribute__((sda));
extern u8 g_unlocked_item_flags MACRO_ADDR;
extern u32 g_object_state_flags_f, g_pad_held_flags;
extern u8 g_requirement_queue[];
extern void moby_set_state(void *, s32, s32);
extern char *GetLocalizedString(int);
extern s32 *g_path_zone_table[];
extern s32 point_in_path_xy(void *, void *, s32);
extern void anim_start_blended_pal(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);

/* Finds the mutant squirrel in the group whose zone contains the object, wakes it and sends it after the object. Returns the squirrel or 0. */
u8 *squirrel_alert_for_object_pal(s32 group_id, u8 *moby)
{
    u16 *list = g_moby_l12_group_lists[group_id];
    u16 *entry;
    u8 *found = 0;

    if (list == 0) {
        return 0;
    }
    entry = list;
    do {
        Moby *squirrel = (u8 *)g_moby_list_start + (*entry & 0x7FFF) * 0x100;

        if (squirrel->oclass == 0xFB4) {
            u8 *vars = squirrel->pvars;
            s32 *zone = g_path_zone_table[*(s32 *)(vars + 0x138)];

            if (point_in_path_xy(moby + 0x10, zone + 4, zone[0]) != 0) {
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
    return found;
}

