#include "common.h"
#include "units.h"
#include "structs/gs_packet.h"
#include "pvars/barlow_encounter_trigger.h"
#include "pvars/gadgetron_hound.h"
#include "pvars/barlow_item_pickup.h"
#include "pvars/barlow_lift.h"
#include "pvars/barlow_tribesman.h"
#include "pvars/linked_groups_toggle.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/render.h"
#include "game/audio.h"
#include "game/animation.h"
#include "game/hero.h"
#include "globals/screen_width.h"


extern void func_40A090(int a0, u8 *a1, u8 *a2, u8 *a3, u8 *a4, u8 *a5);

/* barlow_item_pickup_trigger_update_pal: the sda incomplete arrays keep retail's absolute macro loads
   (lui into the destination register); g_inventory_have_flags is the inventory have-flag table. */
extern u8 g_inventory_have_flags[] __attribute__((sda));
extern u8 g_game_flag_table[];
extern s32 g_game_tick_counter[] __attribute__((sda));
extern u8 *g_linked_record_table[] __attribute__((sda));

extern u8 g_moby_group_flags[];
extern int g_current_map_index __attribute__((sda));
extern int g_moby_l04_pool __attribute__((sda));
extern u8 g_request_l04_queue[];


typedef struct BarlowEntry { u8 bytes[256]; } BarlowEntry;

extern void func_40A090(int a0, u8 *a1, u8 *a2, u8 *a3, u8 *a4, u8 *a5);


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
   DeleteMoby. Later, once IsPointInCuboid accepts the hero position (g_hero_position) for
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
        if (IsPointInCuboid(g_hero.motion.pos, vars->volume) != 0) {
            if (g_inventory_have_flags[0x1F] != 0) {
                g_game_flag_table[0x12] = 1;
                DeleteMoby(object);
            }
        }
    }
}
