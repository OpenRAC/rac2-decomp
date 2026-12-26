#include "common.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/hero.h"
#include "game/collision.h"
#include "game/save.h"
/* activation_trigger_update_us2, the USA v2.00 copy of activation_trigger_update: the same C, where the
   hero_reset_position_and_direction argument 0x6F becomes -1, case 4 tests before MemcardSave, and
   snd_play_indexed and SetHeroMoveState become snd_play_indexed_us2 and ref_US2_L01_0040153C_00
   (SetHeroMoveState_us2 in level 1, hero_l08_set_move_state_us2 in level 8). */
#include "enums/level.h"
#include "pvars/activation_trigger.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern int g_current_map_index __attribute__((sda));

extern void STUB_printf(void *, int);
extern void snd_play_indexed_us2(int);
extern void ref_US2_L01_0040153C_00(int, int);
extern unsigned char g_moby_group_flags[];

/* Level data, at another address in each level that has this function. The trigger flag is
   read at an offset from its owner: retail never moves it into a delay slot. */
extern int g_activation_trigger_scene_flags[] __attribute__((sda));
extern char g_str_activation_trigger_no_region[];
extern char ref_L01_003FFFE8_02[];
extern char g_str_activation_trigger_no_scene_chunk[];
extern char g_str_activation_trigger_no_group[];
extern char *g_activation_trigger_cuboid_table __attribute__((sda));
extern char g_activation_trigger_request_queue[];
extern int g_activation_trigger_scene_launched __attribute__((sda));

/* a trigger moby: reports bad setup, waits to be activated, plays its effects and removes itself */
void activation_trigger_update_us2(Moby *moby)
{
    ActivationTriggerVars *vars = moby->pvars;
    int active;

    switch (moby->state) {
    case 0:
        if (vars->cuboid == -1)
            STUB_printf(g_str_activation_trigger_no_region, moby->uid);
        if (vars->unk_04 == -1)
            STUB_printf(ref_L01_003FFFE8_02, moby->uid);
        if (vars->scene == -1)
            STUB_printf(g_str_activation_trigger_no_scene_chunk, moby->uid);
        if (moby->mission != MISSION_NONE) {
            if (g_moby_group_flags[moby->mission + (g_current_map_index << 4)] & 128) {
                DeleteMoby(moby);
                break;
            }
        } else
            STUB_printf(g_str_activation_trigger_no_group, moby->uid);
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        active = 0;
        if (moby->command ||
            (vars->cuboid != -1 && coll_point_inside_region(g_hero.motion.pos, vars->cuboid) &&
             (vars->works_in_air || g_hero.grounded_frames)))
            active = 1;
        if (active) {
            int ready;

            moby->update_dist = 255;
            FadeToBlack(20);
            if (vars->target_cuboid != -1) {
                char *p = g_activation_trigger_cuboid_table + (vars->target_cuboid << 7);

                hero_reset_position_and_direction(p + 0x30, p + 0x70, -1, 1);
            }
            if (vars->scene != -1)
                load_scene_chunk(vars->scene, 0);
            ready = 1;
            if (g_current_map_index == LEVEL_TABORA && vars->unk_04 == 0) {
                if (req_push_queue(g_activation_trigger_request_queue, 0x57)) {
                    req_push_queue(g_activation_trigger_request_queue, 9);
                    req_push_queue(g_activation_trigger_request_queue, 0x58);
                    req_launch_queued(g_activation_trigger_request_queue);
                    game_set_slowdown_factor();
                    g_activation_trigger_scene_launched = 1;
                } else
                    ready = 0;
            }
            if (ready)
                moby_set_state(moby, 3, -1);
        }
        break;
    case 3:
        g_activation_trigger_scene_flags[1] = 1;
        if (!game_is_either_mode_two()) {
            g_activation_trigger_scene_flags[1] = 0;
            if (vars->unk_06 != -1) {
                moby_mark_flag_and_append_to_list(vars->unk_06);
                snd_play_indexed_us2(vars->unk_06);
            }
            moby_set_state(moby, 4, -1);
        }
        break;
    case 4:
        if (moby->mission != MISSION_NONE) {
            int n = moby->mission;

            if (!(g_moby_group_flags[n + (g_current_map_index << 4)] & 128)) {
                moby_mark_table_entry_flagged(n);
                level_capture_checkpoint_state(moby->position, moby->rot);
            }
        }
        hero_start_move_state_walk_or_run(0);
        ref_US2_L01_0040153C_00(0, 1);
        script_queue_keyed_request(vars->request_key, vars->request);
        if (moby->mission != MISSION_NONE || vars->unk_06 != -1)
            MemcardSave(0, -1);
        DeleteMoby(moby);
        break;
    }
}
