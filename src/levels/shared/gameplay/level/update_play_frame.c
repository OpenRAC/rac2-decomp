#include "common.h"
#include "enums/save_screen.h"
#include "enums/message_mode.h"
#include "enums/level.h"
#include "enums/game_mode.h"
#include "structs/usage_stat.h"
#include "structs/hero.h"
#include "enums/item_id.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "game/hero.h"
#include "game/particles.h"
#include "game/camera.h"
#include "game/moby.h"
#include "game/render.h"
#include "game/save.h"
#include "game/ui.h"
#include "structs/moby.h"
#include "structs/pad.h"
#include "game/system.h"

extern int g_current_game_mode_l00 MACRO_ADDR;
extern int g_pad_press_window MACRO_ADDR;
extern int g_spherical_world_l00 MACRO_ADDR;
extern int g_pad_device_idle_flag MACRO_ADDR;
extern int g_level_loop_count_l00 MACRO_ADDR;
extern int g_current_map_index MACRO_ADDR;
extern u32 g_frame_counter MACRO_ADDR;
extern int g_pickup_request_pending MACRO_ADDR;
extern UsageStat g_progress_statistics[];
extern unsigned char g_language_settings[] __attribute__((sda));
extern int g_save_menu_flags __attribute__((sda));
extern int g_notice_owner_l00 __attribute__((sda));
extern int g_hollow_world_l00 __attribute__((sda));
extern float g_black_fade_l00 __attribute__((sda));

/* The neighbouring stub in most programs; another function in six of them. */
extern unsigned int stub_return_zero_4_any_2(void);
extern void level_count_active_records(void);
extern void subtitle_update_state_machine(void);

