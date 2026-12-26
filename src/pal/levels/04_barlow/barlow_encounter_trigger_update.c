#include "common.h"
#include "pvars/barlow_encounter_trigger.h"
#include "pvars/gadgetron_hound.h"
#include "pvars/barlow_item_pickup.h"
#include "pvars/barlow_lift.h"
#include "pvars/barlow_tribesman.h"
#include "pvars/linked_groups_toggle.h"
#include "structs/moby.h"
#include "structs/hero.h"


extern void DeleteMoby(void *a0);
extern void func_40A090(int a0, u8 *a1, u8 *a2, u8 *a3, u8 *a4, u8 *a5);

/* func_L04_00456628: the sda incomplete arrays keep retail's absolute macro loads
   (lui into the destination register); D_001A7B00 is the inventory have-flag table. */
extern u8 g_inventory_have_flags[] __attribute__((sda));
extern u8 g_game_flag_table[];
extern s32 g_game_tick_counter[] __attribute__((sda));
extern u8 *g_linked_record_table[] __attribute__((sda));
extern void hero_reset_position_and_direction_pal(void *a0, void *a1, s32 a2, s32 a3);
extern s32 IsPointInCuboid(void *a0, void *a1);

extern void DeleteMoby(void *a0);
extern int flag_is_third_pending_set(u8 *a0);
extern void moby_mark_table_entry_flagged(u32 a0);
extern s32 req_push_queue(u8 *a0, s32 a1);
extern s32 req_launch_queued(void *a0);
extern void game_set_slowdown_factor(void);

extern u8 g_moby_group_flags[];
extern int g_current_map_index __attribute__((sda));
extern int g_moby_l04_pool __attribute__((sda));
extern u8 g_request_l04_queue[];


/* Defined in L04_00422D40-qcopy.c. */
/* func_L04_00423258 is in L04_00423258-g8.c. */
typedef struct BarlowEntry { u8 bytes[256]; } BarlowEntry;

/* func_L04_00439870 is defined in L04_00422A00-g8.c (this unit's -G8 profile gives the
   retail's address forms). */
extern void func_40A090(int a0, u8 *a1, u8 *a2, u8 *a3, u8 *a4, u8 *a5);


/* func_L04_0044AAC8 is defined in L04_00422A00-g8.c (it reads small data through $gp). */
/* func_L04_0044BC90 is defined in L04_0044BC90-g8.c. */

/* Defined in L04_0044BC90-g8.c. */
/* func_L04_0044C598 is in L04_0044C598-g8.c. */
/* func_L04_0044D0C0 is in L04_0044D0C0-g8.c. */
/* func_L04_0044D428 is in L04_0044D428-g8.c. */

/* Defined in L04_0044D860-g8.c. */


/* Starts the object's encounter state and, once it is running, hands the level's
   camera table the object's slot and asks the frame helpers to update it. */
void barlow_encounter_trigger_update_pal(Moby *object) {
    BarlowEncounterTriggerVars *links = object->pvars;

    if (object->state == 0) {
        if (g_moby_group_flags[object->mission + g_current_map_index * 16] & 0x80) {
            DeleteMoby(object);
            return;
        }
        object->state = 1;
    }
    if (object->state == 1) {
        if (flag_is_third_pending_set((u8 *)(g_moby_l04_pool + (links->watched_moby << 8)))) {
            moby_mark_table_entry_flagged(object->mission);
            req_push_queue(g_request_l04_queue, 0x38);
            req_launch_queued(g_request_l04_queue);
            game_set_slowdown_factor();
            DeleteMoby(object);
        }
    }
}
/* On the first update: with inventory item 0x1F owned, the byte at D_001395B8+0x12
   clear and the level counter D_L04_001B2008 below 5, passes the +0x30/+0x70 vectors
   of the level record the object names to hero_reset_position_and_direction_pal (RAC1's Hero_ResetToPosition
   call shape); with the item owned and that byte set, hands the object to
   DeleteMoby. Later, once IsPointInCuboid accepts the hero position (D_00189EA0) for
   the object's volume and the item is still owned, sets the byte and does the same. */
void barlow_item_pickup_trigger_update_pal(Moby *object) {
    BarlowItemPickupVars *vars = object->pvars;
    u8 *record;
    if (object->state == 0) {
        if (g_inventory_have_flags[0x1F] != 0 && g_game_flag_table[0x12] == 0 && g_game_tick_counter[0] < 5) {
            record = g_linked_record_table[0] + (vars->cuboid << 7);
            hero_reset_position_and_direction_pal(record + 0x30, record + 0x70, 0, 1);
        } else if (g_inventory_have_flags[0x1F] != 0 && g_game_flag_table[0x12] != 0) {
            DeleteMoby(object);
            return;
        } else {
            object->state = 1;
        }
        object->update_dist = 0xFF;
    }
    if (object->state == 1) {
        if (IsPointInCuboid(&g_hero.motion, vars->volume) != 0) {
            if (g_inventory_have_flags[0x1F] != 0) {
                g_game_flag_table[0x12] = 1;
                DeleteMoby(object);
            }
        }
    }
}
