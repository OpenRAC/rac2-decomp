#include "common.h"
#include "structs/music.h"
#include "units.h"
#include "pal_frames.h"
#include "enums/level.h"
#include "structs/draw.h"
#include "structs/gs_packet.h"
#include "enums/game_mode.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/save.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/text.h"
#include "game/ui.h"
#include "structs/usage_stat.h"
#include "globals/hero_moby_default.h"

/* RunLevelLoop_pal, the PAL copy of RunLevelLoop (RunLevelLoop): the same C, where the
 * release's own callees take their func_PAL_ names, the g_transition_force_flag_l00 reload 30 becomes 25, and
 * g_frame_counter is scaled to 50 Hz, ((s32)(x) * 5 + 2) / 6, in both maximum tests and their stores.
 * Clears level state, restores its settings and services frames until loading ends. A -G8 unit of
 * its own. In the loop header the plain `sd` of g_timer_base_count and then the volatile T1_COUNT
 * (0x10000800) clear come just before the first jal; the compiler's default set-side volatile rule
 * (GCC 2.95's) leaves that slot empty, as retail does, where the EE tree's rule fills it with the
 * clear of the frame accumulator (docs/COMPILER-NOTES.md).
 * T1_COUNT (include/common.h) is the EE timer 1 count register, 0x10000800. */
#include "structs/memcard.h"
#include "structs/weapon_row.h"
#include "structs/hero.h"
#include "enums/item_id.h"
#include "structs/checkpoint.h"

extern unsigned char g_level_bss_end_marker[];
extern const char g_str_debug_message[];
extern int g_current_game_mode_l00[] __attribute__((sda));
extern int g_previous_l00_game_mode, g_requested_game_mode_l00;
extern int g_level_is_over_l00, g_call_counter;
extern int g_level_loop_count_l00[] __attribute__((sda));
extern int g_mode_change_flag_l00[] __attribute__((sda));
extern int g_play_frame_count_l00[] __attribute__((sda));
extern int g_transition_force_flag_l00[] __attribute__((sda));
extern int D_L00_001B1680_1 NOT_SDA;
extern int g_last_map_index_l00;
extern float g_frame_time_scale_l00;
extern short g_budget_blocked_flag NOT_SDA;
extern int g_iop_block_table, g_current_weapon_channel;
extern short g_current_texture_pack;
extern unsigned int g_equipment_bits;
extern HeroMobyDefault g_hero_moby_default;
extern int g_arena_state_flag, g_current_map_index, g_menu_choice_table, g_current_item_slot;
extern unsigned char g_skill_point_zone_flag;
extern unsigned char g_map_unlocked_flags[] __attribute__((sda));
extern unsigned char g_level_event_flag_2 NOT_SDA;
extern unsigned char g_map_event_flag_a NOT_SDA, g_map_event_flag_b NOT_SDA, g_previous_map_index NOT_SDA;
extern unsigned int g_frame_counter;
extern UsageStat g_statistics_table[];
extern unsigned char g_gfx_rpc_client[] __attribute__((sda));
extern long g_timer_base_count MACRO_ADDR;
extern unsigned short g_hero_busy_flag_2 NOT_SDA;
extern struct { char reserved00[0x84]; unsigned short resume; } g_subtitle_history;
extern int g_save_menu_screen, g_save_menu_flags, g_is_pal_video;
extern int g_slow_frame_state __attribute__((sda));
extern int g_slow_frame_count __attribute__((sda));
extern CheckpointState g_level_l00_checkpoint;
extern unsigned char g_map_occlusion_data[];

