#include "common.h"
#include "structs/hero.h"


extern s32 g_current_map_index[] __attribute__((sda));
extern s32 g_hero_aim_speed_start[] __attribute__((sda));
extern char g_pickup_entry_table[];
extern void hero_clear_queued_anim(void);
extern s32 hero_l22_set_move_state(s32, s32);
extern void trail_reset_slots(void);

/* Install this level's player parameters and start the shared subsystems. */
void level_init_player_params(void)
{
    s32 special_level = g_current_map_index[0] == 0x1A;
    Hero *state = &g_hero;

    state->capsule_top = 0.8f;
    state->capsule_bottom = 0.7f;
    state->capsule_radius = 0.45f;
    state->capsule_top_target = 0.8f;
    state->capsule_bottom_target = 0.7f;
    state->anim_frame_rate = 1.0f;
    state->vent_updraft = special_level;
    g_hero_aim_speed_start[0] = 0;
    state->state.current = HERO_STATE_IDLE;
    hero_clear_queued_anim();
    hero_l22_set_move_state(HERO_STATE_IDLE, 1);
    trail_reset_slots();
    state->giant_clank_weapon = g_pickup_entry_table;
}