/* Runs one frame of the game: checks button presses for death or pause menus and then runs the normal update steps. */
void update_play_frame(void)
{
    int blocked;
    int special;

    if (level_get_flag_b() && !game_mode_begin(GAME_MODE_MESSAGE, GAME_MODE_COMES_BACK, MESSAGE_MEMORY_CARD, 0, 0))
        return;
    if (!g_current_game_mode_l00 && (g_save_menu_flags & SAVE_FLAG_CARD_REMOVED) && !game_mode_begin(GAME_MODE_MESSAGE, GAME_MODE_COMES_BACK, MESSAGE_MEMORY_CARD, 0, 0))
        return;
    if (stub_return_zero_4_any_2())
        return;

    special = 0;
    blocked = g_hero.state.current != HERO_STATE_RIDE;
    if (g_hero.ship_moby) {
        int id = ((Moby *)g_hero.ship_moby)->oclass;
        if (id == MOBY_CLASS_GLIDER || id == MOBY_CLASS_RIDEABLE || id == MOBY_CLASS_MINING_VEHICLE || id == 0x10EE)
            special = 1;
    }
    blocked |= special;
    blocked = (blocked != 0);
    blocked |= level_is_mode_in_set() != 0;
    blocked |= level_is_tracked_object_of_selected_class(3) != 0;
    blocked |= level_is_special_mode_active() != 0;
    level_update_countdown_state_machine();

    if (PadPressedWithin(PAD_TRIANGLE, g_pad_press_window, 0) && g_level_loop_count_l00 >= 8) {
        if (g_hero.state.current != HERO_STATE_STAND_STILL && g_hero.items[0].switch_lock != 2 && g_hero.state.current != HERO_STATE_RIDE && blocked
            && g_hero.state.current != HERO_STATE_VISIBOMB && !g_current_game_mode_l00 && g_black_fade_l00 < 0.2f
            && g_hero.vehicle_mode < 2 && !g_notice_owner_l00 && g_language_settings[3]) {
            hud_request_open();
            if (hud_is_open_done()) {
                if (g_hero.vehicle_mode != HERO_AS_CLANK)
                    hero_update_button_hold_timers();
                if (!game_mode_begin(GAME_MODE_MESSAGE, GAME_MODE_COMES_BACK, MESSAGE_WEAPON_SELECT, 0, 0))
                    return;
            }
        }
    }

    if (!level_is_counter_positive()) {
        if ((g_pad_state.pressed & PAD_START) || g_pad_device_idle_flag) {
            if (g_level_loop_count_l00 < 8)
                goto normal;
            if (g_hero.state.current != HERO_STATE_STAND_STILL && (g_hero.items[0].switch_lock != 2 || g_hero.items[0].item_id == ITEM_WRENCH)) {
                if (blocked && !g_current_game_mode_l00) {
                    if (!game_mode_begin(GAME_MODE_MENU, GAME_MODE_COMES_BACK, 1, 0, 0)) {
                        level_set_global_setting_value(level_get_setting_value() != 0);
                        snd_play_from_global_bank(18, 0, 0);
                        return;
                    }
                }
            }
        }
    }
    if (g_level_loop_count_l00 >= 8 && (g_pad_state.pressed & (PAD_SELECT | PAD_R3))) {
        if (g_hero.state.control_mode != 22 && g_hero.state.current != HERO_STATE_STAND_STILL && blocked && g_hero.state.current != HERO_STATE_VISIBOMB
            && !g_current_game_mode_l00) {
            if (level_is_mode_in_set()) {
                if (level_run_mode_update_zero())
                    goto normal;
            }
            if (g_spherical_world_l00 && !g_hollow_world_l00) {
                if ((g_current_map_index == LEVEL_JAMMING_ARRAY || (g_hero.state.current != HERO_STATE_GIANT_CLANK_JUMP && g_hero.state.current != HERO_STATE_GIANT_CLANK_FALL))
                    && game_mode_begin(GAME_MODE_MESSAGE, GAME_MODE_COMES_BACK, MESSAGE_LOOK_AROUND, 0, 0)) {
                    if (g_progress_statistics[35].count < 0xFFFF)
                        g_progress_statistics[35].count++;
                }
                if (g_progress_statistics[35].last_time < g_frame_counter)
                    g_progress_statistics[35].last_time = g_frame_counter;
                g_progress_statistics[35].level_mask = (g_progress_statistics[35].level_mask | (1 << g_current_map_index)) | 0x80000000;
                return;
            }
            if (!game_mode_begin(GAME_MODE_MENU, GAME_MODE_COMES_BACK, 2, 0, 0)) {
                level_set_global_setting_value(level_get_setting_value() != 0);
                if (g_progress_statistics[9].count < 0xFFFF)
                    g_progress_statistics[9].count++;
                {
                    u32 tick = g_frame_counter;
                    if (g_progress_statistics[9].last_time < tick)
                        g_progress_statistics[9].last_time = tick;
                }
                g_progress_statistics[9].level_mask = (g_progress_statistics[9].level_mask | (1 << g_current_map_index)) | 0x80000000;
            }
            return;
        }
    }
normal:
    if (g_hero.state.current != HERO_STATE_VISIBOMB)
        hero_update_hit_streak_effect();
    if (g_pad_state.pressed & PAD_L3) {
        if (g_hero.state.current != HERO_STATE_VISIBOMB && g_hero.state.current != HERO_STATE_RIDE) {
            ui_show_meter_l00(360);
            module_call_table_handler(180);
        }
    }
    if (g_pickup_request_pending && !game_mode_begin(GAME_MODE_SPACE, GAME_MODE_COMES_BACK, 0, 0, 0)) {
        level_set_global_setting_value(level_get_setting_value() != 0);
        g_pickup_request_pending = 0;
    } else {
        game_reset_frame_counters();
        level_run_per_frame_passes();
        level_count_active_records();
        moby_update_visible_objects();
        snd_run_callbacks();
        hero_update_frame_2_l00();
        part_update_all();
        part_update_effect_slots_l00();
        cam_update_state();
        UpdateSoundVoices();
        UpdateLightingEnvironment();
        shadow_update_direction();
        hud_update_record_timers(1);
        level_run_callbacks();
        subtitle_update_state_machine();
        game_update_idle_frame_counters();
    }
}
