#include "names.h"
#include "structs/cuboid.h"
/* trigger_zone_update_l02_pal, the PAL copy of trigger_zone_update_l00: the same C, where game_set_slowdown_factor
   becomes game_set_slowdown_factor_pal; hero_reset_position_and_direction becomes hero_reset_position_and_direction_pal; snd_play_indexed
   becomes snd_play_indexed_pal. */
#include "common.h"
#include "globals/request_queue.h"
#include "enums/level.h"
#include "pvars/item_trigger.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/save.h"
#include "game/math.h"


extern void STUB_printf(const char *, ...);
extern void snd_play_indexed_pal(int);
extern void game_set_slowdown_factor_pal(void);
extern void hero_reset_position_and_direction_pal(void *, void *, int, int);

extern unsigned int g_scene_played_bits[];
extern unsigned char g_moby_group_flags[];
extern int g_current_map_index;
extern unsigned char g_map_visited_flags[] MACRO_ADDR;
extern int g_current_game_mode_l06;
extern char g_str_item_trigger_debug_l06[];
extern int g_level_frame_count_l06;
extern Cuboid *g_cuboids_l06;
extern RequestQueue g_request_queue_l06;
extern short **g_item_trigger_entry_lists[];
extern char g_str_item_trigger_debug_2_l06[];


/* Updates an item trigger zone: when the hero enters, queues the item requests, then grants the item and saves. (PAL) */
void trigger_zone_update_l02_pal(Moby *moby)
{
    ItemTriggerVars *trigger = moby->pvars;
    int notify, i, missing, fail;
    int played;

    switch (moby->state) {
    case 0:
        if ((trigger->item != -1 && g_map_visited_flags[trigger->item] != 0)
            || (moby->mission != 0xFF && (g_moby_group_flags[moby->mission + g_current_map_index * 16] & 0x80))) {
            DeleteMoby(moby);
            break;
        }
        moby_set_state(moby, 1, -1);
    case 1:
        if (trigger->is_on == 0 && flag_is_third_pending_set(moby) == 0 && moby->command == 0)
            break;
        trigger->is_on = 1;
        moby_set_state(moby, 2, -1);
    case 2:
        if (trigger->is_on == 0) {
            moby_set_state(moby, 1, -1);
            break;
        }
        if (g_hero.state.current == HERO_STATE_VISIBOMB)
            break;
        if (g_hero.health.hp <= 0)
            break;
        if (g_current_game_mode_l06 != 0)
            break;
        if (trigger->cuboid != -1 && IsPointInCuboid(g_hero.motion.pos, trigger->cuboid) == 0)
            break;
        fail = 1;
        missing = 1;
        if (g_item_trigger_entry_lists[g_current_map_index] != 0 && g_item_trigger_entry_lists[g_current_map_index][trigger->request_list] != 0) {
            for (i = 0; g_item_trigger_entry_lists[g_current_map_index][trigger->request_list][i] != -1; i++) {
                int event_id = g_item_trigger_entry_lists[g_current_map_index][trigger->request_list][i];

                missing = 0;
                if (trigger->tail.b.repeats == 0) {
                    int bit = 1 << (event_id & 0x1F);
                    if (g_scene_played_bits[(unsigned int)event_id >> 2] & bit)
                        continue;
                }
                if (req_push_queue(&g_request_queue_l06, event_id) == 0 && i == 0) {
                    STUB_printf(g_str_item_trigger_debug_2_l06, moby->oclass, moby->uid, g_current_map_index, trigger->request_list, event_id);
                    return;
                }
                fail = 0;
            }
        }
        /* Retail keeps missing in $s5 above fail: the test's do-while (a debug-print macro's
           shape) counts it at loop depth, its fourth reference. Its loop label is not aligned
           in retail, so the unit turns loop alignment off; the other loop's label is already
           on an 8-byte boundary. */
        do {
            if (missing != 0)
                STUB_printf(g_str_item_trigger_debug_l06, g_current_map_index, trigger->request_list);
        } while (0);
        if (fail != 0) {
            trigger->tail.b.has_request = 0;
            moby_set_state(moby, 4, -1);
            break;
        }
        trigger->tail.b.has_request = 1;
        req_launch_queued(&g_request_queue_l06);
        if (g_level_frame_count_l06 < 5 || (g_current_map_index == LEVEL_NOTAK && trigger->request_list == 0))
            game_set_slowdown_factor_pal();
        moby_set_state(moby, 3, -1);
        break;
    case 3:
        if (game_is_either_mode_two() == 0) {
            if (trigger->link != -1) {
                Cuboid *linked_moby = &g_cuboids_l06[trigger->link];
                hero_reset_position_and_direction_pal(linked_moby->position, linked_moby->rotation, 0, 1);
            }
            moby_set_state(moby, 4, -1);
        }
        if (g_current_map_index != LEVEL_ARANOS_TUTORIAL)
            break;
        if (trigger->item == -1)
            break;
        if (game_is_either_mode_two() != 0)
            break;
        notify = 0;
        if (trigger->item != -1) {
            moby_mark_flag_and_append_to_list(trigger->item);
            if (trigger->item != 0x18)
                snd_play_indexed_pal(trigger->item);
            notify = 1;
        }
        if (moby->mission != 0xFF && !(g_moby_group_flags[moby->mission + g_current_map_index * 16] & 0x80)) {
            moby_mark_table_entry_flagged(moby->mission);
            notify = 1;
        }
        if (trigger->count != 0 && (trigger->tail.word & 0xFFFF0000)) {
            if (trigger->link != -1) {
                Cuboid *linked_moby = &g_cuboids_l06[trigger->link];
                level_capture_checkpoint_state(linked_moby->position, linked_moby->rotation);
            } else
                level_capture_checkpoint_state((moby->position), (moby->rot));
        }
        if (trigger->tail.low != -1)
            data_set_small_value_and_refresh(trigger->tail.low, 1);
        else if (notify != 0 || trigger->tail.b.has_request != 0)
            MemcardSave(0, -1);
        break;
    case 4:
        played = 0;
        if (trigger->item != -1) {
            moby_mark_flag_and_append_to_list(trigger->item);
            if (trigger->item != 0x18)
                snd_play_indexed_pal(trigger->item);
            played = 1;
        }
        if (moby->mission != 0xFF && !(g_moby_group_flags[moby->mission + g_current_map_index * 16] & 0x80)) {
            moby_mark_table_entry_flagged(moby->mission);
            played = 1;
        }
        if (trigger->count > 0 && (trigger->tail.word & 0xFFFF0000)) {
            if (trigger->link != -1) {
                Cuboid *linked_moby = &g_cuboids_l06[trigger->link];
                level_capture_checkpoint_state(linked_moby->position, linked_moby->rotation);
            } else
                level_capture_checkpoint_state(g_hero.motion.pos, g_hero.motion.rot);
        }
        if (trigger->tail.low != -1)
            data_set_small_value_and_refresh(trigger->tail.low, 1);
        else if ((played != 0 || trigger->tail.b.has_request != 0) && trigger->count != trigger->tail.low)
            MemcardSave(0, -1);
        DeleteMoby(moby);
        break;
    }
}
