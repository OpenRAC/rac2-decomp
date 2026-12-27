#include "names.h"
#include "structs/cuboid.h"
/* item_reward_trigger_update_us2, the v2.00 copy of item_reward_trigger_update: the same C, where stub_empty_14 becomes
 * stub_empty_15 and snd_play_indexed becomes snd_play_indexed_us2. */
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
#include "game/render.h"


extern void STUB_printf(const char *, ...);
extern void snd_play_indexed_us2(int);

extern unsigned int g_scene_played_bits[];
extern unsigned char g_moby_group_flags[];
extern int g_current_map_index;
extern unsigned char g_map_visited_flags[] MACRO_ADDR;
extern int g_current_game_mode;
extern char g_str_item_reward_trigger_debug[];
extern int g_level_frame_count;
extern Cuboid *g_cuboids;
extern RequestQueue g_request_queue;
extern short **g_item_reward_tables[];
extern char g_str_reward_trigger_debug[];


/* Runs a reward trigger: when the hero enters its box it queues the item rewards, sets off the movie, marks the item and group as collected and saves the game (v2.00 copy). */
void item_reward_trigger_update_us2(Moby *moby)
{
    ItemTriggerVars *vars = moby->pvars;
    int notify, i, missing, fail;
    int played;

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
        if (g_current_game_mode != GAME_MODE_PLAY)
            break;
        if (vars->cuboid != -1 && IsPointInCuboid(g_hero.motion.pos, vars->cuboid) == 0)
            break;
        fail = 1;
        missing = 1;
        if (g_item_reward_tables[g_current_map_index] != 0 && g_item_reward_tables[g_current_map_index][vars->request_list] != 0) {
            for (i = 0; g_item_reward_tables[g_current_map_index][vars->request_list][i] != -1; i++) {
                int reward_item = g_item_reward_tables[g_current_map_index][vars->request_list][i];

                missing = 0;
                if (vars->tail.b.repeats == 0) {
                    int bit = 1 << (reward_item & 0x1F);
                    if (g_scene_played_bits[(unsigned int)reward_item >> 2] & bit)
                        continue;
                }
                if (req_push_queue(&g_request_queue, reward_item) == 0 && i == 0) {
                    STUB_printf(g_str_reward_trigger_debug, moby->oclass, moby->uid, g_current_map_index, vars->request_list, reward_item);
                    return;
                }
                fail = 0;
            }
            /* Retail allocates missing ahead of fail, which takes a fourth reference to it.
               This test supplies one and leaves no word: played is dead on this path, so
               flow deletes the arm and jump2 deletes the emptied test. It is not `!= 0`
               because thread_jumps would then send it past the test below and keep it. */
            if (missing > 0)
                played = vars->item + 1;
        }
        if (missing != 0)
            STUB_printf(g_str_item_reward_trigger_debug, g_current_map_index, vars->request_list);
        if (fail != 0) {
            vars->tail.b.has_request = 0;
            moby_set_state(moby, 4, -1);
            break;
        }
        vars->tail.b.has_request = 1;
        req_launch_queued(&g_request_queue);
        if (g_level_frame_count < 5 || (g_current_map_index == LEVEL_NOTAK && vars->request_list == 0))
            game_set_slowdown_factor();
        moby_set_state(moby, 3, -1);
        break;
    case 3:
        if (game_is_either_mode_two() == 0) {
            if (vars->link != -1) {
                Cuboid *record = &g_cuboids[vars->link];
                stub_empty_14(record->position, record->rotation, 0, 1);
            }
            moby_set_state(moby, 4, -1);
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
        if (moby->mission != 0xFF && !(g_moby_group_flags[moby->mission + g_current_map_index * 16] & 0x80)) {
            moby_mark_table_entry_flagged(moby->mission);
            notify = 1;
        }
        if (vars->count != 0 && (vars->tail.word & 0xFFFF0000)) {
            if (vars->link != -1) {
                Cuboid *record = &g_cuboids[vars->link];
                level_capture_checkpoint_state(record->position, record->rotation);
            } else
                level_capture_checkpoint_state((moby->position), (moby->rot));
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
        if (moby->mission != 0xFF && !(g_moby_group_flags[moby->mission + g_current_map_index * 16] & 0x80)) {
            moby_mark_table_entry_flagged(moby->mission);
            played = 1;
        }
        if (vars->count > 0 && (vars->tail.word & 0xFFFF0000)) {
            if (vars->link != -1) {
                Cuboid *record = &g_cuboids[vars->link];
                level_capture_checkpoint_state(record->position, record->rotation);
            } else
                level_capture_checkpoint_state(g_hero.motion.pos, g_hero.motion.rot);
        }
        if (vars->tail.low != -1)
            data_set_small_value_and_refresh(vars->tail.low, 1);
        else if ((played != 0 || vars->tail.b.has_request != 0) && vars->count != vars->tail.low)
            MemcardSave(0, -1);
        DeleteMoby(moby);
        break;
    }
}
