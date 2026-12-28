/* The boot executable: objects of its core_lit section, by address (tools/data_in_c.py). */
#include "data.h"

s32 g_snd_rpc_reply_ptr DATA_SECTION(D_001A7480) = 0;

u32 g_snd_reply_count DATA_SECTION(D_001A7484) = 0;

s32 g_snd_bank_load_status DATA_SECTION(D_001A7488) = 0;

s32 g_snd_cmd_result DATA_SECTION(D_001A748C) = 0;

s32 g_snd_stop_callback DATA_SECTION(D_001A7490) = 0;

s32 g_snd_stop_requested DATA_SECTION(D_001A7494) = 0;

s32 g_snd_load_ready DATA_SECTION(D_001A7498) = 0;

s32 g_snd_return_pending DATA_SECTION(D_001A749C) = 0;

s32 *g_snd_command_buffers[2] DATA_SECTION(D_001A74A0) = {
#include "data_inc/D_001A74A0.inc"
};

s32 g_snd_command_space_left[1] DATA_SECTION(D_001A74A8) = {
#include "data_inc/D_001A74A8.inc"
};

s32 g_snd_command_space_extra DATA_SECTION(D_001A74AC) = {
#include "data_inc/D_001A74AC.inc"
};

void *g_snd_callback_tables[2] DATA_SECTION(D_001A74B0) = {
#include "data_inc/D_001A74B0.inc"
};

s32 *g_snd_reply_buffers[2] DATA_SECTION(D_001A74B8) = {
#include "data_inc/D_001A74B8.inc"
};

s32 g_snd_active_buffer_index DATA_SECTION(D_001A74C0) = 0;

s32 g_snd_dma_busy DATA_SECTION(D_001A74C4) = 0;

s32 g_snd_cd_read_active DATA_SECTION(D_001A74C8) = 0;

s32 g_snd_cd_read_callback DATA_SECTION(D_001A74D0) = 0;

s64 g_snd_cd_read_callback_arg DATA_SECTION(D_001A74D8) = 0;

u32 g_snd_return_callback[] DATA_SECTION(D_001A74E0) = {
#include "data_inc/D_001A74E0.inc"
};

s64 g_snd_return_callback_arg DATA_SECTION(D_001A74E8) = 0;

u32 D_001A74E8_next[] DATA_SECTION(D_001A74E8_next) = {
#include "data_inc/D_001A74E8_next.inc"
};

s32 g_snd_quiet_flag DATA_SECTION(D_001A74F8) = 0;

char g_str_snd_error_format[40] DATA_SECTION(D_001A7500) = {
#include "data_inc/D_001A7500.inc"
};

char g_str_snd_source_file[80] DATA_SECTION(D_001A7528) = {
#include "data_inc/D_001A7528.inc"
};

char g_str_snd_busy_message[136] DATA_SECTION(D_001A7578) = {
#include "data_inc/D_001A7578.inc"
};

char g_str_snd_bank_read_start[48] DATA_SECTION(D_001A7600) = {
#include "data_inc/D_001A7600.inc"
};

char g_str_snd_bank_read_busy[32] DATA_SECTION(D_001A7630) = {
#include "data_inc/D_001A7630.inc"
};

char g_str_snd_bank_load_by_loc[168] DATA_SECTION(D_001A7650) = {
#include "data_inc/D_001A7650.inc"
};

char g_str_snd_cd_read_busy[56] DATA_SECTION(D_001A76F8) = {
#include "data_inc/D_001A76F8.inc"
};

char g_str_snd_iop_load_start[48] DATA_SECTION(D_001A7730) = {
#include "data_inc/D_001A7730.inc"
};

char g_str_snd_iop_load_busy[368] DATA_SECTION(D_001A7760) = {
#include "data_inc/D_001A7760.inc"
};

char g_str_snd_queue_wait[48] DATA_SECTION(D_001A78D0) = {
#include "data_inc/D_001A78D0.inc"
};

s32 g_load_read_mode DATA_SECTION(D_001A7900) = {
#include "data_inc/D_001A7900.inc"
};

s32 g_arena_state_flag DATA_SECTION(D_001A7904) = 0;

s32 g_menu_toggle_option DATA_SECTION(D_001A7908) = 0;