/* The callees' prototypes, as their definitions in src/ declare them. */
extern void STUB_printf(const char *, ...);
extern void gfx_reset_buffer_slot_table(void), level_init_systems(void);
extern void tex_load_pack_to_vram_pal(int), LoadPackSingleTexture_pal(int), LoadDiscTableTexture_pal(int), load_disc_table_entry_for_draw_pal(int);
extern int LoadLevelArchiveResources_pal(int, int);
extern void map_setup_screen_pal(void), InitializeHudSlotsAndBuffers(void), level_init_callbacks_pal(void);
extern void menu_reset_slots(void);
extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);
extern void game_mode_apply_request_pal(void);
extern short snd_pump_music_and_disc_read_pal(int);
extern void gfx_process_screen_copy_regions(void), VU1_sendChain(void), VU1_swapChain(void);
extern void PutDrawBufferSmall(void), gfx_append_gs_packet_tag_b(void), gfx_append_draw_list_header(void);
extern void pad_poll_ports_pal(void), update_play_frame_pal(void), draw_play_frame_pal(void);
extern void update_weapon_upgrade_frame_pal(void), draw_weapon_upgrade_frame_pal(void);
extern void update_puzzle_frame_pal(void), draw_puzzle_frame_pal(void);
extern void mpeg_play_movie_pal(void), cutscene_update_frame_pal(void), gfx_render_frame_all_layers_pal(void), DrawLetterboxBars(void);
extern void menu_update_pause_pal(void), gfx_call_engine_routine_zero_pal(void), UpdateModalState_pal(void), gfx_render_frame_extra_layers_pal(void);
extern void update_purchase_menu_and_preview_pal(void), shop_draw_purchase_menu_scene_pal(void), transition_draw_background_pal(void);
extern int update_playback_scene_pal(void);
extern void level_call_seq_update_disc_player_pal(void), level_call_text_draw_screen_wipe_pal(void);
extern void level_decrement_counter_clamped(void), actuator_update(void);
extern void mc_update_state_pal(void), SetupGifPaging(int);
extern void VU1_addGSregister(unsigned int, unsigned long long);
/* Retail returns the full 64-bit texture descriptor in v0. */
extern unsigned long long GetFrameTexture(int);
extern void DrawRotatedSprite(int, int, long long, float, float, float, float, float);
extern void VU1_syncChain(unsigned long);
extern int sceGsSyncV(int);
extern void counter_count_calls_bump(void), ResetGsRegistersPr(void), VU1_initChain(void);
extern void pad_reset_input_state(int), RunLevelTransition_pal(void);

