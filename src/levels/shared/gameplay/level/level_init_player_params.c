#include "common.h"
#include "enums/level.h"
#include "structs/hero.h"
#include "game/hero.h"
#include "game/moby.h"


extern s32 g_current_map_index[] __attribute__((sda));
extern s32 g_hero_aim_speed_start[] __attribute__((sda));
extern char g_pickup_entry_table[];

/* Install this level's player parameters and start the shared subsystems. */
void level_init_player_params(void)
{
    s32 special_level = g_current_map_index[0] == LEVEL_JAMMING_ARRAY;

    g_hero.capsule_top = 0.8f;
    g_hero.capsule_bottom = 0.7f;
    g_hero.capsule_radius = 0.45f;
    g_hero.capsule_top_target = 0.8f;
    g_hero.capsule_bottom_target = 0.7f;
    g_hero.anim_frame_rate = 1.0f;
    g_hero.vent_updraft = special_level;
    g_hero_aim_speed_start[0] = 0;
    g_hero.state.current = HERO_STATE_IDLE;
    hero_clear_queued_anim();
    hero_set_move_state_l22(HERO_STATE_IDLE, 1);
    trail_reset_slots();
    g_hero.giant_clank_weapon = g_pickup_entry_table;
}