f32 D_001A7908_next DATA_SECTION(D_001A7908_next) = {
#include "data_inc/D_001A7908_next.inc"
};

f32 D_001A7908_next2 DATA_SECTION(D_001A7908_next2) = {
#include "data_inc/D_001A7908_next2.inc"
};

f32 D_001A7908_next3 DATA_SECTION(D_001A7908_next3) = {
#include "data_inc/D_001A7908_next3.inc"
};

f32 D_001A7908_next4 DATA_SECTION(D_001A7908_next4) = {
#include "data_inc/D_001A7908_next4.inc"
};

f32 D_001A7908_next5 DATA_SECTION(D_001A7908_next5) = {
#include "data_inc/D_001A7908_next5.inc"
};

f32 D_001A7908_next6 DATA_SECTION(D_001A7908_next6) = {
#include "data_inc/D_001A7908_next6.inc"
};

s32 D_001A7908_next7 DATA_SECTION(D_001A7908_next7) = {
#include "data_inc/D_001A7908_next7.inc"
};

f32 D_001A7908_next8 DATA_SECTION(D_001A7908_next8) = {
#include "data_inc/D_001A7908_next8.inc"
};

u32 D_001A7908_next9[] DATA_SECTION(D_001A7908_next9) = {
#include "data_inc/D_001A7908_next9.inc"
};

u8 g_save_name_source[24] DATA_SECTION(D_001A7930) = {
#include "data_inc/D_001A7930.inc"
};

u8 g_save_name_title[24] DATA_SECTION(D_001A7948) = {
#include "data_inc/D_001A7948.inc"
};

u8 g_save_name_header[21] DATA_SECTION(D_001A7960) = {
#include "data_inc/D_001A7960.inc"
};

u8 g_str_save_icon_normal DATA_SECTION(D_001A7975) = {
#include "data_inc/D_001A7975.inc"
};

s16 D_001A7975_next DATA_SECTION(D_001A7975_next) = {
#include "data_inc/D_001A7975_next.inc"
};

char D_001A7975_next2[] DATA_SECTION(D_001A7975_next2) = {
#include "data_inc/D_001A7975_next2.inc"
};

u8 g_save_name_icon[21] DATA_SECTION(D_001A7980) = {
#include "data_inc/D_001A7980.inc"
};

u8 g_str_save_icon_copy DATA_SECTION(D_001A7995) = {
#include "data_inc/D_001A7995.inc"
};

s16 D_001A7995_next DATA_SECTION(D_001A7995_next) = {
#include "data_inc/D_001A7995_next.inc"
};

char D_001A7995_next2[] DATA_SECTION(D_001A7995_next2) = {
#include "data_inc/D_001A7995_next2.inc"
};

u8 g_save_name_data[21] DATA_SECTION(D_001A79A0) = {
#include "data_inc/D_001A79A0.inc"
};

u8 g_str_save_icon_delete DATA_SECTION(D_001A79B5) = {
#include "data_inc/D_001A79B5.inc"
};

s16 D_001A79B5_next DATA_SECTION(D_001A79B5_next) = {
#include "data_inc/D_001A79B5_next.inc"
};

char D_001A79B5_next2[] DATA_SECTION(D_001A79B5_next2) = {
#include "data_inc/D_001A79B5_next2.inc"
};

u8 g_save_name_format[32] DATA_SECTION(D_001A79D0) = {
#include "data_inc/D_001A79D0.inc"
};

u32 g_current_map_index[1] DATA_SECTION(D_001A79F0) = {
#include "data_inc/D_001A79F0.inc"
};

s32 g_player_bolts DATA_SECTION(D_001A79F8) = 0;

s32 g_bolt_count DATA_SECTION(D_001A79FC) = 0;

s32 g_player_stats[1] DATA_SECTION(D_001A7A00) = {
#include "data_inc/D_001A7A00.inc"
};

s32 g_current_item_slot DATA_SECTION(D_001A7A04) = 0;

u16 g_challenge_score_words[] DATA_SECTION(D_001A7A08) = {
#include "data_inc/D_001A7A08.inc"
};

u8 g_challenge_mode_count DATA_SECTION(D_001A7A0A) = 0;

s32 g_experience_points DATA_SECTION(D_001A7A0C) = 0;

s16 g_missed_experience[4] DATA_SECTION(D_001A7A10) = {0};

