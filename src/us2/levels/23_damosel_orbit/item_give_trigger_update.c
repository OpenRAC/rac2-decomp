#include "names.h"
/* item_l23_give_trigger_update_us2, the USA v2.00 copy of item_l23_give_trigger_update: the same C, where rename snd_play_indexed becomes snd_play_indexed_us2. */
/* Family F7: one body per level (L02, L05, L06, L10, L11, L12, L13, L15, L18, L22, L23), the
   same opcodes in each. Built with -malign-loops=2 (config/cflags.txt): see the print below. */
#include "common.h"
#include "enums/level.h"
#include "pvars/item_trigger.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/save.h"
#include "game/math.h"
#include "game/hero.h"


extern void STUB_printf(const char *, ...);
extern void snd_play_indexed_us2(int);

extern unsigned int g_scene_played_bits[];
extern unsigned char g_moby_group_flags[];
extern int g_current_map_index;
extern unsigned char g_map_visited_flags[] MACRO_ADDR;
extern int g_hero_contact_push_flag;
extern char g_str_l23_item_give_trigger_debug[];
extern int g_frame_l23_counter;
extern char *g_trigger_l23_link_table;
extern char g_give_trigger_request_queue[];
extern short **g_give_trigger_item_lists[];
extern char g_str_give_trigger_debug[];


/* Updates a trigger that waits for the hero, checks its requirements, then gives out its item, message or event and removes itself (USA v2.00). */
void item_l23_give_trigger_update_us2(Moby *trigger)
{
    ItemTriggerVars *vars = trigger->pvars;
    int notify, i, missing, fail;
    int played;

    switch (trigger->state) {
    case 0:
        if ((vars->item != -1 && g_map_visited_flags[vars->item] != 0)
            || (trigger->mission != 0xFF && (g_moby_group_flags[trigger->mission + g_current_map_index * 16] & 0x80))) {
            DeleteMoby(trigger);
            break;
        }
        moby_set_state(trigger, 1, -1);
    case 1:
        if (vars->is_on == 0 && flag_is_third_pending_set(trigger) == 0 && trigger->command == 0)
            break;
        vars->is_on = 1;
        moby_set_state(trigger, 2, -1);
    case 2:
        if (vars->is_on == 0) {
            moby_set_state(trigger, 1, -1);
            break;
        }
        if (g_hero.state.current == HERO_STATE_VISIBOMB)
            break;
        if (g_hero.health.hp <= 0)
            break;
        if (g_hero_contact_push_flag != 0)
            break;
        if (vars->cuboid != -1 && IsPointInCuboid(g_hero.motion.pos, vars->cuboid) == 0)
            break;
        fail = 1;
        missing = 1;
        if (g_give_trigger_item_lists[g_current_map_index] != 0 && g_give_trigger_item_lists[g_current_map_index][vars->request_list] != 0) {
            for (i = 0; g_give_trigger_item_lists[g_current_map_index][vars->request_list][i] != -1; i++) {
                int msg_id = g_give_trigger_item_lists[g_current_map_index][vars->request_list][i];

                missing = 0;
                if (vars->tail.b.repeats == 0) {
                    int bit = 1 << (msg_id & 0x1F);
                    if (g_scene_played_bits[(unsigned int)msg_id >> 2] & bit)
                        continue;
                }
                if (req_push_queue(g_give_trigger_request_queue, msg_id) == 0 && i == 0) {
                    STUB_printf(g_str_give_trigger_debug, trigger->oclass, trigger->uid, g_current_map_index, vars->request_list, msg_id);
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
                STUB_printf(g_str_l23_item_give_trigger_debug, g_current_map_index, vars->request_list);
        } while (0);
        if (fail != 0) {
            vars->tail.b.has_request = 0;
            moby_set_state(trigger, 4, -1);
            break;
        }
        vars->tail.b.has_request = 1;
        req_launch_queued(g_give_trigger_request_queue);
        if (g_frame_l23_counter < 5 || (g_current_map_index == LEVEL_NOTAK && vars->request_list == 0))
            game_set_slowdown_factor();
        moby_set_state(trigger, 3, -1);
        break;
    case 3:
        if (game_is_either_mode_two() == 0) {
            if (vars->link != -1) {
                char *link_moby = g_trigger_l23_link_table + (vars->link << 7);
                hero_reset_position_and_direction(link_moby + 0x30, link_moby + 0x70, 0, 1);
            }
            moby_set_state(trigger, 4, -1);
        }
        if (g_current_map_index != LEVEL_ARANOS_TUTORIAL)
            break;
        if (vars->item == -1)
            break;
        if (game_is_either_mode_two() != 0)
            break;
        notify = 0;
        if (vars->item != -1) {
            moby_mark_flag_and_append_to_list(vars->item);
            if (vars->item != 0x18)
                snd_play_indexed_us2(vars->item);
            notify = 1;
        }
        if (trigger->mission != 0xFF && !(g_moby_group_flags[trigger->mission + g_current_map_index * 16] & 0x80)) {
            moby_mark_table_entry_flagged(trigger->mission);
            notify = 1;
        }
        if (vars->count != 0 && (vars->tail.word & 0xFFFF0000)) {
            if (vars->link != -1) {
                char *link_moby = g_trigger_l23_link_table + (vars->link << 7);
                level_capture_checkpoint_state(link_moby + 0x30, link_moby + 0x70);
            } else
                level_capture_checkpoint_state(((char *)trigger->position), ((char *)trigger->rot));
        }
        if (vars->tail.low != -1)
            data_set_small_value_and_refresh(vars->tail.low, 1);
        else if (notify != 0 || vars->tail.b.has_request != 0)
            MemcardSave(0, -1);
        break;
    case 4:
        played = 0;
        if (vars->item != -1) {
            moby_mark_flag_and_append_to_list(vars->item);
            if (vars->item != 0x18)
                snd_play_indexed_us2(vars->item);
            played = 1;
        }
        if (trigger->mission != 0xFF && !(g_moby_group_flags[trigger->mission + g_current_map_index * 16] & 0x80)) {
            moby_mark_table_entry_flagged(trigger->mission);
            played = 1;
        }
        if (vars->count > 0 && (vars->tail.word & 0xFFFF0000)) {
            if (vars->link != -1) {
                char *link_moby = g_trigger_l23_link_table + (vars->link << 7);
                level_capture_checkpoint_state(link_moby + 0x30, link_moby + 0x70);
            } else
                level_capture_checkpoint_state(g_hero.motion.pos, g_hero.motion.rot);
        }
        if (vars->tail.low != -1)
            data_set_small_value_and_refresh(vars->tail.low, 1);
        else if ((played != 0 || vars->tail.b.has_request != 0) && vars->count != vars->tail.low)
            MemcardSave(0, -1);
        DeleteMoby(trigger);
        break;
    }
}