/* Clears level state, restores its settings and services frames until loading ends. */
void RunLevelLoop_pal(void)
{
    int i, allowed, old_mode, flush, extra, limit, ticks, sound, period;
    float sprite_size;
    float elapsed, angle;
    if (!(((unsigned int)g_level_bss_end_marker - (unsigned int)&D_L00_001B1680_1) & 15) && !((unsigned int)&D_L00_001B1680_1 & 15)) {
        FastMemZero16(&D_L00_001B1680_1, (unsigned int)g_level_bss_end_marker - (unsigned int)&D_L00_001B1680_1);
    } else {
        STUB_printf(g_str_debug_message);
        for (i = 0; i < (int)((unsigned int)g_level_bss_end_marker - (unsigned int)&D_L00_001B1680_1); i++) ((unsigned char *)&D_L00_001B1680_1)[i] = 0;
    }
    gfx_reset_buffer_slot_table();
    g_current_game_mode_l00[0] = GAME_MODE_PLAY;
    g_requested_game_mode_l00 = -2;
    g_previous_l00_game_mode = 0;
    g_level_loop_count_l00[0] = 0;
    level_init_systems();
    if (g_iop_block_table != g_current_texture_pack) tex_load_pack_to_vram_pal(g_current_texture_pack);
    {
        int weapon = g_item_slot_to_record[ITEM_WRENCH];
        if (g_current_weapon_channel != (&g_weapon_table_l00[weapon])->level)
            LoadPackSingleTexture_pal((&g_weapon_table_l00[weapon])->level);
    }
    {
        int output = (g_equipment_bits >> 16) & 31;
        if (g_hero_moby_default.audio != output) LoadDiscTableTexture_pal(output);
    }
    if (g_hero_moby_default.format != (g_equipment_bits & 3)) load_disc_table_entry_for_draw_pal(g_equipment_bits & 3);
    if (!(&g_weapon_table_l00[g_item_slot_to_record[g_hero.items[0].item_id]])->is_weapon) moby_handle_request_slot_state(10);
    LoadLevelArchiveResources_pal(1, 0);
    map_setup_screen_pal();
    InitializeHudSlotsAndBuffers();
    level_init_callbacks_pal();
    menu_reset_slots();
    g_hero_moby_default.active = 1;
    if (g_hero_moby_default.reset) g_hero_moby_default.reset = 0;
    allowed = 1;
    if (g_hero_moby_default.skip || g_arena_state_flag
        || g_current_map_index == LEVEL_ARANOS_TUTORIAL || g_current_map_index == LEVEL_FELTZIN_SYSTEM || g_current_map_index == LEVEL_HRUGIS_CLOUD || g_current_map_index == LEVEL_GORN
        || (g_current_map_index > 20 && g_current_map_index != LEVEL_SHIP_SHACK)
        || (g_current_map_index == LEVEL_BARLOW && g_skill_point_zone_flag && !g_map_event_flag_a)
        || (g_current_map_index == LEVEL_DOBBO && g_map_event_flag_b)
        || (g_current_map_index == LEVEL_ARANOS_PRISON && !g_level_event_flag_2))
        allowed = 0;
    if (allowed && g_hero_moby_default.flag) game_mode_begin(GAME_MODE_SPACE, GAME_MODE_COMES_BACK, 6, 0, 0);
    g_hero_moby_default.skip = 0;
    g_arena_state_flag = 0;
    FadeToBlack(4);
    g_play_frame_count_l00[0] = 0;
    snd_start_music_stream_no_loop(0, 1, 1024);
    music_Pause(0);
    if (g_current_map_index < 28 && !g_map_unlocked_flags[g_current_map_index]) g_map_unlocked_flags[g_current_map_index] = 1;
    if (g_statistics_table[g_current_map_index].count < 65535) g_statistics_table[g_current_map_index].count++;
    if (PAL_FRAMES(g_frame_counter) > g_statistics_table[g_current_map_index].last_time)
        g_statistics_table[g_current_map_index].last_time = PAL_FRAMES(g_frame_counter);
    g_statistics_table[g_current_map_index].level_mask = g_statistics_table[g_current_map_index].level_mask | (1 << g_current_map_index) | 0x80000000;
    snd_hold_command_batches();
    sceSifCallRpc(g_gfx_rpc_client, 3, 0, 0, 0, 0, 0, 0, 0);
    game_mode_apply_request_pal();
    if (!g_current_game_mode_l00[0]) music_Unpause();
    snd_pump_music_and_disc_read_pal(1);
    LoadClassIntoFreeCacheSlot((&g_weapon_table_l00[g_item_slot_to_record[g_menu_choice_table]])->moby_class[0]);
    snd_pump_music_and_disc_read_pal(1);
    LoadClassIntoFreeCacheSlot((&g_weapon_table_l00[g_item_slot_to_record[g_current_item_slot]])->moby_class[0]);
    snd_pump_music_and_disc_read_pal(1);
    while (!g_level_is_over_l00) {
        g_mode_change_flag_l00[0] = 0;
        flush = 0;
        extra = 0;
        g_timer_base_count += T1_COUNT;
        T1_COUNT = 0;
        gfx_process_screen_copy_regions();
        VU1_sendChain();
        VU1_swapChain();
        PutDrawBufferSmall();
        gfx_append_gs_packet_tag_b();
        gfx_append_draw_list_header();
        snd_Pump();
        old_mode = g_current_game_mode_l00[0];
        switch (old_mode) {
        case GAME_MODE_DEBUG_MENU: case GAME_MODE_PLAY:
            pad_poll_ports_pal();
            update_play_frame_pal();
            if (g_slow_frame_state == 1) {
                T1_COUNT = 0;
                pad_poll_ports_pal();
                update_play_frame_pal();
            }
            draw_play_frame_pal();
            break;
        case GAME_MODE_WEAPON_UPGRADE:
            pad_poll_ports_pal();
            update_weapon_upgrade_frame_pal();
            draw_weapon_upgrade_frame_pal();
            break;
        case GAME_MODE_PUZZLE:
            pad_poll_ports_pal();
            update_puzzle_frame_pal();
            draw_puzzle_frame_pal();
            break;
        case GAME_MODE_MOVIE:
            mpeg_play_movie_pal();
            break;
        case GAME_MODE_CUTSCENE:
            pad_poll_ports_pal();
            cutscene_update_frame_pal();
            gfx_render_frame_all_layers_pal();
            DrawLetterboxBars();
            break;
        case GAME_MODE_MENU:
            pad_poll_ports_pal();
            menu_update_pause_pal();
            gfx_call_engine_routine_zero_pal();
            break;
        case GAME_MODE_MESSAGE:
            pad_poll_ports_pal();
            UpdateModalState_pal();
            gfx_render_frame_extra_layers_pal();
            break;
        case GAME_MODE_VENDOR:
            pad_poll_ports_pal();
            update_purchase_menu_and_preview_pal();
            shop_draw_purchase_menu_scene_pal();
            break;
        case GAME_MODE_SPACE:
            pad_poll_ports_pal();
            update_playback_scene_pal();
            transition_draw_background_pal();
            break;
        case GAME_MODE_CREDITS:
            pad_poll_ports_pal();
            level_call_seq_update_disc_player_pal();
            level_call_text_draw_screen_wipe_pal();
            break;
        case GAME_MODE_NONE: case 10: default:
            raise_kernel_trap();
            break;
        }
        g_level_loop_count_l00[0]++;
        level_decrement_counter_clamped();
        if (!g_current_game_mode_l00[0]) actuator_update();
        mc_update_state_pal();
        map_update_state_machine();
        if ((unsigned)(g_memcard_state.state - 15) < 2 || g_memcard_state.job == CARD_SAVE_GAME || g_transition_force_flag_l00[0]) {
            if (g_memcard_state.error || g_memcard_state.card[0].result) {
                g_memcard_state.save_requests = 0;
                g_save_menu_screen = 21;
                g_save_menu_flags = 64;
                g_transition_force_flag_l00[0] = 0;
                if (!g_current_game_mode_l00[0])
                    game_mode_begin(GAME_MODE_MESSAGE, GAME_MODE_COMES_BACK, 1, 0, 0);
                else
                    game_mode_begin(GAME_MODE_MESSAGE, GAME_MODE_STAYS, 1, 0, 0);
            } else if (g_transition_force_flag_l00[0] == -1) {
                if (!g_current_game_mode_l00[0]) {
                    if (!g_subtitle_history.resume) g_subtitle_history.resume = 1;
                    g_transition_force_flag_l00[0] = 0;
                }
            } else if (!g_current_game_mode_l00[0] && !g_hero_busy_flag_2) {
                game_mode_begin(GAME_MODE_MESSAGE, GAME_MODE_COMES_BACK, 2, 0, 0);
                g_transition_force_flag_l00[0] = -1;
            } else {
                if ((unsigned)(g_memcard_state.state - 15) < 2 || g_memcard_state.job == CARD_SAVE_GAME)
                    g_transition_force_flag_l00[0] = 25;
                else
                    g_transition_force_flag_l00[0] = g_transition_force_flag_l00[0] - 1;
                period = 55;
                SetupGifPaging(0);
                sprite_size = 272.0f;
                VU1_addGSregister(GS_REG_TEST, GS_TEST_ALPHA(4) | GS_DEPTH_OFF);
                hud_draw_sprite(GetIconFrame(0x755d, 0), 425, 250, 64, 64, 128);
                angle = ((float)(g_play_frame_count_l00[0] % period) * -(2 * PI)) / (float)period;
                DrawRotatedSprite(64, 64, GetFrameTexture(GetIconFrame(0x755d, 1)), 7312.0f, 4512.0f, sprite_size, sprite_size, angle);
                DoGifPaging();
                if (g_save_menu_screen == 2) g_transition_force_flag_l00[0] = 0;
            }
        }
        VU1_syncChain(CHAIN_END);
        elapsed = IntToFloat(T1_COUNT);
        g_frame_time_scale_l00 = elapsed * (g_is_pal_video ? 0.00008680556f : 0.00010416667f);
        if (!g_hero.fall_fade_pending && !g_mode_change_flag_l00[0]) {
            if (!g_current_game_mode_l00[0]) {
                ticks = T1_COUNT;
                limit = g_is_pal_video ? 11520 : 9600;
                if (g_slow_frame_state == 0) {
                    if (limit < ticks) {
                        g_slow_frame_count = 0;
                        g_slow_frame_state = 1;
                    }
                } else if (g_slow_frame_state == 1) {
                    if (g_slow_frame_count >= 2) {
                        g_slow_frame_count = 0;
                        g_slow_frame_state = 2;
                    }
                } else if (g_slow_frame_state == 2) {
                    if (g_slow_frame_count >= 4 && ticks <= limit) {
                        g_slow_frame_count = 0;
                        g_slow_frame_state = 3;
                    }
                } else if (g_slow_frame_state == 3) {
                    g_slow_frame_state = 0;
                    g_slow_frame_count = 0;
                }
                g_slow_frame_count++;
                if (g_slow_frame_state == 0) {
                    sceGsSyncV(0);
                    g_play_frame_count_l00[0]++;
                } else if (g_slow_frame_state == 1) {
                    g_play_frame_count_l00[0]++;
                } else if (g_slow_frame_state == 2) {
                    if (limit < ticks) g_slow_frame_count = 0;
                    if (!g_current_game_mode_l00[0]) {
                        pad_poll_ports_pal();
                        update_play_frame_pal();
                    } else if (g_current_game_mode_l00[0] == GAME_MODE_CUTSCENE && !g_budget_blocked_flag) {
                        pad_poll_ports_pal();
                        cutscene_update_frame_pal();
                    }
                    actuator_update();
                    sceGsSyncV(0);
                    g_play_frame_count_l00[0]++;
                } else if (g_slow_frame_state == 3) {
                    sceGsSyncV(0);
                    sceGsSyncV(0);
                    g_play_frame_count_l00[0]++;
                }
                counter_count_calls_bump();
            } else if (g_current_game_mode_l00[0] == GAME_MODE_CUTSCENE) {
                int now = T1_COUNT;
                int budget = g_is_pal_video ? 11520 : 9600;
                if (budget < now && !g_budget_blocked_flag) {
                    pad_poll_ports_pal();
                    cutscene_update_frame_pal();
                }
                actuator_update();
                counter_count_calls_bump();
                sceGsSyncV(0);
                g_play_frame_count_l00[0]++;
            } else {
                sceGsSyncV(0);
                g_slow_frame_state = 0;
                g_slow_frame_count = 0;
                g_play_frame_count_l00[0]++;
                counter_count_calls_bump();
            }
            g_call_counter = 0;
        }
        ResetGsRegistersPr();
        if (!g_current_game_mode_l00[0] && g_hero.fall_fade_pending) { flush = 1; extra = 1; }
        if (flush) {
            VU1_initChain();
            snd_release_command_batches();
            snd_Pump();
            snd_clear_all_voices();
            snd_wait_for_music_idle();
            sound = g_music_state.primary.track;
            if (*(int *)&g_level_l00_checkpoint) sound = g_level_l00_checkpoint.music_track;
            subtitle_clear_state();
            LoadLevelArchiveResources_pal(0, extra);
            pad_reset_input_state(0);
            snd_start_music_stream_no_loop(sound, 1, 1024);
            InitializeHudSlotsAndBuffers();
        } else {
            game_mode_apply_request_pal();
            if (g_current_game_mode_l00[0] != old_mode) g_level_loop_count_l00[0] = 0;
            if (g_mode_change_flag_l00[0]) VU1_initChain();
        }
        if (PAL_FRAMES(g_frame_counter) > g_statistics_table[g_current_map_index].last_time)
        g_statistics_table[g_current_map_index].last_time = PAL_FRAMES(g_frame_counter);
    }
    map_fill_buffer(g_map_occlusion_data + g_current_map_index * 2048);
    if (g_last_map_index_l00 != g_current_map_index) g_previous_map_index = g_current_map_index;
    RunLevelTransition_pal();
}