s16 g_armor DATA_SECTION(D_001A7A18) = 0;

s16 g_crystals DATA_SECTION(D_001A7A1A) = 0;

s32 g_moonstones DATA_SECTION(D_001A7A1C) = 0;

s32 g_special_items_bought_flags DATA_SECTION(D_001A7A20) = 0;

u16 D_001A7A20_next[] DATA_SECTION(D_001A7A20_next) = {
#include "data_inc/D_001A7A20_next.inc"
};

u8 g_bolt_multiplier DATA_SECTION(D_001A7A32) = 0;

u32 D_001A7A32_next[] DATA_SECTION(D_001A7A32_next) = {
#include "data_inc/D_001A7A32_next.inc"
};

u8 g_cheats DATA_SECTION(D_001A7A40) = 0;

u8 g_cheat_mirrored_levels DATA_SECTION(D_001A7A44) = 0;

u8 D_001A7A44_next DATA_SECTION(D_001A7A44_next) = {
#include "data_inc/D_001A7A44_next.inc"
};

u8 D_001A7A44_next2 DATA_SECTION(D_001A7A44_next2) = {
#include "data_inc/D_001A7A44_next2.inc"
};

u8 g_cheat_big_head_enemies DATA_SECTION(D_001A7A47) = 0;

u32 D_001A7A47_next[] DATA_SECTION(D_001A7A47_next) = {
#include "data_inc/D_001A7A47_next.inc"
};

u8 g_cheat_unlocked_flags[16] DATA_SECTION(D_001A7A50) = {0};

u8 g_skill_points[32] DATA_SECTION(D_001A7A60) = {0};

u8 g_weapon_mods_owned[56] DATA_SECTION(D_001A7A80) = {0};

u8 g_weapon_mods_for_sale[56] DATA_SECTION(D_001A7AB8) = {0};

u16 g_ship_parts_shown[] DATA_SECTION(D_001A7AF0) = {
#include "data_inc/D_001A7AF0.inc"
};

u16 g_hero_texture_bits DATA_SECTION(D_001A7AF2) = 0;

u8 g_item_owned_flags[5] DATA_SECTION(D_001A7AF8) = {0};

u8 g_has_mapper DATA_SECTION(D_001A7AFD) = 0;

u8 g_has_commando_suit DATA_SECTION(D_001A7AFE) = 0;

u8 g_has_levitator[8] DATA_SECTION(D_001A7B00) = {0};

u8 g_has_sheepinator[4] DATA_SECTION(D_001A7B08) = {0};

u16 D_001A7B08_next[] DATA_SECTION(D_001A7B08_next) = {
#include "data_inc/D_001A7B08_next.inc"
};

u8 g_has_lancer DATA_SECTION(D_001A7B16) = 0;

u16 D_001A7B16_next[] DATA_SECTION(D_001A7B16_next) = {
#include "data_inc/D_001A7B16_next.inc"
};

u8 g_has_gravity_bomb DATA_SECTION(D_001A7B22) = 0;

s16 D_001A7B22_next DATA_SECTION(D_001A7B22_next) = {
#include "data_inc/D_001A7B22_next.inc"
};

u8 D_001A7B22_next2 DATA_SECTION(D_001A7B22_next2) = {
#include "data_inc/D_001A7B22_next2.inc"
};

u8 g_has_megacorp_helmet DATA_SECTION(D_001A7B27) = 0;

u32 D_001A7B27_next[] DATA_SECTION(D_001A7B27_next) = {
#include "data_inc/D_001A7B27_next.inc"
};

u8 g_item_unlocked_flags[6] DATA_SECTION(D_001A7B30) = {0};

s8 g_unlocked_commando_suit DATA_SECTION(D_001A7B36) = 0;

u32 D_001A7B36_next[] DATA_SECTION(D_001A7B36_next) = {
#include "data_inc/D_001A7B36_next.inc"
};

u8 g_vendor_item_list[1] DATA_SECTION(D_001A7B68) = {
#include "data_inc/D_001A7B68.inc"
};

s8 g_vendor_item_second DATA_SECTION(D_001A7B69) = {
#include "data_inc/D_001A7B69.inc"
};

s16 D_001A7B69_next DATA_SECTION(D_001A7B69_next) = {
#include "data_inc/D_001A7B69_next.inc"
};

