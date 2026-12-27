#include "names.h"
#include "structs/cuboid.h"
/* Family F7: one body per level (L02, L05, L06, L10, L11, L12, L13, L15, L18, L22, L23), the
   same opcodes in each. Built with -malign-loops=2 (config/cflags.txt): see the print below. */
#include "common.h"
#include "globals/request_queue.h"
#include "enums/level.h"
#include "enums/game_mode.h"
#include "pvars/item_trigger.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/save.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/hero.h"


extern void STUB_printf(const char *, ...);

extern unsigned int g_scene_played_bits[];
extern unsigned char g_moby_group_flags[];
extern int g_current_map_index;
extern unsigned char g_map_visited_flags[] MACRO_ADDR;
extern int g_current_game_mode_l00;
extern char g_str_l00_zone_trigger_debug[];
extern int g_level_frame_count_l00;
extern Cuboid *g_cuboids_l00;
extern RequestQueue g_request_queue_l00;
extern short **g_zone_trigger_lists_by_map[];
extern char g_str_l00_trigger_zone_debug[];


/* Waits for the player to enter the trigger zone, checks the required items, and fires the linked actions. */
void trigger_l00_zone_update(Moby *moby)
{
    ItemTriggerVars *vars = moby->pvars;
    int changed, i, missing, fail;
    int changed_on_exit;

    /* States: 0 set up, 1 wait to be armed, 2 wait for the player in the zone, 3 wait for what
       was launched to finish, 4 hand out the rewards and retire. */
    switch (moby->state) {
    case 0:
        if ((vars->item != -1 && g_map_visited_flags[vars->item] != 0)
            || (moby->mission != 0xFF && (g_moby_group_flags[moby->mission + g_current_map_index * 16] & 0x80))) {
            DeleteMoby(moby);
            break;
        }
        moby_set_state(moby, 1, -1);
    case 1:
        if (vars->is_on == 0 && flag_is_third_pending_set(moby) == 0 && moby->command == 0)
            break;
        vars->is_on = 1;
        moby_set_state(moby, 2, -1);
    case 2:
        if (vars->is_on == 0) {
            moby_set_state(moby, 1, -1);
            break;
        }
        if (g_hero.state.current == HERO_STATE_VISIBOMB)
            break;
        if (g_hero.health.hp <= 0)
            break;
        if (g_current_game_mode_l00 != GAME_MODE_PLAY)
            break;
        if (vars->cuboid != -1 && IsPointInCuboid(g_hero.motion.pos, vars->cuboid) == 0)
            break;
        /* Queue every entry of this trigger's list for the current map; entries already flagged
           are skipped unless the quiet byte is set. */
        fail = 1;
        missing = 1;
        if (g_zone_trigger_lists_by_map[g_current_map_index] != 0 && g_zone_trigger_lists_by_map[g_current_map_index][vars->request_list] != 0) {
            for (i = 0; g_zone_trigger_lists_by_map[g_current_map_index][vars->request_list][i] != -1; i++) {
                int request = g_zone_trigger_lists_by_map[g_current_map_index][vars->request_list][i];

                missing = 0;
                if (vars->tail.b.repeats == 0) {
                    int bit = 1 << (request & 0x1F);
                    if (g_scene_played_bits[(unsigned int)request >> 2] & bit)
                        continue;
                }
                if (req_push_queue(&g_request_queue_l00, request) == 0 && i == 0) {
                    STUB_printf(g_str_l00_trigger_zone_debug, moby->oclass, moby->uid, g_current_map_index, vars->request_list, request);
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
                STUB_printf(g_str_l00_zone_trigger_debug, g_current_map_index, vars->request_list);
        } while (0);
        if (fail != 0) {
            vars->tail.b.has_request = 0;
            moby_set_state(moby, 4, -1);
            break;
        }
        vars->tail.b.has_request = 1;
        req_launch_queued(&g_request_queue_l00);
        if (g_level_frame_count_l00 < 5 || (g_current_map_index == LEVEL_NOTAK && vars->request_list == 0))
            game_set_slowdown_factor();
        moby_set_state(moby, 3, -1);
        break;
    case 3:
        if (game_is_either_mode_two() == 0) {
            if (vars->link != -1) {
                Cuboid *pose = &g_cuboids_l00[vars->link];
                hero_reset_position_and_direction(pose->position, pose->rotation, 0, 1);
            }
            moby_set_state(moby, 4, -1);
        }
        if (g_current_map_index != LEVEL_ARANOS_TUTORIAL)
            break;
        if (vars->item == -1)
            break;
        if (game_is_either_mode_two() != 0)
            break;
        changed = 0;
        if (vars->item != -1) {
            moby_mark_flag_and_append_to_list(vars->item);
            if (vars->item != 0x18)
                snd_play_indexed(vars->item);
            changed = 1;
        }
        if (moby->mission != 0xFF && !(g_moby_group_flags[moby->mission + g_current_map_index * 16] & 0x80)) {
            moby_mark_table_entry_flagged(moby->mission);
            changed = 1;
        }
        if (vars->count != 0 && (vars->tail.word & 0xFFFF0000)) {
            if (vars->link != -1) {
                Cuboid *pose = &g_cuboids_l00[vars->link];
                level_capture_checkpoint_state(pose->position, pose->rotation);
            } else
                level_capture_checkpoint_state((moby->position), (moby->rot));
        }
        if (vars->tail.low != -1)
            data_set_small_value_and_refresh(vars->tail.low, 1);
        else if (changed != 0 || vars->tail.b.has_request != 0)
            MemcardSave(0, -1);
        break;
    case 4:
        changed_on_exit = 0;
        if (vars->item != -1) {
            moby_mark_flag_and_append_to_list(vars->item);
            if (vars->item != 0x18)
                snd_play_indexed(vars->item);
            changed_on_exit = 1;
        }
        if (moby->mission != 0xFF && !(g_moby_group_flags[moby->mission + g_current_map_index * 16] & 0x80)) {
            moby_mark_table_entry_flagged(moby->mission);
            changed_on_exit = 1;
        }
        if (vars->count > 0 && (vars->tail.word & 0xFFFF0000)) {
            if (vars->link != -1) {
                Cuboid *pose = &g_cuboids_l00[vars->link];
                level_capture_checkpoint_state(pose->position, pose->rotation);
            } else
                level_capture_checkpoint_state(g_hero.motion.pos, g_hero.motion.rot);
        }
        if (vars->tail.low != -1)
            data_set_small_value_and_refresh(vars->tail.low, 1);
        else if ((changed_on_exit != 0 || vars->tail.b.has_request != 0) && vars->count != vars->tail.low)
            MemcardSave(0, -1);
        DeleteMoby(moby);
        break;
    }
}
