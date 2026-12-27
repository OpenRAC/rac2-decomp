#include "names.h"
#include "structs/cuboid.h"
/* trigger_l17_zone_update_pal, the PAL copy of trigger_l00_zone_update: the same C, where game_set_slowdown_factor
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
extern char g_str_l06_item_trigger_debug[];
extern int g_level_frame_count_l06;
extern Cuboid *g_cuboids_l06;
extern RequestQueue g_request_queue_l06;
extern short **g_item_trigger_entry_lists[];
extern char g_str_l06_item_trigger_debug_2[];


/* Waits for the player to enter the trigger zone, checks the required items, and fires the linked actions (PAL build). */
void trigger_l17_zone_update_pal(Moby *m)
{
    ItemTriggerVars *p = m->pvars;
    int notify, i, missing, fail;
    int played;

    switch (m->state) {
    case 0:
        if ((p->item != -1 && g_map_visited_flags[p->item] != 0)
            || (m->mission != 0xFF && (g_moby_group_flags[m->mission + g_current_map_index * 16] & 0x80))) {
            DeleteMoby(m);
            break;
        }
        moby_set_state(m, 1, -1);
    case 1:
        if (p->is_on == 0 && flag_is_third_pending_set(m) == 0 && m->command == 0)
            break;
        p->is_on = 1;
        moby_set_state(m, 2, -1);
    case 2:
        if (p->is_on == 0) {
            moby_set_state(m, 1, -1);
            break;
        }
        if (g_hero.state.current == HERO_STATE_VISIBOMB)
            break;
        if (g_hero.health.hp <= 0)
            break;
        if (g_current_game_mode_l06 != 0)
            break;
        if (p->cuboid != -1 && IsPointInCuboid(g_hero.motion.pos, p->cuboid) == 0)
            break;
        fail = 1;
        missing = 1;
        if (g_item_trigger_entry_lists[g_current_map_index] != 0 && g_item_trigger_entry_lists[g_current_map_index][p->request_list] != 0) {
            for (i = 0; g_item_trigger_entry_lists[g_current_map_index][p->request_list][i] != -1; i++) {
                int e = g_item_trigger_entry_lists[g_current_map_index][p->request_list][i];

                missing = 0;
                if (p->tail.b.repeats == 0) {
                    int bit = 1 << (e & 0x1F);
                    if (g_scene_played_bits[(unsigned int)e >> 2] & bit)
                        continue;
                }
                if (req_push_queue(&g_request_queue_l06, e) == 0 && i == 0) {
                    STUB_printf(g_str_l06_item_trigger_debug_2, m->oclass, m->uid, g_current_map_index, p->request_list, e);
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
                STUB_printf(g_str_l06_item_trigger_debug, g_current_map_index, p->request_list);
        } while (0);
        if (fail != 0) {
            p->tail.b.has_request = 0;
            moby_set_state(m, 4, -1);
            break;
        }
        p->tail.b.has_request = 1;
        req_launch_queued(&g_request_queue_l06);
        if (g_level_frame_count_l06 < 5 || (g_current_map_index == LEVEL_NOTAK && p->request_list == 0))
            game_set_slowdown_factor_pal();
        moby_set_state(m, 3, -1);
        break;
    case 3:
        if (game_is_either_mode_two() == 0) {
            if (p->link != -1) {
                Cuboid *o = &g_cuboids_l06[p->link];
                hero_reset_position_and_direction_pal(o->position, o->rotation, 0, 1);
            }
            moby_set_state(m, 4, -1);
        }
        if (g_current_map_index != LEVEL_ARANOS_TUTORIAL)
            break;
        if (p->item == -1)
            break;
        if (game_is_either_mode_two() != 0)
            break;
        notify = 0;
        if (p->item != -1) {
            moby_mark_flag_and_append_to_list(p->item);
            if (p->item != 0x18)
                snd_play_indexed_pal(p->item);
            notify = 1;
        }
        if (m->mission != 0xFF && !(g_moby_group_flags[m->mission + g_current_map_index * 16] & 0x80)) {
            moby_mark_table_entry_flagged(m->mission);
            notify = 1;
        }
        if (p->count != 0 && (p->tail.word & 0xFFFF0000)) {
            if (p->link != -1) {
                Cuboid *o = &g_cuboids_l06[p->link];
                level_capture_checkpoint_state(o->position, o->rotation);
            } else
                level_capture_checkpoint_state((m->position), (m->rot));
        }
        if (p->tail.low != -1)
            data_set_small_value_and_refresh(p->tail.low, 1);
        else if (notify != 0 || p->tail.b.has_request != 0)
            MemcardSave(0, -1);
        break;
    case 4:
        played = 0;
        if (p->item != -1) {
            moby_mark_flag_and_append_to_list(p->item);
            if (p->item != 0x18)
                snd_play_indexed_pal(p->item);
            played = 1;
        }
        if (m->mission != 0xFF && !(g_moby_group_flags[m->mission + g_current_map_index * 16] & 0x80)) {
            moby_mark_table_entry_flagged(m->mission);
            played = 1;
        }
        if (p->count > 0 && (p->tail.word & 0xFFFF0000)) {
            if (p->link != -1) {
                Cuboid *o = &g_cuboids_l06[p->link];
                level_capture_checkpoint_state(o->position, o->rotation);
            } else
                level_capture_checkpoint_state(g_hero.motion.pos, g_hero.motion.rot);
        }
        if (p->tail.low != -1)
            data_set_small_value_and_refresh(p->tail.low, 1);
        else if ((played != 0 || p->tail.b.has_request != 0) && p->count != p->tail.low)
            MemcardSave(0, -1);
        DeleteMoby(m);
        break;
    }
}