s32 D_001A7B69_next2 DATA_SECTION(D_001A7B69_next2) = {
#include "data_inc/D_001A7B69_next2.inc"
};

u32 D_001A7B69_next3[] DATA_SECTION(D_001A7B69_next3) = {
#include "data_inc/D_001A7B69_next3.inc"
};

s8 g_item_list_end[4] DATA_SECTION(D_001A7B88) = {0};

s32 g_autosave_failed DATA_SECTION(D_001A7B8C) = 0;

s32 g_is_pal_video DATA_SECTION(D_001A7B90) = {
#include "data_inc/D_001A7B90.inc"
};

u8 g_subtitles_option DATA_SECTION(D_001A7B94) = {
#include "data_inc/D_001A7B94.inc"
};

u8 g_toggle_option_a DATA_SECTION(D_001A7B95) = {
#include "data_inc/D_001A7B95.inc"
};

u8 g_toggle_option_b DATA_SECTION(D_001A7B96) = 0;

s32 g_audio_mode_option DATA_SECTION(D_001A7B98) = {
#include "data_inc/D_001A7B98.inc"
};

s32 g_music_volume DATA_SECTION(D_001A7B9C) = {
#include "data_inc/D_001A7B9C.inc"
};

s32 g_effects_volume DATA_SECTION(D_001A7BA0) = {
#include "data_inc/D_001A7BA0.inc"
};

s32 g_invert_aim_option DATA_SECTION(D_001A7BA4) = {
#include "data_inc/D_001A7BA4.inc"
};

s32 g_ship_steer_option DATA_SECTION(D_001A7BA8) = {
#include "data_inc/D_001A7BA8.inc"
};

s32 g_control_mode_option DATA_SECTION(D_001A7BAC) = {
#include "data_inc/D_001A7BAC.inc"
};

u8 g_language_settings[1] DATA_SECTION(D_001A7BB0) = {0};

u8 g_display_mode_flag DATA_SECTION(D_001A7BB1) = 0;

u8 g_vibration_option DATA_SECTION(D_001A7BB2) = {
#include "data_inc/D_001A7BB2.inc"
};

u8 g_quick_select_pauses DATA_SECTION(D_001A7BB3) = {
#include "data_inc/D_001A7BB3.inc"
};

u8 g_language DATA_SECTION(D_001A7BB4) = 0;

s32 g_widescreen_flag DATA_SECTION(D_001A7BB8) = 0;

s32 D_001A7BB8_next DATA_SECTION(D_001A7BB8_next) = {
#include "data_inc/D_001A7BB8_next.inc"
};

s32 g_frame_counter_2[2] DATA_SECTION(D_001A7BC0) = {0};

u8 g_map_visited_flags[1] DATA_SECTION(D_001A7BC8) = {0};

u8 g_visited_oozla DATA_SECTION(D_001A7BC9) = {
#include "data_inc/D_001A7BC9.inc"
};

u8 g_visited_maktar_nebula DATA_SECTION(D_001A7BCA) = {
#include "data_inc/D_001A7BCA.inc"
};

u8 g_visited_endako DATA_SECTION(D_001A7BCB) = 0;

s16 g_visited_barlow DATA_SECTION(D_001A7BCC) = {
#include "data_inc/D_001A7BCC.inc"
};

s16 g_visited_notak DATA_SECTION(D_001A7BCE) = {
#include "data_inc/D_001A7BCE.inc"
};

u8 D_001A7BCE_next[] DATA_SECTION(D_001A7BCE_next) = {
#include "data_inc/D_001A7BCE_next.inc"
};

u8 g_visited_boldan DATA_SECTION(D_001A7BD5) = 0;

u32 D_001A7BD5_next[] DATA_SECTION(D_001A7BD5_next) = {
#include "data_inc/D_001A7BD5_next.inc"
};

u8 g_map_unlocked_flags[25] DATA_SECTION(D_001A7BE8) = {0};

u8 g_mission_active_flag DATA_SECTION(D_001A7C01) = 0;

s32 g_recent_text_count DATA_SECTION(D_001A7C04) = 0;

s32 g_save_slot_cursor DATA_SECTION(D_001A7C08) = 0;

u32 D_001A7C08_next[] DATA_SECTION(D_001A7C08_next) = {
#include "data_inc/D_001A7C08_next.inc"
};
