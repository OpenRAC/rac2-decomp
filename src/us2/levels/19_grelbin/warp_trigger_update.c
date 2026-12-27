#include "common.h"
#include "structs/cuboid.h"
#include "globals/request_queue.h"
#include "enums/game_mode.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/hero.h"
#include "game/save.h"

#include "pvars/warp_trigger.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern int g_current_game_mode_l19 __attribute__((sda));
extern u8 g_warp_trigger_flags[] __attribute__((sda));
extern int g_weapon_wheel_slot_seven_l19[4] __attribute__((sda));
extern Cuboid *g_cuboids_l19[] __attribute__((sda));
extern int g_current_map_index[] __attribute__((sda));
extern u8 g_moby_group_flags[];
extern RequestQueue g_request_queue_l19;
extern void snd_play_indexed_us2(s32 a0);

/* Per-frame update for a warp trigger. When triggered it fades the screen and moves the hero to a linked spot (USA v2.00). */
void warp_trigger_update_us2(Moby *moby)
{
    WarpTriggerVars *vars = moby->pvars;
    u8 id;

    moby_reset_matching_effects(moby);
    switch (moby->state) {
    case 0:
        moby->collision = 0;
        moby->flags = (moby->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xEFFF;
        if (g_warp_trigger_flags[0] != 0) {
            DeleteMoby(moby);
        } else {
            moby_set_state(moby, 1, -1);
            moby_reset_vars_defaults(moby);
        }
        break;
    case 1:
        if (IsPointInCuboid(g_hero.motion.pos, vars->cuboid_index) != 0) {
            if (req_push_queue(&g_request_queue_l19, 0x96) != 0) {
                req_push_queue(&g_request_queue_l19, 0x14);
                req_push_queue(&g_request_queue_l19, 0x97);
                level_apply_index_for_key(moby);
                req_launch_queued(&g_request_queue_l19);
                moby_set_state(moby, 2, -1);
            }
        }
        break;
    case 2:
        g_weapon_wheel_slot_seven_l19[1] = 1;
        if (g_current_game_mode_l19 == GAME_MODE_CUTSCENE) {
            moby->in_view = 0;
            moby->flags |= MOBY_HIDDEN;
        }
        if (game_is_either_mode_two() == 0) {
            g_weapon_wheel_slot_seven_l19[1] = 0;
            moby_mark_flag_and_append_to_list(0x14);
            snd_play_indexed_us2(0x14);
            hero_reset_position_and_direction(g_cuboids_l19[0][vars->cuboid_index].position,
                        g_cuboids_l19[0][vars->cuboid_index].rotation, 0, 1);
            moby->flags &= ~MOBY_HIDDEN;
            moby->in_view = 1;
            if (moby->mission != MISSION_NONE) {
                id = moby->mission;
                if ((g_moby_group_flags[id + (g_current_map_index[0] << 4)] & 0x80) == 0)
                    moby_mark_table_entry_flagged(id);
                level_capture_checkpoint_state(g_hero.motion.pos, g_hero.motion.rot);
                MemcardSave(0, -1);
            } else {
                MemcardSave(0, -1);
            }
            DeleteMoby(moby);
        }
        break;
    }
}
