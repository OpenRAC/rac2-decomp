#include "common.h"
#include "enums/text_id_pal.h"
#include "missions.h"
#include "enums/progress_flag.h"
#include "globals/request_queue.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/math.h"

#include "enums/level.h"
#include "structs/pad.h"
#include "pvars/portal.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern unsigned char g_game_flag_table[0x100];
extern Moby *g_moby_pool_start_l02 __attribute__((sda));
extern int g_current_map_index[] __attribute__((sda));
extern unsigned char g_saved_mission_flags[];
extern unsigned char g_game_flag_table[];
extern unsigned char g_map_visited_flags[] __attribute__((sda));
extern RequestQueue g_request_queue_l02;
extern void anim_start_blended_pal(void *, int, int, int);
extern void part_start_record_effect_by_index_pal(int, int);
extern void snd_play_indexed_pal(int);

/* Update for a portal moby. On the first frame it sets up its look and level link; later it sends the hero to the linked level when they step into it (USA v2.00). */
void portal_update_pal(Moby *obj) {
    PortalVars *vars = obj->pvars;
    float delta[4];
    int dest_level;

    switch (obj->state) {
    case 0: {
        int level_row;
        if (obj->next_seq != 2) anim_start_blended_pal(obj, 2, 0, 1);
        moby_set_state(obj, 1, -1);
        obj->update_dist = 255;
        if (g_current_map_index[0] == LEVEL_JAMMING_ARRAY) obj->draw_dist = 255;
        qcopy(vars->start_position, obj->position);
        qcopy(vars->start_rotation, obj->rot);
        level_row = g_current_map_index[0] << 4;
        vars->is_done = g_saved_mission_flags[obj->mission + level_row] >> 7;
        if (g_saved_mission_flags[obj->mission + level_row] & 0x80) {
            if (vars->linked_moby) moby_switch(&g_moby_pool_start_l02[vars->linked_moby], 1);
        }
        if (g_current_map_index[0] == LEVEL_MAKTAR_NEBULA && g_game_flag_table[PROGRESS_SHIP_ARRIVAL_SCENE] == 26) {
            state_set_flag_one();
            g_game_flag_table[PROGRESS_SHIP_ARRIVAL_SCENE] = 1;
            part_start_record_effect_by_index_pal(vars->first_record, vars->second_record);
            level_capture_checkpoint_state(g_hero.motion.pos, g_hero.motion.rot);
            if (g_map_visited_flags[4] && !g_game_flag_table[PROGRESS_MAKTAR_LINE_PLAYED]) {
                g_game_flag_table[PROGRESS_MAKTAR_LINE_PLAYED] = 1;
                snd_play_indexed_pal(4);
            }
        }
    }
    case 1:
        if (g_hero.ground_moby == obj && g_hero.grounded_frames) {
            FastVecSub(delta, g_hero.motion.pos, obj->position);
            vec_transform_by_object_or_given(obj, delta, delta, 0);
            if (delta[2] < -0.6f) {
                int currentLevel;
                currentLevel = g_current_map_index[0];
                g_hero.jump_lock_timer = 2;
                dest_level = 2;
                if (currentLevel == LEVEL_JAMMING_ARRAY) {
                    TryClaimNotice(8, TEXT_RETURN_TO_THE_MEGACORP_SPACE_CASINO, 1);
                } else {
                    TryClaimNotice(8, MISSION_IS_DONE_ON(currentLevel, obj->mission) ? 0x131F : 0x1302, 1);
                    dest_level = 26;
                }
                if (g_pad_state.pressed & PAD_TRIANGLE) {
                    level_capture_checkpoint_state(g_hero.motion.pos, g_hero.motion.rot);
                    level_leave_for(dest_level, 1);
                    if (dest_level == 26) g_game_flag_table[PROGRESS_JAMMING_ARRAY_FOUND] = 1;
                }
            }
        }
        if (g_current_map_index[0] == LEVEL_JAMMING_ARRAY && (g_saved_mission_flags[0x1a0 + obj->mission] & 0x80)) {
            if (g_map_visited_flags[4]) return;
            if (req_push_queue(&g_request_queue_l02, 0xa7)) {
                req_push_queue(&g_request_queue_l02, 4);
                req_push_queue(&g_request_queue_l02, 0xa8);
                req_launch_queued(&g_request_queue_l02);
                cutscene_set_end_callback(moby_call_helper_two_one, obj);
                g_hero.vent_updraft = 0;
                level_set_visited(4);
                moby_set_state(obj, 3, -1);
            }
        }
        break;
    }
}
