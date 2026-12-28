/* The boot executable: objects of its lit section, by address (tools/data_in_c.py). */
#include "data.h"

u8 g_challenge_mode_flag DATA_SECTION(D_001A7C8F) = {
#include "data_inc/D_001A7C8F.inc"
};

u32 D_001A7C8F_next[] DATA_SECTION(D_001A7C8F_next) = {
#include "data_inc/D_001A7C8F_next.inc"
};

s32 g_hoverboard_debug_flag DATA_SECTION(D_001A7CC0) = 0;

f32 g_fade_effect_blend DATA_SECTION(D_001A7CCC) = {
#include "data_inc/D_001A7CCC.inc"
};

s32 g_fade_effect_active DATA_SECTION(D_001A7CD0) = 0;

s32 g_fade_effect_phase DATA_SECTION(D_001A7CD4) = 0;

f32 D_001A7CD4_next[] DATA_SECTION(D_001A7CD4_next) = {
#include "data_inc/D_001A7CD4_next.inc"
};

f32 g_hero_speed_params[4] DATA_SECTION(D_001A7DB0) = {
#include "data_inc/D_001A7DB0.inc"
};

f32 g_hero_airborne_speed_limit DATA_SECTION(D_001A7DC0) = {
#include "data_inc/D_001A7DC0.inc"
};

f32 D_001A7DC0_next DATA_SECTION(D_001A7DC0_next) = {
#include "data_inc/D_001A7DC0_next.inc"
};

u32 section_lit_next[] DATA_SECTION(section_lit_next) = {
#include "data_inc/section_lit_next.inc"
};

f32 g_big_head_scale DATA_SECTION(D_001A7C94) = {
#include "data_inc/D_001A7C94.inc"
};

u32 D_001A7C94_next[] DATA_SECTION(D_001A7C94_next) = {
#include "data_inc/D_001A7C94_next.inc"
};

f32 g_camera_shake_frequency DATA_SECTION(D_001A85B8) = {
#include "data_inc/D_001A85B8.inc"
};

f32 g_target_scale_factor DATA_SECTION(D_001A85C0) = {
#include "data_inc/D_001A85C0.inc"
};

f32 g_target_scale_max DATA_SECTION(D_001A85C4) = {
#include "data_inc/D_001A85C4.inc"
};

f32 g_target_scale_min DATA_SECTION(D_001A85C8) = {
#include "data_inc/D_001A85C8.inc"
};

f32 g_target_fade_speed DATA_SECTION(D_001A85CC) = {
#include "data_inc/D_001A85CC.inc"
};

u32 g_target_colors_active[4] DATA_SECTION(D_001A85D0) = {
#include "data_inc/D_001A85D0.inc"
};

u32 g_target_colors_idle[4] DATA_SECTION(D_001A85E0) = {
#include "data_inc/D_001A85E0.inc"
};

f32 g_target_size_table[3] DATA_SECTION(D_001A85F0) = {
#include "data_inc/D_001A85F0.inc"
};

f32 g_target_angle_degrees DATA_SECTION(D_001A85FC) = {
#include "data_inc/D_001A85FC.inc"
};

f32 g_target_spin_speed DATA_SECTION(D_001A8600) = {
#include "data_inc/D_001A8600.inc"
};

s32 g_target_arc_param DATA_SECTION(D_001A8604) = {
#include "data_inc/D_001A8604.inc"
};

u32 g_target_uv_table[4] DATA_SECTION(D_001A8608) = {
#include "data_inc/D_001A8608.inc"
};

s32 g_target_width DATA_SECTION(D_001A8618) = {
#include "data_inc/D_001A8618.inc"
};

s32 g_target_height DATA_SECTION(D_001A861C) = {
#include "data_inc/D_001A861C.inc"
};

u32 g_target_color_a DATA_SECTION(D_001A8620) = {
#include "data_inc/D_001A8620.inc"
};

u32 g_target_color_b DATA_SECTION(D_001A8624) = {
#include "data_inc/D_001A8624.inc"
};

f32 g_target_bar_scale_a DATA_SECTION(D_001A8628) = {
#include "data_inc/D_001A8628.inc"
};

f32 g_target_bar_scale_b DATA_SECTION(D_001A862C) = {
#include "data_inc/D_001A862C.inc"
};

s32 g_moby_marker_max_alpha DATA_SECTION(D_001A8630) = {
#include "data_inc/D_001A8630.inc"
};

char D_001A8630_next[] DATA_SECTION(D_001A8630_next) = {
#include "data_inc/D_001A8630_next.inc"
};

char g_bolt_percent_by_kills[8] DATA_SECTION(D_001A8678) = {
#include "data_inc/D_001A8678.inc"
};

char g_bolt_percent_by_kills_2[8] DATA_SECTION(D_001A8680) = {
#include "data_inc/D_001A8680.inc"
};

char g_experience_percent_by_kills[8] DATA_SECTION(D_001A8688) = {
#include "data_inc/D_001A8688.inc"
};

char g_experience_percent_by_kills_2[8] DATA_SECTION(D_001A8690) = {
#include "data_inc/D_001A8690.inc"
};

s16 g_reward_cap_table[20] DATA_SECTION(D_001A8698) = {
#include "data_inc/D_001A8698.inc"
};

s16 g_base_reward_table[19] DATA_SECTION(D_001A86C0) = {
#include "data_inc/D_001A86C0.inc"
};

s16 g_default_base_reward DATA_SECTION(D_001A86E6) = {
#include "data_inc/D_001A86E6.inc"
};

s16 g_map_two_base_reward DATA_SECTION(D_001A86E8) = {
#include "data_inc/D_001A86E8.inc"
};

f32 g_font_vu_offset DATA_SECTION(D_001A86F0) = 0;

s32 g_underwater DATA_SECTION(D_001A86F4) = 0;

u32 D_001A86F4_next[] DATA_SECTION(D_001A86F4_next) = {
#include "data_inc/D_001A86F4_next.inc"
};

s32 g_underwater_tint DATA_SECTION(D_001A8758) = {
#include "data_inc/D_001A8758.inc"
};

s32 g_screen_tint_params[] DATA_SECTION(D_001A8770) = {
#include "data_inc/D_001A8770.inc"
};

s64 g_clear_color_word_a DATA_SECTION(D_001A8780) = 0;

s64 g_clear_color_word_b DATA_SECTION(D_001A8788) = 0;

s32 g_clear_color_word_c DATA_SECTION(D_001A8790) = 0;

f32 g_quad_uv_rows DATA_SECTION(D_001A87A0) = {
#include "data_inc/D_001A87A0.inc"
};

f32 D_001A87A0_next DATA_SECTION(D_001A87A0_next) = {
#include "data_inc/D_001A87A0_next.inc"
};

u32 D_001A87A0_next2[] DATA_SECTION(D_001A87A0_next2) = {
#include "data_inc/D_001A87A0_next2.inc"
};

f32 g_preview_quad_u[4] DATA_SECTION(D_001A87F8) = {
#include "data_inc/D_001A87F8.inc"
};

f32 g_preview_quad_v[4] DATA_SECTION(D_001A8808) = {
#include "data_inc/D_001A8808.inc"
};

QuadPoint g_preview_quad_a DATA_SECTION(D_001A8820) = {
#include "data_inc/D_001A8820.inc"
};

QuadPoint g_preview_quad_b DATA_SECTION(D_001A8830) = {0};

QuadPoint g_preview_quad_c DATA_SECTION(D_001A8840) = {
#include "data_inc/D_001A8840.inc"
};

QuadPoint g_preview_quad_d DATA_SECTION(D_001A8850) = {0};

char D_001A8850_next[] DATA_SECTION(D_001A8850_next) = {
#include "data_inc/D_001A8850_next.inc"
};

f32 g_follow_cam_lerp_factor DATA_SECTION(D_001A8900) = {
#include "data_inc/D_001A8900.inc"
};

u8 g_str_pulsing_window_text[24] DATA_SECTION(D_001A8998) = {
#include "data_inc/D_001A8998.inc"
};

u32 D_001A8998_next[] DATA_SECTION(D_001A8998_next) = {
#include "data_inc/D_001A8998_next.inc"
};

s32 g_text_color_table[8] DATA_SECTION(D_001A89B0) = {
#include "data_inc/D_001A89B0.inc"
};

u32 D_001A89B0_next[] DATA_SECTION(D_001A89B0_next) = {
#include "data_inc/D_001A89B0_next.inc"
};

s32 g_trail_texture_id DATA_SECTION(D_001A89D0) = {
#include "data_inc/D_001A89D0.inc"
};

s32 g_trail_flags_a DATA_SECTION(D_001A89D4) = {
#include "data_inc/D_001A89D4.inc"
};

s32 g_trail_flags_b DATA_SECTION(D_001A89D8) = {
#include "data_inc/D_001A89D8.inc"
};

u32 g_trail_uv_table[] DATA_SECTION(D_001A89E0) = {
#include "data_inc/D_001A89E0.inc"
};

s32 g_modal_counter DATA_SECTION(D_001A8A40) = 0;

s32 g_modal_clear_flag DATA_SECTION(D_001A8A48) = 0;

char *g_message_panel_icon_a DATA_SECTION(D_001A8A4C) = 0;

char *g_message_panel_icon_b DATA_SECTION(D_001A8A50) = 0;

char *g_message_panel_text DATA_SECTION(D_001A8A54) = 0;

char *g_message_panel_extra DATA_SECTION(D_001A8A58) = 0;

s32 g_menu_mode DATA_SECTION(D_001A8A5C) = 0;

s32 g_modal_timer DATA_SECTION(D_001A8A60) = 0;

s32 g_menu_confirm_pending DATA_SECTION(D_001A8A64) = 0;

u32 D_001A8A64_next[] DATA_SECTION(D_001A8A64_next) = {
#include "data_inc/D_001A8A64_next.inc"
};

s32 g_message_text_color_a DATA_SECTION(D_001A8A70) = {
#include "data_inc/D_001A8A70.inc"
};

s32 g_message_text_color_b DATA_SECTION(D_001A8A74) = {
#include "data_inc/D_001A8A74.inc"
};

s32 g_modal_distance DATA_SECTION(D_001A8A78) = {
#include "data_inc/D_001A8A78.inc"
};

f32 g_modal_speed_scale DATA_SECTION(D_001A8A7C) = {
#include "data_inc/D_001A8A7C.inc"
};

MenuBox g_message_box_primary DATA_SECTION(D_001A8A88) = {
#include "data_inc/D_001A8A88.inc"
};

char g_str_message_text[8] DATA_SECTION(D_001A8AA0) = {0};

char g_str_message_format[16] DATA_SECTION(D_001A8AA8) = {
#include "data_inc/D_001A8AA8.inc"
};

MenuBox g_message_box_secondary DATA_SECTION(D_001A8AB8) = {
#include "data_inc/D_001A8AB8.inc"
};

char g_str_message_format_two[16] DATA_SECTION(D_001A8AD0) = {
#include "data_inc/D_001A8AD0.inc"
};

s32 g_vendor_ammo_string_ids[4] DATA_SECTION(D_001A8B00) = {
#include "data_inc/D_001A8B00.inc"
};

s32 g_sound_fade_mode DATA_SECTION(D_001A8B80) = 0;

s32 g_level_is_over DATA_SECTION(D_001A8B84) = 0;

s32 g_game_mode_blocked[2] DATA_SECTION(D_001A8B88) = {0};

u32 D_001A8B88_next[] DATA_SECTION(D_001A8B88_next) = {
#include "data_inc/D_001A8B88_next.inc"
};

s32 g_current_game_mode DATA_SECTION(D_001A8BB0) = 0;

s32 g_previous_game_mode DATA_SECTION(D_001A8BB4) = 0;

s32 g_requested_game_mode DATA_SECTION(D_001A8BB8) = {
#include "data_inc/D_001A8BB8.inc"
};

s32 g_global_sound_count DATA_SECTION(D_001A8BBC) = {
#include "data_inc/D_001A8BBC.inc"
};

s32 g_packet_buffer_offset DATA_SECTION(D_001A8BC0) = {
#include "data_inc/D_001A8BC0.inc"
};

char g_zero_vector[16] DATA_SECTION(D_001A8BD0) = {0};

f32 D_001A8BD0_next[] DATA_SECTION(D_001A8BD0_next) = {
#include "data_inc/D_001A8BD0_next.inc"
};

s16 g_robot_part_ids_a[4] DATA_SECTION(D_001A8C20) = {
#include "data_inc/D_001A8C20.inc"
};

s16 g_robot_part_ids_b[4] DATA_SECTION(D_001A8C28) = {
#include "data_inc/D_001A8C28.inc"
};

s16 g_robot_part_ids_c[4] DATA_SECTION(D_001A8C30) = {
#include "data_inc/D_001A8C30.inc"
};

s16 g_robot_part_ids_d[4] DATA_SECTION(D_001A8C38) = {
#include "data_inc/D_001A8C38.inc"
};

s16 g_robot_part_ids_e[4] DATA_SECTION(D_001A8C40) = {
#include "data_inc/D_001A8C40.inc"
};

s16 g_robot_part_ids_f[4] DATA_SECTION(D_001A8C48) = {
#include "data_inc/D_001A8C48.inc"
};

s16 g_robot_part_ids_g[4] DATA_SECTION(D_001A8C50) = {
#include "data_inc/D_001A8C50.inc"
};

s16 g_robot_part_ids_h[4] DATA_SECTION(D_001A8C58) = {
#include "data_inc/D_001A8C58.inc"
};

s32 g_notice_style DATA_SECTION(D_001A8C60) = 0;

s32 g_notice_owner DATA_SECTION(D_001A8C64) = 0;

s32 g_bolt_pickup_enabled DATA_SECTION(D_001A8C70) = 0;

f32 g_cutscene_camera_scale DATA_SECTION(D_001A8C74) = {
#include "data_inc/D_001A8C74.inc"
};

f32 g_cutscene_camera_blend DATA_SECTION(D_001A8C78) = 0;

f32 g_mode_fade_scale DATA_SECTION(D_001A8C7C) = 0;

s32 g_cutscene_end_callback[1] DATA_SECTION(D_001A8C80) = {0};

s32 g_cutscene_end_callback_arg DATA_SECTION(D_001A8C84) = 0;

s32 g_menu_panel_active DATA_SECTION(D_001A8C88) = 0;

s32 g_menu_panel_flag DATA_SECTION(D_001A8C8C) = 0;

u32 D_001A8C8C_next[] DATA_SECTION(D_001A8C8C_next) = {
#include "data_inc/D_001A8C8C_next.inc"
};

s32 g_spherical_world DATA_SECTION(D_001A8CA0) = 0;

s32 g_hollow_world DATA_SECTION(D_001A8CA4) = 0;

char g_origin_vector[16] DATA_SECTION(D_001A8CB0) = {
#include "data_inc/D_001A8CB0.inc"
};

s32 g_arena_active DATA_SECTION(D_001A8CC0) = 0;

u32 D_001A8CC0_next[] DATA_SECTION(D_001A8CC0_next) = {
#include "data_inc/D_001A8CC0_next.inc"
};

s32 g_aim_target_count DATA_SECTION(D_001A8CD4) = 0;

u32 D_001A8CD4_next[] DATA_SECTION(D_001A8CD4_next) = {
#include "data_inc/D_001A8CD4_next.inc"
};

s32 g_scene_trigger_flag DATA_SECTION(D_001A8CEC) = 0;

u32 D_001A8CEC_next[] DATA_SECTION(D_001A8CEC_next) = {
#include "data_inc/D_001A8CEC_next.inc"
};

s32 g_ui DATA_SECTION(D_001A8CFC) = 0;

u32 D_001A8CFC_next[] DATA_SECTION(D_001A8CFC_next) = {
#include "data_inc/D_001A8CFC_next.inc"
};

s32 g_misc_return_word DATA_SECTION(D_001A8D18) = {
#include "data_inc/D_001A8D18.inc"
};

s32 g_misc_data_block DATA_SECTION(D_001A8D28) = {
#include "data_inc/D_001A8D28.inc"
};

s32 g_wheel_fade_count DATA_SECTION(D_001A8D30) = {
#include "data_inc/D_001A8D30.inc"
};

f32 D_001A8D30_next DATA_SECTION(D_001A8D30_next) = {
#include "data_inc/D_001A8D30_next.inc"
};

s32 g_gauge_popup_state DATA_SECTION(D_001A8D40) = 0;

s32 g_moby_context_state DATA_SECTION(D_001A8D44) = 0;

s32 g_radial_menu_page_index DATA_SECTION(D_001A8D48) = 0;

u32 D_001A8D48_next[] DATA_SECTION(D_001A8D48_next) = {
#include "data_inc/D_001A8D48_next.inc"
};

s32 g_wheel_default_choices[8] DATA_SECTION(D_001A8D90) = {
#include "data_inc/D_001A8D90.inc"
};

s32 g_radial_default_choices[8] DATA_SECTION(D_001A8DB0) = {
#include "data_inc/D_001A8DB0.inc"
};

u32 g_radial_pages_data DATA_SECTION(D_001A8DD0) = {
#include "data_inc/D_001A8DD0.inc"
};

s32 g_radial_slot_counts_data[2] DATA_SECTION(D_001A8DD8) = {
#include "data_inc/D_001A8DD8.inc"
};

f32 g_bolt_counter_widths[8] DATA_SECTION(D_001A8DE0) = {
#include "data_inc/D_001A8DE0.inc"
};

char g_str_bolt_counter_format[8] DATA_SECTION(D_001A8E00) = {
#include "data_inc/D_001A8E00.inc"
};

f32 g_wheel_angle_delta DATA_SECTION(D_001A8E10) = 0;

char g_str_wheel_debug[16] DATA_SECTION(D_001A8E18) = {
#include "data_inc/D_001A8E18.inc"
};

char g_str_ammo_format[8] DATA_SECTION(D_001A8E28) = {
#include "data_inc/D_001A8E28.inc"
};

RadialPositions g_radial_positions DATA_SECTION(D_001A8E30) = {
#include "data_inc/D_001A8E30.inc"
};

RadialLabels g_radial_labels DATA_SECTION(D_001A8E70) = {
#include "data_inc/D_001A8E70.inc"
};

u32 D_001A8E70_next[] DATA_SECTION(D_001A8E70_next) = {
#include "data_inc/D_001A8E70_next.inc"
};

s32 g_weapon_menu_entry DATA_SECTION(D_001A8FB0) = 0;

s32 g_weapon_menu_state_word DATA_SECTION(D_001A8FB4) = 0;

s32 g_weapon_menu_prev_slot DATA_SECTION(D_001A8FB8) = {
#include "data_inc/D_001A8FB8.inc"
};

s32 g_weapon_menu_disabled DATA_SECTION(D_001A8FBC) = {
#include "data_inc/D_001A8FBC.inc"
};

char D_001A8FBC_next[] DATA_SECTION(D_001A8FBC_next) = {
#include "data_inc/D_001A8FBC_next.inc"
};

s32 g_gauge_popup_blend DATA_SECTION(D_001A9000) = 0;

s32 g_gauge_popup_mode DATA_SECTION(D_001A9004) = 0;

f32 g_gauge_popup_amount DATA_SECTION(D_001A9008) = 0;

s32 g_gauge_popup_color_a DATA_SECTION(D_001A900C) = 0;

s32 g_gauge_popup_color_b DATA_SECTION(D_001A9010) = 0;

s32 g_letterbox_level DATA_SECTION(D_001A9014) = 0;

s32 g_letterbox_grow_flag DATA_SECTION(D_001A9018) = 0;

s32 g_hud_flag_a DATA_SECTION(D_001A901C) = 0;

char g_str_iop_reboot_image[24] DATA_SECTION(D_001A9048) = {
#include "data_inc/D_001A9048.inc"
};

char g_str_rebooted_iop[16] DATA_SECTION(D_001A9060) = {
#include "data_inc/D_001A9060.inc"
};

char g_str_loaded_irx_modules[] DATA_SECTION(D_001A9070) = {
#include "data_inc/D_001A9070.inc"
};

f32 g_ambient_color[4] DATA_SECTION(D_001A9190) = {
#include "data_inc/D_001A9190.inc"
};

u32 D_001A9190_next[] DATA_SECTION(D_001A9190_next) = {
#include "data_inc/D_001A9190_next.inc"
};

s32 g_heightmap_cache_key DATA_SECTION(D_001A91C0) = 0;

u64 g_gs_register_packet_data DATA_SECTION(D_001A91D0) = {
#include "data_inc/D_001A91D0.inc"
};

u32 D_001A91D0_next[] DATA_SECTION(D_001A91D0_next) = {
#include "data_inc/D_001A91D0_next.inc"
};

s32 g_class_reloc_texture_map DATA_SECTION(D_001A91E0) = 0;

char g_str_hud_alloc_file[16] DATA_SECTION(D_001A91F0) = {
#include "data_inc/D_001A91F0.inc"
};

char g_str_hud_bank_a[16] DATA_SECTION(D_001A9200) = {
#include "data_inc/D_001A9200.inc"
};

char g_str_hud_bank_b[16] DATA_SECTION(D_001A9210) = {
#include "data_inc/D_001A9210.inc"
};

char g_str_hud_bank_c[16] DATA_SECTION(D_001A9220) = {
#include "data_inc/D_001A9220.inc"
};

char g_str_hud_bank_d[16] DATA_SECTION(D_001A9230) = {
#include "data_inc/D_001A9230.inc"
};

s32 g_load_slot_index DATA_SECTION(D_001A9330) = {
#include "data_inc/D_001A9330.inc"
};

s32 g_load_slot_record DATA_SECTION(D_001A9334) = {
#include "data_inc/D_001A9334.inc"
};

u32 D_001A9334_next[] DATA_SECTION(D_001A9334_next) = {
#include "data_inc/D_001A9334_next.inc"
};

s32 g_class_cache_slot DATA_SECTION(D_001A933C) = 0;

char g_str_class_cache_format[48] DATA_SECTION(D_001A9340) = {
#include "data_inc/D_001A9340.inc"
};

char g_str_load_id_message[64] DATA_SECTION(D_001A9370) = {
#include "data_inc/D_001A9370.inc"
};

s32 g_object_default_state_words[8] DATA_SECTION(D_001A93B0) = {
#include "data_inc/D_001A93B0.inc"
};

UiMapEndpoints g_ui_map_endpoints[2] DATA_SECTION(D_001A93D0) = {
#include "data_inc/D_001A93D0.inc"
};

f32 g_map_bounds_x DATA_SECTION(D_001A9410) = {
#include "data_inc/D_001A9410.inc"
};

f32 D_001A9410_next DATA_SECTION(D_001A9410_next) = {
#include "data_inc/D_001A9410_next.inc"
};

f32 D_001A9410_next2[] DATA_SECTION(D_001A9410_next2) = {
#include "data_inc/D_001A9410_next2.inc"
};

s32 g_ship_trail_constants DATA_SECTION(D_001A9420) = {
#include "data_inc/D_001A9420.inc"
};

f32 D_001A9420_next DATA_SECTION(D_001A9420_next) = {
#include "data_inc/D_001A9420_next.inc"
};

f32 D_001A9420_next2[] DATA_SECTION(D_001A9420_next2) = {
#include "data_inc/D_001A9420_next2.inc"
};

UiMapCoefficients g_map_coefficient_table[2] DATA_SECTION(D_001A9428) = {
#include "data_inc/D_001A9428.inc"
};

char D_001A9428_next[] DATA_SECTION(D_001A9428_next) = {
#include "data_inc/D_001A9428_next.inc"
};

UiMapEndpoints g_ui_map_endpoint_pairs[2] DATA_SECTION(D_001A9490) = {
#include "data_inc/D_001A9490.inc"
};

s32 g_map_selector_locked DATA_SECTION(D_001A9598) = 0;

char g_str_map_gfx_alloc_name[24] DATA_SECTION(D_001A95A0) = {
#include "data_inc/D_001A95A0.inc"
};

char g_str_map_hud_alloc_name[8] DATA_SECTION(D_001A95B8) = {
#include "data_inc/D_001A95B8.inc"
};

s32 g_map_pan_origin_x DATA_SECTION(D_001A95C0) = {
#include "data_inc/D_001A95C0.inc"
};

s32 g_map_pan_origin_y DATA_SECTION(D_001A95C4) = {
#include "data_inc/D_001A95C4.inc"
};

u32 D_001A95C4_next[] DATA_SECTION(D_001A95C4_next) = {
#include "data_inc/D_001A95C4_next.inc"
};

f32 g_map_sprite_width_scale_a DATA_SECTION(D_001A95D8) = {
#include "data_inc/D_001A95D8.inc"
};

f32 g_map_sprite_height_scale_a DATA_SECTION(D_001A95DC) = {
#include "data_inc/D_001A95DC.inc"
};

f32 g_map_sprite_width_scale_b DATA_SECTION(D_001A95E0) = {
#include "data_inc/D_001A95E0.inc"
};

f32 g_map_sprite_height_scale_b DATA_SECTION(D_001A95E4) = {
#include "data_inc/D_001A95E4.inc"
};

f32 g_map_sprite_width_scale_c DATA_SECTION(D_001A95E8) = {
#include "data_inc/D_001A95E8.inc"
};

f32 g_map_sprite_height_scale_c DATA_SECTION(D_001A95EC) = {
#include "data_inc/D_001A95EC.inc"
};

s32 g_map_icons_hidden DATA_SECTION(D_001A95F0) = 0;

u8 g_map_font_data[20] DATA_SECTION(D_001A95F8) = {
#include "data_inc/D_001A95F8.inc"
};

s32 g_map_scissor_a DATA_SECTION(D_001A960C) = {
#include "data_inc/D_001A960C.inc"
};

s32 g_map_scissor_b DATA_SECTION(D_001A9610) = {
#include "data_inc/D_001A9610.inc"
};

s32 g_map_scissor_c DATA_SECTION(D_001A9614) = {
#include "data_inc/D_001A9614.inc"
};

s32 g_map_scissor_d DATA_SECTION(D_001A9618) = {
#include "data_inc/D_001A9618.inc"
};

s32 g_map_highlight_active DATA_SECTION(D_001A961C) = 0;

s32 g_map_highlight_index DATA_SECTION(D_001A9620) = 0;

s32 g_map_icon_x0 DATA_SECTION(D_001A9624) = {
#include "data_inc/D_001A9624.inc"
};

s32 g_map_icon_y0 DATA_SECTION(D_001A9628) = {
#include "data_inc/D_001A9628.inc"
};

s32 g_map_icon_x1 DATA_SECTION(D_001A962C) = {
#include "data_inc/D_001A962C.inc"
};

s32 g_map_icon_y1 DATA_SECTION(D_001A9630) = {
#include "data_inc/D_001A9630.inc"
};

u32 g_map_color_table[] DATA_SECTION(D_001A9638) = {
#include "data_inc/D_001A9638.inc"
};

s32 g_map_tint_table DATA_SECTION(D_001A963C) = {
#include "data_inc/D_001A963C.inc"
};

u32 D_001A963C_next[] DATA_SECTION(D_001A963C_next) = {
#include "data_inc/D_001A963C_next.inc"
};

f32 g_map_variant_angles[4] DATA_SECTION(D_001A9660) = {
#include "data_inc/D_001A9660.inc"
};

f32 g_map_point_x_default_a DATA_SECTION(D_001A9670) = {
#include "data_inc/D_001A9670.inc"
};

f32 D_001A9670_next DATA_SECTION(D_001A9670_next) = {
#include "data_inc/D_001A9670_next.inc"
};

f32 g_map_point_x_default_b DATA_SECTION(D_001A9678) = {
#include "data_inc/D_001A9678.inc"
};

f32 D_001A9678_next DATA_SECTION(D_001A9678_next) = {
#include "data_inc/D_001A9678_next.inc"
};

f32 g_map_point_x_default_c DATA_SECTION(D_001A9680) = {
#include "data_inc/D_001A9680.inc"
};

f32 D_001A9680_next DATA_SECTION(D_001A9680_next) = {
#include "data_inc/D_001A9680_next.inc"
};

f32 g_map_variant_point_x[] DATA_SECTION(D_001A9688) = {
#include "data_inc/D_001A9688.inc"
};

f32 g_map_variant_point_y DATA_SECTION(D_001A968C) = {
#include "data_inc/D_001A968C.inc"
};

u32 D_001A968C_next[] DATA_SECTION(D_001A968C_next) = {
#include "data_inc/D_001A968C_next.inc"
};

s32 g_nibble_weights_table[16] DATA_SECTION(D_001A9720) = {
#include "data_inc/D_001A9720.inc"
};

u32 D_001A9720_next[] DATA_SECTION(D_001A9720_next) = {
#include "data_inc/D_001A9720_next.inc"
};

s32 g_restore_counter DATA_SECTION(D_001A9968) = 0;

char g_str_save_load_packet[24] DATA_SECTION(D_001A9970) = {
#include "data_inc/D_001A9970.inc"
};

char g_str_memcard_magic_a[8] DATA_SECTION(D_001A9988) = {
#include "data_inc/D_001A9988.inc"
};

char g_str_memcard_magic_b[8] DATA_SECTION(D_001A9990) = {
#include "data_inc/D_001A9990.inc"
};

char g_str_memcard_name_format[8] DATA_SECTION(D_001A9998) = {
#include "data_inc/D_001A9998.inc"
};

char g_str_memcard_name_message[16] DATA_SECTION(D_001A99A0) = {
#include "data_inc/D_001A99A0.inc"
};

char g_str_memcard_dir_message[24] DATA_SECTION(D_001A99B0) = {
#include "data_inc/D_001A99B0.inc"
};

char g_str_memcard_slot_format_a[32] DATA_SECTION(D_001A99C8) = {
#include "data_inc/D_001A99C8.inc"
};

char g_str_memcard_slot_format_b[32] DATA_SECTION(D_001A99E8) = {
#include "data_inc/D_001A99E8.inc"
};

char g_str_memcard_slot_format_c[] DATA_SECTION(D_001A9A08) = {
#include "data_inc/D_001A9A08.inc"
};

char g_str_memcard_problem_message[40] DATA_SECTION(D_001A9A28) = {
#include "data_inc/D_001A9A28.inc"
};

s32 g_ship_weapon_menu_depth DATA_SECTION(D_001A9A50) = 0;

s32 g_ship_weapon_menu_enabled DATA_SECTION(D_001A9A54) = 0;

s32 g_ship_weapon_menu_result DATA_SECTION(D_001A9A58) = {
#include "data_inc/D_001A9A58.inc"
};

char g_ship_weapon_menu_list DATA_SECTION(D_001A9A60) = {
#include "data_inc/D_001A9A60.inc"
};

u8 D_001A9A60_next DATA_SECTION(D_001A9A60_next) = {
#include "data_inc/D_001A9A60_next.inc"
};

s16 D_001A9A60_next2 DATA_SECTION(D_001A9A60_next2) = {
#include "data_inc/D_001A9A60_next2.inc"
};

f32 D_001A9A60_next3 DATA_SECTION(D_001A9A60_next3) = {
#include "data_inc/D_001A9A60_next3.inc"
};

u32 D_001A9A60_next4[] DATA_SECTION(D_001A9A60_next4) = {
#include "data_inc/D_001A9A60_next4.inc"
};

char g_ship_weapon_menu_circle DATA_SECTION(D_001A9AB8) = {
#include "data_inc/D_001A9AB8.inc"
};

s32 D_001A9AB8_next DATA_SECTION(D_001A9AB8_next) = {
#include "data_inc/D_001A9AB8_next.inc"
};

u32 D_001A9AB8_next2[] DATA_SECTION(D_001A9AB8_next2) = {
#include "data_inc/D_001A9AB8_next2.inc"
};

s32 g_ship_weapon_menu_slots[4] DATA_SECTION(D_001A9AC8) = {
#include "data_inc/D_001A9AC8.inc"
};

s32 g_ship_weapon_menu_held DATA_SECTION(D_001A9AD8) = 0;

u32 D_001A9AD8_next[] DATA_SECTION(D_001A9AD8_next) = {
#include "data_inc/D_001A9AD8_next.inc"
};

f32 g_map_fallback_x DATA_SECTION(D_001A9B20) = {
#include "data_inc/D_001A9B20.inc"
};

f32 g_map_fallback_y DATA_SECTION(D_001A9B24) = {
#include "data_inc/D_001A9B24.inc"
};

u32 D_001A9B24_next[] DATA_SECTION(D_001A9B24_next) = {
#include "data_inc/D_001A9B24_next.inc"
};

s32 g_map_selector_enabled DATA_SECTION(D_001A9DB0) = 0;

u32 D_001A9DB0_next[] DATA_SECTION(D_001A9DB0_next) = {
#include "data_inc/D_001A9DB0_next.inc"
};

s32 g_arena_challenge_index DATA_SECTION(D_001A9E70) = {
#include "data_inc/D_001A9E70.inc"
};

void *g_particle_drift_target DATA_SECTION(D_001A9E74) = 0;

char g_str_reward_debug_format[28] DATA_SECTION(D_001A9E78) = {
#include "data_inc/D_001A9E78.inc"
};

Ord3 g_quat_next_axis_table DATA_SECTION(D_001A9EA0) = {
#include "data_inc/D_001A9EA0.inc"
};

char D_001A9EA0_next[] DATA_SECTION(D_001A9EA0_next) = {
#include "data_inc/D_001A9EA0_next.inc"
};

BurstColors g_burst_colors_a DATA_SECTION(D_001A9F20) = {
#include "data_inc/D_001A9F20.inc"
};

BurstColors g_burst_colors_b DATA_SECTION(D_001A9F38) = {
#include "data_inc/D_001A9F38.inc"
};

u32 D_001A9F38_next[] DATA_SECTION(D_001A9F38_next) = {
#include "data_inc/D_001A9F38_next.inc"
};

char g_str_bolt_pickup_message_a[16] DATA_SECTION(D_001A9F58) = {
#include "data_inc/D_001A9F58.inc"
};

char g_str_bolt_pickup_message_b[16] DATA_SECTION(D_001A9F68) = {
#include "data_inc/D_001A9F68.inc"
};

char g_str_bolt_pickup_message_c[16] DATA_SECTION(D_001A9F78) = {
#include "data_inc/D_001A9F78.inc"
};

char g_str_bolt_pickup_message_d[68] DATA_SECTION(D_001A9F88) = {
#include "data_inc/D_001A9F88.inc"
};

f32 g_ground_impact_height_offset DATA_SECTION(D_001A9FCC) = {
#include "data_inc/D_001A9FCC.inc"
};

f32 g_billboard_corners[4][4] DATA_SECTION(D_001A9FD0) = {
#include "data_inc/D_001A9FD0.inc"
};

u32 D_001A9FD0_next[] DATA_SECTION(D_001A9FD0_next) = {
#include "data_inc/D_001A9FD0_next.inc"
};

f32 g_debris_param DATA_SECTION(D_001AA030) = {
#include "data_inc/D_001AA030.inc"
};

char D_001AA030_next[] DATA_SECTION(D_001AA030_next) = {
#include "data_inc/D_001AA030_next.inc"
};

ControllerParamVector g_controller_param_vec_a DATA_SECTION(D_001AA060) = {
#include "data_inc/D_001AA060.inc"
};

ControllerParamVector g_controller_param_vec_b DATA_SECTION(D_001AA070) = {
#include "data_inc/D_001AA070.inc"
};

ControllerParamVector g_controller_param_vec_c DATA_SECTION(D_001AA080) = {
#include "data_inc/D_001AA080.inc"
};

ControllerParamVector g_controller_param_vec_d DATA_SECTION(D_001AA090) = {
#include "data_inc/D_001AA090.inc"
};

ControllerParamVector g_controller_param_vec_e DATA_SECTION(D_001AA0A0) = {
#include "data_inc/D_001AA0A0.inc"
};

ControllerParamVector g_controller_param_vec_f DATA_SECTION(D_001AA0B0) = {
#include "data_inc/D_001AA0B0.inc"
};

char D_001AA0B0_next[] DATA_SECTION(D_001AA0B0_next) = {
#include "data_inc/D_001AA0B0_next.inc"
};

u32 g_requested_setting_a[] DATA_SECTION(D_001AA0F0) = {
#include "data_inc/D_001AA0F0.inc"
};

s32 g_game_mode_delay DATA_SECTION(D_001AA0F4) = 0;

s32 g_requested_mode_arg_a DATA_SECTION(D_001AA0F8) = 0;

s32 g_requested_mode_arg_b DATA_SECTION(D_001AA0FC) = 0;

s32 g_game_mode_stack_depth DATA_SECTION(D_001AA100) = 0;

s32 g_requested_mode_done_flag DATA_SECTION(D_001AA104) = 0;

u32 D_001AA104_next[] DATA_SECTION(D_001AA104_next) = {
#include "data_inc/D_001AA104_next.inc"
};

f32 g_controller_velocity_limit DATA_SECTION(D_001AA108) = {
#include "data_inc/D_001AA108.inc"
};

u8 g_stream_sound_def[32] DATA_SECTION(D_001AA170) = {
#include "data_inc/D_001AA170.inc"
};

char D_001AA170_next[] DATA_SECTION(D_001AA170_next) = {
#include "data_inc/D_001AA170_next.inc"
};

char g_str_sound_message[24] DATA_SECTION(D_001AA198) = {
#include "data_inc/D_001AA198.inc"
};

char g_str_music_update_message_a[16] DATA_SECTION(D_001AA1B0) = {
#include "data_inc/D_001AA1B0.inc"
};

char g_str_music_update_message_b[16] DATA_SECTION(D_001AA1C0) = {
#include "data_inc/D_001AA1C0.inc"
};

char g_str_music_callback_message[24] DATA_SECTION(D_001AA1D0) = {
#include "data_inc/D_001AA1D0.inc"
};

char g_str_disc_read_break_message[16] DATA_SECTION(D_001AA1E8) = {
#include "data_inc/D_001AA1E8.inc"
};

u8 g_str_disc_read_message[40] DATA_SECTION(D_001AA1F8) = {
#include "data_inc/D_001AA1F8.inc"
};

char g_str_request_result_message[] DATA_SECTION(D_001AA220) = {
#include "data_inc/D_001AA220.inc"
};

PriceSeparators g_price_separators DATA_SECTION(D_001AA250) = {
#include "data_inc/D_001AA250.inc"
};

char D_001AA250_next[] DATA_SECTION(D_001AA250_next) = {
#include "data_inc/D_001AA250_next.inc"
};

char g_str_price_format[16] DATA_SECTION(D_001AA278) = {
#include "data_inc/D_001AA278.inc"
};

char g_str_dialogue_marker[] DATA_SECTION(D_001AA288) = {
#include "data_inc/D_001AA288.inc"
};

s32 g_dialogue_hud_key DATA_SECTION(D_001AA2B8) = {
#include "data_inc/D_001AA2B8.inc"
};

char D_001AA2B8_next[] DATA_SECTION(D_001AA2B8_next) = {
#include "data_inc/D_001AA2B8_next.inc"
};

s32 g_particle_fade_lifetime DATA_SECTION(D_001AA304) = {
#include "data_inc/D_001AA304.inc"
};

u32 D_001AA304_next[] DATA_SECTION(D_001AA304_next) = {
#include "data_inc/D_001AA304_next.inc"
};

f32 g_drift_scale_end_a DATA_SECTION(D_001AA318) = {
#include "data_inc/D_001AA318.inc"
};

f32 g_drift_scale_start_a DATA_SECTION(D_001AA31C) = {
#include "data_inc/D_001AA31C.inc"
};

u32 D_001AA31C_next[] DATA_SECTION(D_001AA31C_next) = {
#include "data_inc/D_001AA31C_next.inc"
};

f32 g_drift_scale_end_b DATA_SECTION(D_001AA338) = {
#include "data_inc/D_001AA338.inc"
};

f32 g_drift_scale_start_b DATA_SECTION(D_001AA33C) = {
#include "data_inc/D_001AA33C.inc"
};

u32 D_001AA33C_next[] DATA_SECTION(D_001AA33C_next) = {
#include "data_inc/D_001AA33C_next.inc"
};

f32 g_drift_decel_param DATA_SECTION(D_001AA348) = {
#include "data_inc/D_001AA348.inc"
};

f32 g_drift_rise_param DATA_SECTION(D_001AA34C) = {
#include "data_inc/D_001AA34C.inc"
};

GravityTable g_falling_drop_gravity DATA_SECTION(D_001AA350) = {
#include "data_inc/D_001AA350.inc"
};

u32 D_001AA350_next[] DATA_SECTION(D_001AA350_next) = {
#include "data_inc/D_001AA350_next.inc"
};

f32 g_tether_scale_a DATA_SECTION(D_001AA364) = {
#include "data_inc/D_001AA364.inc"
};

f32 g_tether_scale_b DATA_SECTION(D_001AA368) = {
#include "data_inc/D_001AA368.inc"
};

s32 D_001AA368_next DATA_SECTION(D_001AA368_next) = {
#include "data_inc/D_001AA368_next.inc"
};

f32 g_bounded_fade_offset DATA_SECTION(D_001AA380) = {
#include "data_inc/D_001AA380.inc"
};

f32 g_falling_spin_param DATA_SECTION(D_001AA384) = {
#include "data_inc/D_001AA384.inc"
};

u32 D_001AA384_next[] DATA_SECTION(D_001AA384_next) = {
#include "data_inc/D_001AA384_next.inc"
};

s32 g_bounce_split_chance DATA_SECTION(D_001AA39C) = {
#include "data_inc/D_001AA39C.inc"
};

u32 D_001AA39C_next[] DATA_SECTION(D_001AA39C_next) = {
#include "data_inc/D_001AA39C_next.inc"
};

s32 g_color_timer_decrement DATA_SECTION(D_001AA3B4) = {
#include "data_inc/D_001AA3B4.inc"
};

u32 D_001AA3B4_next[] DATA_SECTION(D_001AA3B4_next) = {
#include "data_inc/D_001AA3B4_next.inc"
};

f32 g_particle_side_length DATA_SECTION(D_001AA3C0) = {
#include "data_inc/D_001AA3C0.inc"
};

f32 g_drift_speed_range_low DATA_SECTION(D_001AA3CC) = {
#include "data_inc/D_001AA3CC.inc"
};

f32 g_drift_speed_range_high DATA_SECTION(D_001AA3D0) = {
#include "data_inc/D_001AA3D0.inc"
};

f32 g_drift_gravity_min DATA_SECTION(D_001AA3D4) = {
#include "data_inc/D_001AA3D4.inc"
};

f32 g_slow_fade_scale DATA_SECTION(D_001AA3D8) = {
#include "data_inc/D_001AA3D8.inc"
};

char D_001AA3D8_next[] DATA_SECTION(D_001AA3D8_next) = {
#include "data_inc/D_001AA3D8_next.inc"
};

s32 g_menu_action_callback_a DATA_SECTION(D_001AA420) = 0;

s32 g_menu_action_callback_b DATA_SECTION(D_001AA428) = 0;

s32 g_menu_action_callback_c DATA_SECTION(D_001AA42C) = {
#include "data_inc/D_001AA42C.inc"
};

s32 g_extras_unlock_flag_a DATA_SECTION(D_001AA430) = 0;

s32 g_extras_unlock_flag_b DATA_SECTION(D_001AA434) = 0;

s32 g_special_items_unlock_flag DATA_SECTION(D_001AA438) = 0;

s32 g_menu_panel_fill_color DATA_SECTION(D_001AA43C) = {
#include "data_inc/D_001AA43C.inc"
};

s32 g_label_default_color DATA_SECTION(D_001AA440) = {
#include "data_inc/D_001AA440.inc"
};

s32 D_001AA440_next DATA_SECTION(D_001AA440_next) = {
#include "data_inc/D_001AA440_next.inc"
};

u32 D_001AA440_next2[] DATA_SECTION(D_001AA440_next2) = {
#include "data_inc/D_001AA440_next2.inc"
};

s32 g_text_shadow_offset_x DATA_SECTION(D_001AA444) = {
#include "data_inc/D_001AA444.inc"
};

s32 g_text_shadow_offset_y DATA_SECTION(D_001AA448) = {
#include "data_inc/D_001AA448.inc"
};

s32 g_pause_panel_enabled_flags[14] DATA_SECTION(D_001AA450) = {
#include "data_inc/D_001AA450.inc"
};

u8 g_pause_camera_scale_vec[16] DATA_SECTION(D_001AA490) = {
#include "data_inc/D_001AA490.inc"
};

u8 g_pause_camera_copy_vec[16] DATA_SECTION(D_001AA4A0) = {
#include "data_inc/D_001AA4A0.inc"
};

u8 g_save_at_end_action[16] DATA_SECTION(D_001AA4B0) = {
#include "data_inc/D_001AA4B0.inc"
};

u32 D_001AA4B0_next[] DATA_SECTION(D_001AA4B0_next) = {
#include "data_inc/D_001AA4B0_next.inc"
};

s32 *g_map_id_list DATA_SECTION(D_001AA4F0) = {
#include "data_inc/D_001AA4F0.inc"
};

u16 D_001AA4F0_next[] DATA_SECTION(D_001AA4F0_next) = {
#include "data_inc/D_001AA4F0_next.inc"
};

char g_str_text_id_debug_fmt[40] DATA_SECTION(D_001AA590) = {
#include "data_inc/D_001AA590.inc"
};

s32 g_menu_action_target_0 DATA_SECTION(D_001AA6B8) = {
#include "data_inc/D_001AA6B8.inc"
};

s32 D_001AA6B8_next DATA_SECTION(D_001AA6B8_next) = {
#include "data_inc/D_001AA6B8_next.inc"
};

u32 D_001AA6B8_next2[] DATA_SECTION(D_001AA6B8_next2) = {
#include "data_inc/D_001AA6B8_next2.inc"
};

s32 g_menu_action_target_1 DATA_SECTION(D_001AA6D0) = {
#include "data_inc/D_001AA6D0.inc"
};

s32 D_001AA6D0_next DATA_SECTION(D_001AA6D0_next) = {
#include "data_inc/D_001AA6D0_next.inc"
};

u32 D_001AA6D0_next2[] DATA_SECTION(D_001AA6D0_next2) = {
#include "data_inc/D_001AA6D0_next2.inc"
};

s32 g_menu_action_target_2 DATA_SECTION(D_001AA6E8) = {
#include "data_inc/D_001AA6E8.inc"
};

s32 D_001AA6E8_next DATA_SECTION(D_001AA6E8_next) = {
#include "data_inc/D_001AA6E8_next.inc"
};

u32 D_001AA6E8_next2[] DATA_SECTION(D_001AA6E8_next2) = {
#include "data_inc/D_001AA6E8_next2.inc"
};

s32 g_menu_action_target_3 DATA_SECTION(D_001AA700) = {
#include "data_inc/D_001AA700.inc"
};

s32 D_001AA700_next DATA_SECTION(D_001AA700_next) = {
#include "data_inc/D_001AA700_next.inc"
};

u32 D_001AA700_next2[] DATA_SECTION(D_001AA700_next2) = {
#include "data_inc/D_001AA700_next2.inc"
};

s32 g_menu_action_target_4 DATA_SECTION(D_001AA718) = {
#include "data_inc/D_001AA718.inc"
};

s32 D_001AA718_next DATA_SECTION(D_001AA718_next) = {
#include "data_inc/D_001AA718_next.inc"
};

u32 D_001AA718_next2[] DATA_SECTION(D_001AA718_next2) = {
#include "data_inc/D_001AA718_next2.inc"
};

s32 g_menu_action_target_5 DATA_SECTION(D_001AA730) = {
#include "data_inc/D_001AA730.inc"
};

s32 D_001AA730_next DATA_SECTION(D_001AA730_next) = {
#include "data_inc/D_001AA730_next.inc"
};

u32 D_001AA730_next2[] DATA_SECTION(D_001AA730_next2) = {
#include "data_inc/D_001AA730_next2.inc"
};

s32 g_menu_action_target_6 DATA_SECTION(D_001AA748) = {
#include "data_inc/D_001AA748.inc"
};

s32 D_001AA748_next DATA_SECTION(D_001AA748_next) = {
#include "data_inc/D_001AA748_next.inc"
};

u32 D_001AA748_next2[] DATA_SECTION(D_001AA748_next2) = {
#include "data_inc/D_001AA748_next2.inc"
};

InputEntry g_selection_menu_rows[5] DATA_SECTION(D_001AA7D8) = {
#include "data_inc/D_001AA7D8.inc"
};

SelectionRow g_grid_menu_selection_rows[3] DATA_SECTION(D_001AA810) = {
#include "data_inc/D_001AA810.inc"
};

char g_item_grid_second_mode_desc[6] DATA_SECTION(D_001AA830) = {
#include "data_inc/D_001AA830.inc"
};

char g_item_grid_fourth_mode_desc[40] DATA_SECTION(D_001AA870) = {
#include "data_inc/D_001AA870.inc"
};

SelectionEntry g_item_grid_second_mode_rows[41] DATA_SECTION(D_001AA898) = {
#include "data_inc/D_001AA898.inc"
};

s32 g_choice_slide_values DATA_SECTION(D_001AAA38) = {
#include "data_inc/D_001AAA38.inc"
};

s32 D_001AAA38_next DATA_SECTION(D_001AAA38_next) = {
#include "data_inc/D_001AAA38_next.inc"
};

u32 D_001AAA38_next2[] DATA_SECTION(D_001AAA38_next2) = {
#include "data_inc/D_001AAA38_next2.inc"
};

ListEntry g_stream_list_entries[] DATA_SECTION(D_001AAB48) = {
#include "data_inc/D_001AAB48.inc"
};

u32 D_001AAB48_next[] DATA_SECTION(D_001AAB48_next) = {
#include "data_inc/D_001AAB48_next.inc"
};

s32 g_unlock_text_ids DATA_SECTION(D_001AB29C) = {
#include "data_inc/D_001AB29C.inc"
};

u32 D_001AB29C_next[] DATA_SECTION(D_001AB29C_next) = {
#include "data_inc/D_001AB29C_next.inc"
};

char g_menu_object_data_a DATA_SECTION(D_001AB628) = {
#include "data_inc/D_001AB628.inc"
};

u8 D_001AB628_next DATA_SECTION(D_001AB628_next) = {
#include "data_inc/D_001AB628_next.inc"
};

s16 D_001AB628_next2 DATA_SECTION(D_001AB628_next2) = {
#include "data_inc/D_001AB628_next2.inc"
};

s32 D_001AB628_next3 DATA_SECTION(D_001AB628_next3) = {
#include "data_inc/D_001AB628_next3.inc"
};

u32 D_001AB628_next4[] DATA_SECTION(D_001AB628_next4) = {
#include "data_inc/D_001AB628_next4.inc"
};

char g_menu_object_data_b DATA_SECTION(D_001AB658) = {
#include "data_inc/D_001AB658.inc"
};

u8 D_001AB658_next DATA_SECTION(D_001AB658_next) = {
#include "data_inc/D_001AB658_next.inc"
};

s16 D_001AB658_next2 DATA_SECTION(D_001AB658_next2) = {
#include "data_inc/D_001AB658_next2.inc"
};

s32 D_001AB658_next3 DATA_SECTION(D_001AB658_next3) = {
#include "data_inc/D_001AB658_next3.inc"
};

u32 D_001AB658_next4[] DATA_SECTION(D_001AB658_next4) = {
#include "data_inc/D_001AB658_next4.inc"
};

s32 g_pause_widgets_active DATA_SECTION(D_001AB7A4) = {
#include "data_inc/D_001AB7A4.inc"
};

s32 g_pause_sprite_values[1] DATA_SECTION(D_001AB7A8) = {
#include "data_inc/D_001AB7A8.inc"
};

u32 D_001AB7A8_next[] DATA_SECTION(D_001AB7A8_next) = {
#include "data_inc/D_001AB7A8_next.inc"
};

s32 g_start_menu_texts[1] DATA_SECTION(D_001AB7D0) = {
#include "data_inc/D_001AB7D0.inc"
};

s32 D_001AB7D0_next DATA_SECTION(D_001AB7D0_next) = {
#include "data_inc/D_001AB7D0_next.inc"
};

u32 D_001AB7D0_next2[] DATA_SECTION(D_001AB7D0_next2) = {
#include "data_inc/D_001AB7D0_next2.inc"
};

s32 g_race_menu_texts[1] DATA_SECTION(D_001AB7F0) = {
#include "data_inc/D_001AB7F0.inc"
};

s32 D_001AB7F0_next DATA_SECTION(D_001AB7F0_next) = {
#include "data_inc/D_001AB7F0_next.inc"
};

u32 D_001AB7F0_next2[] DATA_SECTION(D_001AB7F0_next2) = {
#include "data_inc/D_001AB7F0_next2.inc"
};

s32 g_challenge_menu_texts[1] DATA_SECTION(D_001AB808) = {
#include "data_inc/D_001AB808.inc"
};

s32 D_001AB808_next DATA_SECTION(D_001AB808_next) = {
#include "data_inc/D_001AB808_next.inc"
};

u32 D_001AB808_next2[] DATA_SECTION(D_001AB808_next2) = {
#include "data_inc/D_001AB808_next2.inc"
};

s32 g_challenge_short_menu_texts[1] DATA_SECTION(D_001AB820) = {
#include "data_inc/D_001AB820.inc"
};

s32 D_001AB820_next DATA_SECTION(D_001AB820_next) = {
#include "data_inc/D_001AB820_next.inc"
};

u32 D_001AB820_next2[] DATA_SECTION(D_001AB820_next2) = {
#include "data_inc/D_001AB820_next2.inc"
};

s32 g_short_menu_texts[1] DATA_SECTION(D_001AB830) = {
#include "data_inc/D_001AB830.inc"
};

s32 D_001AB830_next DATA_SECTION(D_001AB830_next) = {
#include "data_inc/D_001AB830_next.inc"
};

s32 g_pause_widget_icons_a[1] DATA_SECTION(D_001AB838) = {0};

f32 D_001AB838_next DATA_SECTION(D_001AB838_next) = {
#include "data_inc/D_001AB838_next.inc"
};

f32 D_001AB838_next2[] DATA_SECTION(D_001AB838_next2) = {
#include "data_inc/D_001AB838_next2.inc"
};

s32 g_pause_widget_icons_b[1] DATA_SECTION(D_001AB850) = {0};

f32 D_001AB850_next DATA_SECTION(D_001AB850_next) = {
#include "data_inc/D_001AB850_next.inc"
};

f32 D_001AB850_next2[] DATA_SECTION(D_001AB850_next2) = {
#include "data_inc/D_001AB850_next2.inc"
};

s32 g_pause_widget_icons_c[1] DATA_SECTION(D_001AB890) = {0};

f32 D_001AB890_next DATA_SECTION(D_001AB890_next) = {
#include "data_inc/D_001AB890_next.inc"
};

f32 D_001AB890_next2[] DATA_SECTION(D_001AB890_next2) = {
#include "data_inc/D_001AB890_next2.inc"
};

s32 g_pause_widget_icons_d[1] DATA_SECTION(D_001AB8D0) = {0};

f32 D_001AB8D0_next DATA_SECTION(D_001AB8D0_next) = {
#include "data_inc/D_001AB8D0_next.inc"
};

f32 D_001AB8D0_next2[] DATA_SECTION(D_001AB8D0_next2) = {
#include "data_inc/D_001AB8D0_next2.inc"
};

s32 g_level_select_row_height DATA_SECTION(D_001AB8F4) = {
#include "data_inc/D_001AB8F4.inc"
};

s32 g_level_select_list_top DATA_SECTION(D_001AB8F8) = 0;

char g_str_level_select_row_fmt[16] DATA_SECTION(D_001AB900) = {
#include "data_inc/D_001AB900.inc"
};

s32 g_pause_menu_busy_flag DATA_SECTION(D_001AB910) = 0;

s32 D_001AB910_next DATA_SECTION(D_001AB910_next) = {
#include "data_inc/D_001AB910_next.inc"
};

u32 D_001AB910_next2[] DATA_SECTION(D_001AB910_next2) = {
#include "data_inc/D_001AB910_next2.inc"
};

s32 g_pause_debug_flag_a DATA_SECTION(D_001AB91C) = {
#include "data_inc/D_001AB91C.inc"
};

char g_str_pause_debug_a[8] DATA_SECTION(D_001AB920) = {
#include "data_inc/D_001AB920.inc"
};

char g_str_pause_debug_b[4] DATA_SECTION(D_001AB928) = {
#include "data_inc/D_001AB928.inc"
};

s32 g_pause_debug_flag_b DATA_SECTION(D_001AB92C) = {
#include "data_inc/D_001AB92C.inc"
};

s32 g_pause_second_pass_flag DATA_SECTION(D_001AB930) = {
#include "data_inc/D_001AB930.inc"
};

CheatIdTable g_cheat_id_table DATA_SECTION(D_001AB938) = {
#include "data_inc/D_001AB938.inc"
};

CheatStringTable g_cheat_string_table DATA_SECTION(D_001AB958) = {
#include "data_inc/D_001AB958.inc"
};

s32 D_001AB958_next DATA_SECTION(D_001AB958_next) = {
#include "data_inc/D_001AB958_next.inc"
};

u32 D_001AB958_next2[] DATA_SECTION(D_001AB958_next2) = {
#include "data_inc/D_001AB958_next2.inc"
};

s32 g_label_origin_y DATA_SECTION(D_001AB974) = {
#include "data_inc/D_001AB974.inc"
};

u32 D_001AB974_next[] DATA_SECTION(D_001AB974_next) = {
#include "data_inc/D_001AB974_next.inc"
};

s32 g_label_line_height DATA_SECTION(D_001AB984) = {
#include "data_inc/D_001AB984.inc"
};

char g_str_label_text_a[8] DATA_SECTION(D_001AB988) = {
#include "data_inc/D_001AB988.inc"
};

char g_str_label_text_b[8] DATA_SECTION(D_001AB990) = {0};

char g_str_two_string_fmt[8] DATA_SECTION(D_001AB998) = {
#include "data_inc/D_001AB998.inc"
};

u32 D_001AB998_next[] DATA_SECTION(D_001AB998_next) = {
#include "data_inc/D_001AB998_next.inc"
};

char g_str_label_text_c[8] DATA_SECTION(D_001AB9A0) = {
#include "data_inc/D_001AB9A0.inc"
};

s32 g_label_centered_flag DATA_SECTION(D_001AB9A8) = {
#include "data_inc/D_001AB9A8.inc"
};

s32 g_label_outline_flag DATA_SECTION(D_001AB9AC) = 0;

s32 g_monsterpedia_cursor DATA_SECTION(D_001AB9B0) = {
#include "data_inc/D_001AB9B0.inc"
};

s32 g_item_list_prev_row DATA_SECTION(D_001AB9B4) = {
#include "data_inc/D_001AB9B4.inc"
};

s32 g_item_list_next_row DATA_SECTION(D_001AB9B8) = {
#include "data_inc/D_001AB9B8.inc"
};

s32 g_menu_title_y_a DATA_SECTION(D_001AB9BC) = {
#include "data_inc/D_001AB9BC.inc"
};

char g_str_menu_line_fmt[8] DATA_SECTION(D_001AB9C0) = {
#include "data_inc/D_001AB9C0.inc"
};

char g_str_menu_plain_text[16] DATA_SECTION(D_001AB9C8) = {
#include "data_inc/D_001AB9C8.inc"
};

char g_str_count_fmt[8] DATA_SECTION(D_001AB9D8) = {
#include "data_inc/D_001AB9D8.inc"
};

f32 g_menu_screen_y_scale_a DATA_SECTION(D_001AB9E0) = {
#include "data_inc/D_001AB9E0.inc"
};

f32 g_menu_screen_y_scale_b DATA_SECTION(D_001AB9E4) = {
#include "data_inc/D_001AB9E4.inc"
};

f32 g_menu_screen_y_scale_c DATA_SECTION(D_001AB9E8) = {
#include "data_inc/D_001AB9E8.inc"
};

s32 g_unlockable_options_cursor DATA_SECTION(D_001AB9EC) = 0;

s32 g_menu_title_y_b DATA_SECTION(D_001AB9F0) = {
#include "data_inc/D_001AB9F0.inc"
};

char g_str_localized_text_fmt[4] DATA_SECTION(D_001AB9F8) = {
#include "data_inc/D_001AB9F8.inc"
};

s32 g_skill_points_cursor DATA_SECTION(D_001AB9FC) = 0;

s32 g_menu_title_y_c DATA_SECTION(D_001ABA00) = {
#include "data_inc/D_001ABA00.inc"
};

s32 g_extras_page_cursor DATA_SECTION(D_001ABA04) = 0;

s32 g_extras_page_unlocked[1] DATA_SECTION(D_001ABA08) = {
#include "data_inc/D_001ABA08.inc"
};

s32 g_extras_entries_unlocked DATA_SECTION(D_001ABA0C) = {
#include "data_inc/D_001ABA0C.inc"
};

u32 D_001ABA0C_next[] DATA_SECTION(D_001ABA0C_next) = {
#include "data_inc/D_001ABA0C_next.inc"
};

s32 g_extras_list_title_y DATA_SECTION(D_001ABA1C) = {
#include "data_inc/D_001ABA1C.inc"
};

s32 g_movie_list_cursor DATA_SECTION(D_001ABA20) = 0;

s32 g_movie_list_title_y DATA_SECTION(D_001ABA24) = {
#include "data_inc/D_001ABA24.inc"
};

s32 g_eight_entry_cursor DATA_SECTION(D_001ABA28) = 0;

u8 g_special_item_collected_flags[] DATA_SECTION(D_001ABA30) = {
#include "data_inc/D_001ABA30.inc"
};

u8 g_special_item_collected_b DATA_SECTION(D_001ABA31) = {
#include "data_inc/D_001ABA31.inc"
};

u8 g_special_item_collected_c DATA_SECTION(D_001ABA32) = {
#include "data_inc/D_001ABA32.inc"
};

u8 g_special_item_collected_d DATA_SECTION(D_001ABA33) = {
#include "data_inc/D_001ABA33.inc"
};

u8 g_special_item_collected_e DATA_SECTION(D_001ABA34) = {
#include "data_inc/D_001ABA34.inc"
};

u8 g_special_item_collected_f DATA_SECTION(D_001ABA35) = {
#include "data_inc/D_001ABA35.inc"
};

u8 g_special_item_collected_g DATA_SECTION(D_001ABA36) = {
#include "data_inc/D_001ABA36.inc"
};

u8 g_special_item_collected_h DATA_SECTION(D_001ABA37) = {
#include "data_inc/D_001ABA37.inc"
};

s32 g_entry_list_title_y DATA_SECTION(D_001ABA38) = {
#include "data_inc/D_001ABA38.inc"
};

s32 g_extras_menu_cursor DATA_SECTION(D_001ABA3C) = 0;

s32 g_extras_menu_enabled_flags[1] DATA_SECTION(D_001ABA40) = {0};

s32 g_extras_menu_title_y DATA_SECTION(D_001ABA54) = {
#include "data_inc/D_001ABA54.inc"
};

s32 g_page_viewer_long_cursor DATA_SECTION(D_001ABA58) = 0;

s32 g_001ABA5C DATA_SECTION(g_001ABA5C) = {
#include "data_inc/g_001ABA5C.inc"
};

s32 g_page_viewer_short_cursor DATA_SECTION(D_001ABA60) = 0;

s32 g_scroll_list_repeat_timer DATA_SECTION(D_001ABA68) = 0;

s32 g_paged_screen_title_y DATA_SECTION(D_001ABA6C) = {
#include "data_inc/D_001ABA6C.inc"
};

s32 g_toggle_option_title_y DATA_SECTION(D_001ABA70) = {
#include "data_inc/D_001ABA70.inc"
};

s32 g_preview_selection DATA_SECTION(D_001ABA74) = 0;

MenuCorners g_options_menu_corners DATA_SECTION(D_001ABA78) = {
#include "data_inc/D_001ABA78.inc"
};

s32 g_ui_screen_height_param DATA_SECTION(D_001ABA80) = {
#include "data_inc/D_001ABA80.inc"
};

s32 g_popup_text_offset_x DATA_SECTION(D_001ABA88) = {
#include "data_inc/D_001ABA88.inc"
};

s32 g_popup_text_offset_y DATA_SECTION(D_001ABA8C) = {
#include "data_inc/D_001ABA8C.inc"
};

s32 g_popup_box_x DATA_SECTION(D_001ABA90) = {
#include "data_inc/D_001ABA90.inc"
};

s32 g_popup_box_y DATA_SECTION(D_001ABA94) = {
#include "data_inc/D_001ABA94.inc"
};

s32 g_popup_right_text_offset_x DATA_SECTION(D_001ABA98) = {
#include "data_inc/D_001ABA98.inc"
};

s32 g_popup_right_text_offset_y DATA_SECTION(D_001ABA9C) = {
#include "data_inc/D_001ABA9C.inc"
};

s32 g_choice_slide_choice DATA_SECTION(D_001ABAA0) = {
#include "data_inc/D_001ABAA0.inc"
};

u32 g_001ABAA8[] DATA_SECTION(g_001ABAA8) = {
#include "data_inc/g_001ABAA8.inc"
};

s32 g_popup_simple_offset_a DATA_SECTION(D_001ABAAC) = {
#include "data_inc/D_001ABAAC.inc"
};

u32 g_001ABAB0[] DATA_SECTION(g_001ABAB0) = {
#include "data_inc/g_001ABAB0.inc"
};

s32 g_popup_simple_y DATA_SECTION(D_001ABAB4) = {
#include "data_inc/D_001ABAB4.inc"
};

u32 g_001ABAB8[] DATA_SECTION(g_001ABAB8) = {
#include "data_inc/g_001ABAB8.inc"
};

s32 g_popup_simple_offset_b DATA_SECTION(D_001ABABC) = {
#include "data_inc/D_001ABABC.inc"
};

char g_001ABAC0[] DATA_SECTION(g_001ABAC0) = {
#include "data_inc/g_001ABAC0.inc"
};

char g_str_render_text_fmt[16] DATA_SECTION(D_001ABAC8) = {
#include "data_inc/D_001ABAC8.inc"
};

s32 g_grid_cell_width DATA_SECTION(D_001ABAD8) = {
#include "data_inc/D_001ABAD8.inc"
};

s32 g_grid_cell_height DATA_SECTION(D_001ABADC) = {
#include "data_inc/D_001ABADC.inc"
};

s32 D_001ABADC_next DATA_SECTION(D_001ABADC_next) = {
#include "data_inc/D_001ABADC_next.inc"
};

s32 D_001ABADC_next2 DATA_SECTION(D_001ABADC_next2) = {
#include "data_inc/D_001ABADC_next2.inc"
};

s32 g_grid_cell_gap DATA_SECTION(D_001ABAE8) = {
#include "data_inc/D_001ABAE8.inc"
};

char g_str_save_slot_score_fmt[] DATA_SECTION(D_001ABAF0) = {
#include "data_inc/D_001ABAF0.inc"
};

char g_str_save_slot_thousands_fmt[8] DATA_SECTION(D_001ABB20) = {
#include "data_inc/D_001ABB20.inc"
};

s32 g_menu_flag_b DATA_SECTION(D_001ABB28) = 0;

LanguageOffsets g_language_offsets DATA_SECTION(D_001ABB30) = {
#include "data_inc/D_001ABB30.inc"
};

s32 g_menu_texture_a_width DATA_SECTION(D_001ABB48) = {
#include "data_inc/D_001ABB48.inc"
};

char *g_menu_texture_a_data DATA_SECTION(D_001ABB4C) = {
#include "data_inc/D_001ABB4C.inc"
};

s32 g_menu_texture_a_height DATA_SECTION(D_001ABB50) = {
#include "data_inc/D_001ABB50.inc"
};

s32 g_menu_texture_a_extra DATA_SECTION(D_001ABB54) = {
#include "data_inc/D_001ABB54.inc"
};

s32 g_menu_texture_b_width DATA_SECTION(D_001ABB58) = {
#include "data_inc/D_001ABB58.inc"
};

char *g_menu_texture_b_data DATA_SECTION(D_001ABB5C) = {
#include "data_inc/D_001ABB5C.inc"
};

s32 g_menu_texture_b_height DATA_SECTION(D_001ABB60) = {
#include "data_inc/D_001ABB60.inc"
};

s32 g_menu_texture_b_extra DATA_SECTION(D_001ABB64) = {
#include "data_inc/D_001ABB64.inc"
};

u32 D_001ABB64_next[] DATA_SECTION(D_001ABB64_next) = {
#include "data_inc/D_001ABB64_next.inc"
};

u8 g_prompt_box_text[8] DATA_SECTION(D_001ABB78) = {
#include "data_inc/D_001ABB78.inc"
};

PromptBounds g_prompt_bounds_table[1] DATA_SECTION(D_001ABB80) = {
#include "data_inc/D_001ABB80.inc"
};

s32 g_ui_y_offset DATA_SECTION(D_001ABB8C) = {
#include "data_inc/D_001ABB8C.inc"
};

u8 g_menu_text_a[24] DATA_SECTION(D_001ABBA0) = {
#include "data_inc/D_001ABBA0.inc"
};

u8 g_menu_text_b[52] DATA_SECTION(D_001ABBB8) = {
#include "data_inc/D_001ABBB8.inc"
};

s32 g_save_location_line_height DATA_SECTION(D_001ABBEC) = {
#include "data_inc/D_001ABBEC.inc"
};

s32 g_save_slot_line_height DATA_SECTION(D_001ABBF0) = {
#include "data_inc/D_001ABBF0.inc"
};

s32 g_save_slot_gap DATA_SECTION(D_001ABBF4) = {
#include "data_inc/D_001ABBF4.inc"
};

s32 g_save_slot_icon_width DATA_SECTION(D_001ABBF8) = {
#include "data_inc/D_001ABBF8.inc"
};

s32 g_save_slot_icon_height DATA_SECTION(D_001ABBFC) = {
#include "data_inc/D_001ABBFC.inc"
};

s32 g_save_slot_extra_icon_offset DATA_SECTION(D_001ABC00) = {
#include "data_inc/D_001ABC00.inc"
};

s32 g_save_slot_text_x DATA_SECTION(D_001ABC04) = {
#include "data_inc/D_001ABC04.inc"
};

s32 g_save_slot_text_y_offset DATA_SECTION(D_001ABC08) = {
#include "data_inc/D_001ABC08.inc"
};

s32 g_save_slot_icon_x DATA_SECTION(D_001ABC10) = {
#include "data_inc/D_001ABC10.inc"
};

s32 g_save_slot_icon_y_table DATA_SECTION(D_001ABC14) = {
#include "data_inc/D_001ABC14.inc"
};

s32 g_save_slot_icon_z DATA_SECTION(D_001ABC18) = {
#include "data_inc/D_001ABC18.inc"
};

s32 g_save_slot_icon_size_table DATA_SECTION(D_001ABC1C) = {
#include "data_inc/D_001ABC1C.inc"
};

s32 g_save_slot_icon_alpha DATA_SECTION(D_001ABC20) = {
#include "data_inc/D_001ABC20.inc"
};

char g_str_save_slot_time_fmt[] DATA_SECTION(D_001ABC28) = {
#include "data_inc/D_001ABC28.inc"
};

char g_str_save_slot_score_millions_fmt[16] DATA_SECTION(D_001ABC38) = {
#include "data_inc/D_001ABC38.inc"
};

char g_str_save_slot_date_fmt[88] DATA_SECTION(D_001ABC48) = {
#include "data_inc/D_001ABC48.inc"
};

s32 g_unlock_code_length DATA_SECTION(D_001ABCA0) = 0;

s32 D_001ABCA0_next DATA_SECTION(D_001ABCA0_next) = {
#include "data_inc/D_001ABCA0_next.inc"
};

u32 D_001ABCA0_next2[] DATA_SECTION(D_001ABCA0_next2) = {
#include "data_inc/D_001ABCA0_next2.inc"
};

ShopEntry g_unlockable_shop_table[12] DATA_SECTION(D_001ABCD0) = {
#include "data_inc/D_001ABCD0.inc"
};

s16 g_extras_page_text_ids[] DATA_SECTION(D_001ABD00) = {
#include "data_inc/D_001ABD00.inc"
};

s16 g_entry_list_text_ids[8] DATA_SECTION(D_001ABD18) = {
#include "data_inc/D_001ABD18.inc"
};

s32 g_extras_menu_text_ids[6] DATA_SECTION(D_001ABD28) = {
#include "data_inc/D_001ABD28.inc"
};

s16 g_page_viewer_icon_table[20] DATA_SECTION(D_001ABD40) = {
#include "data_inc/D_001ABD40.inc"
};

u16 g_page_viewer_text_table[] DATA_SECTION(D_001ABD68) = {
#include "data_inc/D_001ABD68.inc"
};

s16 g_page_viewer_menu_text_table DATA_SECTION(D_001ABD6A) = {
#include "data_inc/D_001ABD6A.inc"
};

s32 D_001ABD6A_next DATA_SECTION(D_001ABD6A_next) = {
#include "data_inc/D_001ABD6A_next.inc"
};

u32 D_001ABD6A_next2[] DATA_SECTION(D_001ABD6A_next2) = {
#include "data_inc/D_001ABD6A_next2.inc"
};

s32 g_scene_switch_moby DATA_SECTION(D_001ABD80) = 0;

s32 g_moby_hide_mode_b DATA_SECTION(D_001ABD84) = {
#include "data_inc/D_001ABD84.inc"
};

s32 g_shadow_pass_table[2] DATA_SECTION(D_001ABD88) = {
#include "data_inc/D_001ABD88.inc"
};

char g_str_display_list_size[68] DATA_SECTION(D_001ABD90) = {
#include "data_inc/D_001ABD90.inc"
};

f32 g_transition_fov_scale DATA_SECTION(D_001ABDD4) = 0;

s32 g_sky_spr_buffers[2] DATA_SECTION(D_001ABDD8) = {
#include "data_inc/D_001ABDD8.inc"
};

s32 g_sky_spr_buffer_index DATA_SECTION(D_001ABDE0) = 0;

u32 D_001ABDE0_next[] DATA_SECTION(D_001ABDE0_next) = {
#include "data_inc/D_001ABDE0_next.inc"
};

char g_str_sound_status[160] DATA_SECTION(D_001ABE10) = {
#include "data_inc/D_001ABE10.inc"
};

s32 g_transition_pending_sound DATA_SECTION(D_001ABEB0) = 0;

s32 g_transition_matrix_init[16] DATA_SECTION(D_001ABEC0) = {
#include "data_inc/D_001ABEC0.inc"
};

s32 g_env_map_state DATA_SECTION(D_001ABF00) = {
#include "data_inc/D_001ABF00.inc"
};

s32 g_env_map_active DATA_SECTION(D_001ABF04) = {
#include "data_inc/D_001ABF04.inc"
};

s32 g_env_map_fade_timer DATA_SECTION(D_001ABF08) = 0;

s32 g_transition_flag DATA_SECTION(D_001ABF0C) = 0;

f32 g_transition_scale_factor DATA_SECTION(D_001ABF10) = {
#include "data_inc/D_001ABF10.inc"
};

char g_controller_params_a[16] DATA_SECTION(D_001ABF18) = {
#include "data_inc/D_001ABF18.inc"
};

char g_controller_params_b[16] DATA_SECTION(D_001ABF28) = {
#include "data_inc/D_001ABF28.inc"
};

char g_controller_params_c[16] DATA_SECTION(D_001ABF38) = {
#include "data_inc/D_001ABF38.inc"
};

char g_controller_params_d[16] DATA_SECTION(D_001ABF48) = {
#include "data_inc/D_001ABF48.inc"
};

char g_controller_params_e[16] DATA_SECTION(D_001ABF58) = {
#include "data_inc/D_001ABF58.inc"
};

char g_controller_params_f[16] DATA_SECTION(D_001ABF68) = {
#include "data_inc/D_001ABF68.inc"
};

f32 g_controller_params_g[] DATA_SECTION(D_001ABF78) = {
#include "data_inc/D_001ABF78.inc"
};

f32 g_hover_height_offset DATA_SECTION(D_001ABF84) = {
#include "data_inc/D_001ABF84.inc"
};

f32 g_hover_base_height DATA_SECTION(D_001ABF88) = 0;

f32 g_hover_height_current DATA_SECTION(D_001ABF8C) = 0;

char g_ground_shadow_header[32] DATA_SECTION(D_001ABF90) = {
#include "data_inc/D_001ABF90.inc"
};

char g_ground_shadow_matrix[64] DATA_SECTION(D_001ABFB0) = {
#include "data_inc/D_001ABFB0.inc"
};

EffectUV g_effect_uv_table[4] DATA_SECTION(D_001ABFF0) = {
#include "data_inc/D_001ABFF0.inc"
};

f32 D_001ABFF0_next[] DATA_SECTION(D_001ABFF0_next) = {
#include "data_inc/D_001ABFF0_next.inc"
};

s32 g_glow_quad_counts[2] DATA_SECTION(D_001AC040) = {
#include "data_inc/D_001AC040.inc"
};

void *g_glow_quad_tables[2] DATA_SECTION(D_001AC048) = {
#include "data_inc/D_001AC048.inc"
};

EffectRow g_glow_corner_template[4] DATA_SECTION(D_001AC050) = {
#include "data_inc/D_001AC050.inc"
};

f32 g_engine_flame_offsets DATA_SECTION(D_001AC090) = {
#include "data_inc/D_001AC090.inc"
};

f32 D_001AC090_next[] DATA_SECTION(D_001AC090_next) = {
#include "data_inc/D_001AC090_next.inc"
};

char g_transition_vec_a[16] DATA_SECTION(D_001AC0C0) = {
#include "data_inc/D_001AC0C0.inc"
};

char g_transition_vec_b[16] DATA_SECTION(D_001AC0D0) = {0};

char g_transition_fade_vec[16] DATA_SECTION(D_001AC120) = {
#include "data_inc/D_001AC120.inc"
};

f32 g_thruster_offset_a DATA_SECTION(D_001AC130) = 0;

f32 D_001AC130_next DATA_SECTION(D_001AC130_next) = {
#include "data_inc/D_001AC130_next.inc"
};

f32 D_001AC130_next2[] DATA_SECTION(D_001AC130_next2) = {
#include "data_inc/D_001AC130_next2.inc"
};

f32 g_thruster_offset_b DATA_SECTION(D_001AC140) = 0;

f32 D_001AC140_next DATA_SECTION(D_001AC140_next) = {
#include "data_inc/D_001AC140_next.inc"
};

f32 D_001AC140_next2[] DATA_SECTION(D_001AC140_next2) = {
#include "data_inc/D_001AC140_next2.inc"
};

f32 g_transition_fov_table[6] DATA_SECTION(D_001AC150) = {
#include "data_inc/D_001AC150.inc"
};

f32 g_transition_min_fov_table[6] DATA_SECTION(D_001AC168) = {
#include "data_inc/D_001AC168.inc"
};

char g_str_transition_debug[32] DATA_SECTION(D_001AC180) = {
#include "data_inc/D_001AC180.inc"
};

f32 g_exhaust_puff_offset[4] DATA_SECTION(D_001AC1A0) = {
#include "data_inc/D_001AC1A0.inc"
};

f32 g_hero_attach_offset[4] DATA_SECTION(D_001AC1B0) = {
#include "data_inc/D_001AC1B0.inc"
};

f32 g_companion_attach_offset[4] DATA_SECTION(D_001AC1C0) = {
#include "data_inc/D_001AC1C0.inc"
};

u32 D_001AC1C0_next[] DATA_SECTION(D_001AC1C0_next) = {
#include "data_inc/D_001AC1C0_next.inc"
};

char g_str_transition_handle[32] DATA_SECTION(D_001AC1E0) = {
#include "data_inc/D_001AC1E0.inc"
};

s32 g_backdrop_quad_offsets DATA_SECTION(D_001AC200) = {
#include "data_inc/D_001AC200.inc"
};

f32 D_001AC200_next DATA_SECTION(D_001AC200_next) = {
#include "data_inc/D_001AC200_next.inc"
};

f32 D_001AC200_next2[] DATA_SECTION(D_001AC200_next2) = {
#include "data_inc/D_001AC200_next2.inc"
};

f32 g_follower_pull_speed DATA_SECTION(D_001AC240) = {
#include "data_inc/D_001AC240.inc"
};

f32 g_follower_max_scale DATA_SECTION(D_001AC244) = {
#include "data_inc/D_001AC244.inc"
};

f32 g_follower_height_scale DATA_SECTION(D_001AC248) = {
#include "data_inc/D_001AC248.inc"
};

f32 D_001AC248_next DATA_SECTION(D_001AC248_next) = {
#include "data_inc/D_001AC248_next.inc"
};

u32 D_001AC248_next2[] DATA_SECTION(D_001AC248_next2) = {
#include "data_inc/D_001AC248_next2.inc"
};

char g_vu1_preset_b_packet[48] DATA_SECTION(D_001AC480) = {
#include "data_inc/D_001AC480.inc"
};

char g_vu1_preset_c_packet[48] DATA_SECTION(D_001AC4B0) = {
#include "data_inc/D_001AC4B0.inc"
};

f32 g_projection_params[4] DATA_SECTION(D_001AC6E0) = {0};

u32 D_001AC6E0_next[] DATA_SECTION(D_001AC6E0_next) = {
#include "data_inc/D_001AC6E0_next.inc"
};

u64 g_rect_header_packet[2] DATA_SECTION(D_001AC7E0) = {
#include "data_inc/D_001AC7E0.inc"
};

u64 g_rect_vertex_header_packet[2] DATA_SECTION(D_001AC7F0) = {
#include "data_inc/D_001AC7F0.inc"
};

char g_dma_packet_template_a[48] DATA_SECTION(D_001AC800) = {
#include "data_inc/D_001AC800.inc"
};

char g_hud_gradient_packet[] DATA_SECTION(D_001AC830) = {
#include "data_inc/D_001AC830.inc"
};

char g_glow_packet_template[160] DATA_SECTION(D_001AC8B0) = {
#include "data_inc/D_001AC8B0.inc"
};

char g_vu1_preset_a_packet[272] DATA_SECTION(D_001AC950) = {
#include "data_inc/D_001AC950.inc"
};

char g_level_render_pass_packet[] DATA_SECTION(D_001ACA60) = {
#include "data_inc/D_001ACA60.inc"
};

f32 g_fog_multiplier DATA_SECTION(D_001ACBD0) = 0;

u32 D_001ACBD0_next[] DATA_SECTION(D_001ACBD0_next) = {
#include "data_inc/D_001ACBD0_next.inc"
};

u8 g_cutscene_gap_sizes[27] DATA_SECTION(D_001AD030) = {
#include "data_inc/D_001AD030.inc"
};

u8 g_cutscene_gap_ends DATA_SECTION(D_001AD04B) = {
#include "data_inc/D_001AD04B.inc"
};

s32 D_001AD04B_next DATA_SECTION(D_001AD04B_next) = {
#include "data_inc/D_001AD04B_next.inc"
};

f32 D_001AD04B_next2[] DATA_SECTION(D_001AD04B_next2) = {
#include "data_inc/D_001AD04B_next2.inc"
};

s32 g_shop_bolts_level_override DATA_SECTION(D_001AD1B8) = 0;

u16 g_shop_bolts_level_alt DATA_SECTION(D_001AD1BC) = 0;

s32 g_shop_saved_bolts_level DATA_SECTION(D_001AD1C0) = 0;

s32 g_shop_saved_menu_mode DATA_SECTION(D_001AD1C4) = {
#include "data_inc/D_001AD1C4.inc"
};

char g_shop_preview_position[16] DATA_SECTION(D_001AD1D0) = {
#include "data_inc/D_001AD1D0.inc"
};

char g_shop_moby_offset_a[16] DATA_SECTION(D_001AD1E0) = {
#include "data_inc/D_001AD1E0.inc"
};

char g_shop_moby_offset_b[16] DATA_SECTION(D_001AD1F0) = {
#include "data_inc/D_001AD1F0.inc"
};

GravityTable g_shop_camera_vec DATA_SECTION(D_001AD200) = {
#include "data_inc/D_001AD200.inc"
};

char g_shop_moby_offset_c[16] DATA_SECTION(D_001AD210) = {
#include "data_inc/D_001AD210.inc"
};

char g_shop_camera_matrix_vec[16] DATA_SECTION(D_001AD220) = {
#include "data_inc/D_001AD220.inc"
};

s32 g_shop_sub_menu_flag DATA_SECTION(D_001AD230) = 0;

f32 g_shop_zoom_a DATA_SECTION(D_001AD234) = 0;

f32 g_shop_zoom_b DATA_SECTION(D_001AD238) = {
#include "data_inc/D_001AD238.inc"
};

u32 D_001AD238_next[] DATA_SECTION(D_001AD238_next) = {
#include "data_inc/D_001AD238_next.inc"
};

s32 g_shop_armor_text_ids[6] DATA_SECTION(D_001AD250) = {
#include "data_inc/D_001AD250.inc"
};

ShopSlotValueTable g_shop_slot_value_table DATA_SECTION(D_001AD268) = {
#include "data_inc/D_001AD268.inc"
};

char g_str_shop_message_format[80] DATA_SECTION(D_001AD2B8) = {
#include "data_inc/D_001AD2B8.inc"
};

ShopCloseTable g_shop_close_table DATA_SECTION(D_001AD308) = {
#include "data_inc/D_001AD308.inc"
};

u32 D_001AD308_next[] DATA_SECTION(D_001AD308_next) = {
#include "data_inc/D_001AD308_next.inc"
};

s32 g_ammo_scissor_x DATA_SECTION(D_001AD390) = {
#include "data_inc/D_001AD390.inc"
};

s32 g_ammo_scissor_y DATA_SECTION(D_001AD394) = {
#include "data_inc/D_001AD394.inc"
};

s32 g_ammo_scissor_width DATA_SECTION(D_001AD398) = {
#include "data_inc/D_001AD398.inc"
};

s32 g_ammo_scissor_height DATA_SECTION(D_001AD39C) = {
#include "data_inc/D_001AD39C.inc"
};

s32 g_ammo_frame_left_pad DATA_SECTION(D_001AD3A0) = {
#include "data_inc/D_001AD3A0.inc"
};

s32 g_ammo_frame_top_pad DATA_SECTION(D_001AD3A4) = {
#include "data_inc/D_001AD3A4.inc"
};

s32 g_ammo_frame_width_pad DATA_SECTION(D_001AD3A8) = {
#include "data_inc/D_001AD3A8.inc"
};

s32 g_ammo_frame_height_pad DATA_SECTION(D_001AD3AC) = {
#include "data_inc/D_001AD3AC.inc"
};

s32 g_ammo_icon_base_y DATA_SECTION(D_001AD3B0) = {
#include "data_inc/D_001AD3B0.inc"
};

s32 g_ammo_icon_offset_x DATA_SECTION(D_001AD3B4) = {
#include "data_inc/D_001AD3B4.inc"
};

s32 g_ammo_icon_size DATA_SECTION(D_001AD3B8) = {
#include "data_inc/D_001AD3B8.inc"
};

s32 g_ammo_icon_extra_y DATA_SECTION(D_001AD3BC) = {
#include "data_inc/D_001AD3BC.inc"
};

s32 g_ammo_icon_scale DATA_SECTION(D_001AD3C0) = {
#include "data_inc/D_001AD3C0.inc"
};

s32 g_ammo_icon_base_x DATA_SECTION(D_001AD3C8) = {
#include "data_inc/D_001AD3C8.inc"
};

s32 g_ammo_icon_extra_x DATA_SECTION(D_001AD3CC) = {
#include "data_inc/D_001AD3CC.inc"
};

char g_str_vendor_format[] DATA_SECTION(D_001AD3D0) = {
#include "data_inc/D_001AD3D0.inc"
};

s8 g_str_shop_message_a[48] DATA_SECTION(D_001AD468) = {
#include "data_inc/D_001AD468.inc"
};

s8 g_str_shop_message_b[40] DATA_SECTION(D_001AD498) = {
#include "data_inc/D_001AD498.inc"
};

s8 g_str_shop_message_c[40] DATA_SECTION(D_001AD4C0) = {
#include "data_inc/D_001AD4C0.inc"
};

s8 g_str_shop_message_d[24] DATA_SECTION(D_001AD4E8) = {
#include "data_inc/D_001AD4E8.inc"
};

PreviewClasses g_preview_classes DATA_SECTION(D_001AD500) = {
#include "data_inc/D_001AD500.inc"
};

u32 D_001AD500_next[] DATA_SECTION(D_001AD500_next) = {
#include "data_inc/D_001AD500_next.inc"
};

s32 g_packet_flags DATA_SECTION(D_001AD520) = 0;

char D_001AD520_next[] DATA_SECTION(D_001AD520_next) = {
#include "data_inc/D_001AD520_next.inc"
};

s8 g_str_dma_error_a[24] DATA_SECTION(D_001AD538) = {
#include "data_inc/D_001AD538.inc"
};

s8 g_str_dma_error_b[24] DATA_SECTION(D_001AD550) = {
#include "data_inc/D_001AD550.inc"
};

s8 g_str_dma_error_c[24] DATA_SECTION(D_001AD568) = {
#include "data_inc/D_001AD568.inc"
};

f32 D_001AD568_next[] DATA_SECTION(D_001AD568_next) = {
#include "data_inc/D_001AD568_next.inc"
};

u8 g_clear_color_r[1] DATA_SECTION(D_001AD580) = {
#include "data_inc/D_001AD580.inc"
};

u8 g_clear_color_g DATA_SECTION(D_001AD581) = {
#include "data_inc/D_001AD581.inc"
};

u8 g_clear_color_b DATA_SECTION(D_001AD582) = {
#include "data_inc/D_001AD582.inc"
};

u8 g_clear_color_a DATA_SECTION(D_001AD583) = {
#include "data_inc/D_001AD583.inc"
};

s32 g_display_config DATA_SECTION(D_001AD584) = {
#include "data_inc/D_001AD584.inc"
};

u32 D_001AD584_next[] DATA_SECTION(D_001AD584_next) = {
#include "data_inc/D_001AD584_next.inc"
};

s32 g_disturb_page_current DATA_SECTION(D_001AD5A4) = 0;

u32 D_001AD5A4_next[] DATA_SECTION(D_001AD5A4_next) = {
#include "data_inc/D_001AD5A4_next.inc"
};

s32 g_disturb_page_other DATA_SECTION(D_001AD5AC) = {
#include "data_inc/D_001AD5AC.inc"
};

u32 D_001AD5AC_next[] DATA_SECTION(D_001AD5AC_next) = {
#include "data_inc/D_001AD5AC_next.inc"
};

f32 g_disturb_grid_params[1] DATA_SECTION(D_001AD5C8) = {
#include "data_inc/D_001AD5C8.inc"
};

f32 g_surface_box_origin_y DATA_SECTION(D_001AD5CC) = {
#include "data_inc/D_001AD5CC.inc"
};

f32 g_surface_box_cell_x DATA_SECTION(D_001AD5D0) = {
#include "data_inc/D_001AD5D0.inc"
};

f32 g_surface_box_cell_y DATA_SECTION(D_001AD5D4) = {
#include "data_inc/D_001AD5D4.inc"
};

u32 D_001AD5D4_next[] DATA_SECTION(D_001AD5D4_next) = {
#include "data_inc/D_001AD5D4_next.inc"
};

s32 g_buy_back_label_x DATA_SECTION(D_001AD778) = {
#include "data_inc/D_001AD778.inc"
};

s32 g_buy_back_label_y DATA_SECTION(D_001AD77C) = {
#include "data_inc/D_001AD77C.inc"
};

s32 g_buy_back_label_x_step DATA_SECTION(D_001AD780) = {
#include "data_inc/D_001AD780.inc"
};

s32 g_preview_music_flag DATA_SECTION(D_001AD7E4) = 0;

s32 g_preview_timer DATA_SECTION(D_001AD7E8) = 0;

s32 g_turret_target_moby DATA_SECTION(D_001AD7EC) = 0;

s32 g_preview_frame_count DATA_SECTION(D_001AD7F8) = {
#include "data_inc/D_001AD7F8.inc"
};

s32 g_preview_start_frames_a DATA_SECTION(D_001AD7FC) = {
#include "data_inc/D_001AD7FC.inc"
};

s32 g_preview_start_frames_b DATA_SECTION(D_001AD800) = {
#include "data_inc/D_001AD800.inc"
};

s32 g_preview_start_frames_c DATA_SECTION(D_001AD804) = {
#include "data_inc/D_001AD804.inc"
};

f32 g_preview_basis_scale_a DATA_SECTION(D_001AD808) = {
#include "data_inc/D_001AD808.inc"
};

f32 g_preview_basis_scale_b DATA_SECTION(D_001AD80C) = {
#include "data_inc/D_001AD80C.inc"
};

f32 g_preview_basis_scale_c DATA_SECTION(D_001AD810) = {
#include "data_inc/D_001AD810.inc"
};

f32 g_preview_basis_scale_d DATA_SECTION(D_001AD814) = 0;

f32 g_preview_basis_scale_e DATA_SECTION(D_001AD818) = {
#include "data_inc/D_001AD818.inc"
};

f32 g_preview_size_scale DATA_SECTION(D_001AD81C) = {
#include "data_inc/D_001AD81C.inc"
};

u8 g_packet_chain_end_marker DATA_SECTION(D_001AD840) = {
#include "data_inc/D_001AD840.inc"
};

u8 D_001AD840_next DATA_SECTION(D_001AD840_next) = {
#include "data_inc/D_001AD840_next.inc"
};

s32 D_001AD840_next2 DATA_SECTION(D_001AD840_next2) = {
#include "data_inc/D_001AD840_next2.inc"
};

u32 D_001AD840_next3[] DATA_SECTION(D_001AD840_next3) = {
#include "data_inc/D_001AD840_next3.inc"
};

char g_str_assert_file[24] DATA_SECTION(D_001AD8B0) = {
#include "data_inc/D_001AD8B0.inc"
};

char g_str_assert_expr[32] DATA_SECTION(D_001AD8C8) = {
#include "data_inc/D_001AD8C8.inc"
};

char g_object_release_vtable[32] DATA_SECTION(D_001AD8E8) = {
#include "data_inc/D_001AD8E8.inc"
};

s32 g_meter_vtable_b DATA_SECTION(D_001AD908) = 0;

u32 D_001AD908_next[] DATA_SECTION(D_001AD908_next) = {
#include "data_inc/D_001AD908_next.inc"
};

s32 g_meter_vtable_a DATA_SECTION(D_001AD928) = 0;

u32 D_001AD928_next[] DATA_SECTION(D_001AD928_next) = {
#include "data_inc/D_001AD928_next.inc"
};

s8 g_object_cleanup_vtable_a[32] DATA_SECTION(D_001AD988) = {
#include "data_inc/D_001AD988.inc"
};

char g_object_type_table[32] DATA_SECTION(D_001AD9A8) = {
#include "data_inc/D_001AD9A8.inc"
};

char g_object_free_type_table[32] DATA_SECTION(D_001AD9C8) = {
#include "data_inc/D_001AD9C8.inc"
};

s32 g_progress_bar_context DATA_SECTION(D_001AD9E8) = {
#include "data_inc/D_001AD9E8.inc"
};

char D_001AD9F8[32] DATA_SECTION(D_001AD9F8) = {
#include "data_inc/D_001AD9F8.inc"
};

char D_001ADA18[32] DATA_SECTION(D_001ADA18) = {
#include "data_inc/D_001ADA18.inc"
};

char D_001ADA38[32] DATA_SECTION(D_001ADA38) = {
#include "data_inc/D_001ADA38.inc"
};

char D_001ADA58[32] DATA_SECTION(D_001ADA58) = {
#include "data_inc/D_001ADA58.inc"
};

char g_object_base_table[32] DATA_SECTION(D_001ADA78) = {
#include "data_inc/D_001ADA78.inc"
};

s32 g_movie_text_x DATA_SECTION(D_001ADAE8) = {
#include "data_inc/D_001ADAE8.inc"
};

s32 g_movie_text_y DATA_SECTION(D_001ADAEC) = {
#include "data_inc/D_001ADAEC.inc"
};

u32 g_mpeg_foreground_color DATA_SECTION(D_001ADAF0) = {
#include "data_inc/D_001ADAF0.inc"
};

u32 g_item_level_colors[4] DATA_SECTION(D_001ADAF8) = {
#include "data_inc/D_001ADAF8.inc"
};

u32 g_item_short_set_colors[2] DATA_SECTION(D_001ADB08) = {
#include "data_inc/D_001ADB08.inc"
};

s32 g_selected_item_material DATA_SECTION(D_001ADB10) = 0;

s32 g_grid_labels[4] DATA_SECTION(D_001ADB18) = {
#include "data_inc/D_001ADB18.inc"
};

s32 g_grid_offset[2] DATA_SECTION(D_001ADB28) = {
#include "data_inc/D_001ADB28.inc"
};

u32 D_001ADB28_next[] DATA_SECTION(D_001ADB28_next) = {
#include "data_inc/D_001ADB28_next.inc"
};

u32 g_radial_menu_field_data_first DATA_SECTION(D_001ADB30) = {
#include "data_inc/D_001ADB30.inc"
};

u32 D_001ADB30_next[] DATA_SECTION(D_001ADB30_next) = {
#include "data_inc/D_001ADB30_next.inc"
};

u32 g_radial_menu_field_data_second DATA_SECTION(D_001ADB38) = {
#include "data_inc/D_001ADB38.inc"
};

char g_str_text_bracket_name[16] DATA_SECTION(D_001ADB40) = {
#include "data_inc/D_001ADB40.inc"
};

char g_str_text_top_name[8] DATA_SECTION(D_001ADB50) = {
#include "data_inc/D_001ADB50.inc"
};

char g_str_framed_box_fmt_single_spaced[16] DATA_SECTION(D_001ADB58) = {
#include "data_inc/D_001ADB58.inc"
};

char g_str_framed_box_fmt_double_spaced[16] DATA_SECTION(D_001ADB68) = {
#include "data_inc/D_001ADB68.inc"
};

char g_str_framed_box_fmt_single_plain[24] DATA_SECTION(D_001ADB78) = {
#include "data_inc/D_001ADB78.inc"
};

char g_str_framed_box_fmt_double_plain[32] DATA_SECTION(D_001ADB90) = {
#include "data_inc/D_001ADB90.inc"
};

char g_str_framed_box_fmt_single_short[8] DATA_SECTION(D_001ADBB0) = {
#include "data_inc/D_001ADBB0.inc"
};

char g_str_framed_box_fmt_double_short[16] DATA_SECTION(D_001ADBB8) = {
#include "data_inc/D_001ADBB8.inc"
};

char g_str_string_format[4] DATA_SECTION(D_001ADBC8) = {
#include "data_inc/D_001ADBC8.inc"
};

char g_menu_widget_desc_first[8] DATA_SECTION(D_001ADC10) = {
#include "data_inc/D_001ADC10.inc"
};

char g_menu_widget_desc_second[8] DATA_SECTION(D_001ADC18) = {
#include "data_inc/D_001ADC18.inc"
};

char g_menu_widget_desc_third[8] DATA_SECTION(D_001ADC20) = {
#include "data_inc/D_001ADC20.inc"
};

char g_menu_widget_desc_fourth[8] DATA_SECTION(D_001ADC28) = {
#include "data_inc/D_001ADC28.inc"
};

char g_menu_hud_label_desc[8] DATA_SECTION(D_001ADC30) = {
#include "data_inc/D_001ADC30.inc"
};

char g_list_screen_hud_desc_first[8] DATA_SECTION(D_001ADC38) = {
#include "data_inc/D_001ADC38.inc"
};

char g_list_screen_hud_desc_second[16] DATA_SECTION(D_001ADC40) = {
#include "data_inc/D_001ADC40.inc"
};

char g_list_screen_hud_desc_third[16] DATA_SECTION(D_001ADC50) = {
#include "data_inc/D_001ADC50.inc"
};

char g_circle_menu_header_data[8] DATA_SECTION(D_001ADC80) = {0};

char g_circle_menu_icon_data[8] DATA_SECTION(D_001ADC88) = {
#include "data_inc/D_001ADC88.inc"
};

char g_list_screen_flag_bytes[8] DATA_SECTION(D_001ADCA0) = {
#include "data_inc/D_001ADCA0.inc"
};

char g_list_screen_hud_desc_a[16] DATA_SECTION(D_001ADCA8) = {
#include "data_inc/D_001ADCA8.inc"
};

char g_list_screen_hud_desc_b[8] DATA_SECTION(D_001ADCB8) = {
#include "data_inc/D_001ADCB8.inc"
};

char g_list_screen_hud_desc_c[8] DATA_SECTION(D_001ADCC0) = {
#include "data_inc/D_001ADCC0.inc"
};

char g_list_screen_hud_desc_d[8] DATA_SECTION(D_001ADCC8) = {
#include "data_inc/D_001ADCC8.inc"
};

char g_list_screen_hud_desc_e[16] DATA_SECTION(D_001ADCD0) = {
#include "data_inc/D_001ADCD0.inc"
};

ScreenPoint g_list_screen_title_pos DATA_SECTION(D_001ADCE0) = {
#include "data_inc/D_001ADCE0.inc"
};

ScreenPoint g_list_screen_list_pos DATA_SECTION(D_001ADCE8) = {
#include "data_inc/D_001ADCE8.inc"
};

ScreenPoint g_list_screen_prev_pos DATA_SECTION(D_001ADCF0) = {
#include "data_inc/D_001ADCF0.inc"
};

ScreenPoint g_list_screen_next_pos DATA_SECTION(D_001ADCF8) = {
#include "data_inc/D_001ADCF8.inc"
};

ScreenPoint g_list_screen_scale DATA_SECTION(D_001ADD00) = {
#include "data_inc/D_001ADD00.inc"
};

f32 g_circle_menu_label_offset_y DATA_SECTION(D_001ADD0C) = {
#include "data_inc/D_001ADD0C.inc"
};

s32 g_circle_menu_icon_offset_x DATA_SECTION(D_001ADD10) = {
#include "data_inc/D_001ADD10.inc"
};

s32 g_circle_menu_icon_offset_y DATA_SECTION(D_001ADD14) = {
#include "data_inc/D_001ADD14.inc"
};

f32 g_circle_menu_sin_scale DATA_SECTION(D_001ADD18) = {
#include "data_inc/D_001ADD18.inc"
};

f32 g_circle_menu_second_value_x DATA_SECTION(D_001ADD20) = {
#include "data_inc/D_001ADD20.inc"
};

f32 g_circle_menu_second_value_y DATA_SECTION(D_001ADD24) = {
#include "data_inc/D_001ADD24.inc"
};

f32 g_circle_menu_self_offset_x DATA_SECTION(D_001ADD28) = 0;

f32 g_circle_menu_self_offset_y DATA_SECTION(D_001ADD2C) = 0;

s32 g_circle_menu_icon_colors DATA_SECTION(D_001ADD30) = {
#include "data_inc/D_001ADD30.inc"
};

f32 D_001ADD30_next DATA_SECTION(D_001ADD30_next) = {
#include "data_inc/D_001ADD30_next.inc"
};

f32 D_001ADD30_next2[] DATA_SECTION(D_001ADD30_next2) = {
#include "data_inc/D_001ADD30_next2.inc"
};

s32 g_prompt_bar_slot_colors[2] DATA_SECTION(D_001ADD40) = {
#include "data_inc/D_001ADD40.inc"
};

u32 D_001ADD40_next[] DATA_SECTION(D_001ADD40_next) = {
#include "data_inc/D_001ADD40_next.inc"
};

char g_menu_hud_desc_title[8] DATA_SECTION(D_001ADD58) = {
#include "data_inc/D_001ADD58.inc"
};

char g_menu_hud_desc_body[8] DATA_SECTION(D_001ADD60) = {
#include "data_inc/D_001ADD60.inc"
};

char g_menu_hud_desc_label[8] DATA_SECTION(D_001ADD68) = {
#include "data_inc/D_001ADD68.inc"
};

char g_map_screen_derived_desc_left[8] DATA_SECTION(D_001ADD70) = {
#include "data_inc/D_001ADD70.inc"
};

char g_map_screen_derived_desc_right[16] DATA_SECTION(D_001ADD78) = {
#include "data_inc/D_001ADD78.inc"
};

f32 g_map_screen_offset_x_first DATA_SECTION(D_001ADD88) = 0;

f32 g_map_screen_offset_y_first DATA_SECTION(D_001ADD8C) = {
#include "data_inc/D_001ADD8C.inc"
};

f32 g_map_screen_offset_x_second DATA_SECTION(D_001ADD90) = 0;

f32 g_map_screen_offset_y_second DATA_SECTION(D_001ADD94) = {
#include "data_inc/D_001ADD94.inc"
};

f32 g_map_screen_offset_x_third DATA_SECTION(D_001ADD98) = {
#include "data_inc/D_001ADD98.inc"
};

f32 g_map_screen_offset_y_third DATA_SECTION(D_001ADD9C) = 0;

f32 g_map_screen_offset_x_fourth DATA_SECTION(D_001ADDA0) = {
#include "data_inc/D_001ADDA0.inc"
};

f32 g_map_screen_offset_y_fourth DATA_SECTION(D_001ADDA4) = {
#include "data_inc/D_001ADDA4.inc"
};

f32 g_map_screen_offset_x_fifth DATA_SECTION(D_001ADDA8) = {
#include "data_inc/D_001ADDA8.inc"
};

f32 g_map_screen_offset_y_fifth DATA_SECTION(D_001ADDAC) = {
#include "data_inc/D_001ADDAC.inc"
};

f32 g_map_screen_offset_x_sixth DATA_SECTION(D_001ADDB0) = {
#include "data_inc/D_001ADDB0.inc"
};

f32 g_map_screen_offset_y_sixth DATA_SECTION(D_001ADDB4) = {
#include "data_inc/D_001ADDB4.inc"
};

f32 g_map_screen_offset_x_seventh DATA_SECTION(D_001ADDB8) = {
#include "data_inc/D_001ADDB8.inc"
};

f32 g_map_screen_offset_y_seventh DATA_SECTION(D_001ADDBC) = {
#include "data_inc/D_001ADDBC.inc"
};

OptionPair g_on_off_text_ids DATA_SECTION(D_001ADDD0) = {
#include "data_inc/D_001ADDD0.inc"
};

char g_str_menu_option_format[8] DATA_SECTION(D_001ADDD8) = {
#include "data_inc/D_001ADDD8.inc"
};

s32 g_widescreen_screen_prompt_ids[2] DATA_SECTION(D_001ADDE0) = {
#include "data_inc/D_001ADDE0.inc"
};

u32 D_001ADDE0_next[] DATA_SECTION(D_001ADDE0_next) = {
#include "data_inc/D_001ADDE0_next.inc"
};

s32 g_camera_screen_label_x_first DATA_SECTION(D_001ADE00) = {
#include "data_inc/D_001ADE00.inc"
};

s32 g_camera_screen_label_y_first DATA_SECTION(D_001ADE04) = {
#include "data_inc/D_001ADE04.inc"
};

s32 g_camera_screen_label_x_second DATA_SECTION(D_001ADE08) = {
#include "data_inc/D_001ADE08.inc"
};

s32 g_camera_screen_label_y_second DATA_SECTION(D_001ADE0C) = {
#include "data_inc/D_001ADE0C.inc"
};

s32 g_camera_screen_label_x_third DATA_SECTION(D_001ADE10) = {
#include "data_inc/D_001ADE10.inc"
};

s32 g_camera_screen_label_y_third DATA_SECTION(D_001ADE14) = {
#include "data_inc/D_001ADE14.inc"
};

s32 g_camera_screen_label_x_fourth DATA_SECTION(D_001ADE18) = {
#include "data_inc/D_001ADE18.inc"
};

s32 g_camera_screen_label_y_fourth DATA_SECTION(D_001ADE1C) = {
#include "data_inc/D_001ADE1C.inc"
};

OptionPair g_on_off_option_text DATA_SECTION(D_001ADE20) = {
#include "data_inc/D_001ADE20.inc"
};

OptionTriple g_mode_option_text DATA_SECTION(D_001ADE28) = {
#include "data_inc/D_001ADE28.inc"
};

s32 g_sound_screen_prompt_ids[2] DATA_SECTION(D_001ADE48) = {
#include "data_inc/D_001ADE48.inc"
};

u32 D_001ADE48_next[] DATA_SECTION(D_001ADE48_next) = {
#include "data_inc/D_001ADE48_next.inc"
};

s32 g_subtitles_screen_prompt_ids[2] DATA_SECTION(D_001ADE78) = {
#include "data_inc/D_001ADE78.inc"
};

u32 D_001ADE78_next[] DATA_SECTION(D_001ADE78_next) = {
#include "data_inc/D_001ADE78_next.inc"
};

s32 g_controls_screen_prompt_ids[2] DATA_SECTION(D_001ADE88) = {
#include "data_inc/D_001ADE88.inc"
};

u32 D_001ADE88_next[] DATA_SECTION(D_001ADE88_next) = {
#include "data_inc/D_001ADE88_next.inc"
};

s32 g_vibration_screen_prompt_ids[2] DATA_SECTION(D_001ADE98) = {
#include "data_inc/D_001ADE98.inc"
};

u32 D_001ADE98_next[] DATA_SECTION(D_001ADE98_next) = {
#include "data_inc/D_001ADE98_next.inc"
};

s32 g_single_toggle_d_prompt_ids[2] DATA_SECTION(D_001ADEA8) = {
#include "data_inc/D_001ADEA8.inc"
};

u32 D_001ADEA8_next[] DATA_SECTION(D_001ADEA8_next) = {
#include "data_inc/D_001ADEA8_next.inc"
};

s32 g_single_toggle_e_prompt_ids[2] DATA_SECTION(D_001ADEB8) = {
#include "data_inc/D_001ADEB8.inc"
};

u32 D_001ADEB8_next[] DATA_SECTION(D_001ADEB8_next) = {
#include "data_inc/D_001ADEB8_next.inc"
};

s32 g_list_page_prompt_ids[2] DATA_SECTION(D_001ADEC8) = {
#include "data_inc/D_001ADEC8.inc"
};

u32 D_001ADEC8_next[] DATA_SECTION(D_001ADEC8_next) = {
#include "data_inc/D_001ADEC8_next.inc"
};

s32 g_list_page_field_table[2] DATA_SECTION(D_001ADED8) = {
#include "data_inc/D_001ADED8.inc"
};

u32 D_001ADED8_next[] DATA_SECTION(D_001ADED8_next) = {
#include "data_inc/D_001ADED8_next.inc"
};

s32 g_simple_page_prompt_ids[2] DATA_SECTION(D_001ADEF0) = {
#include "data_inc/D_001ADEF0.inc"
};

u32 D_001ADEF0_next[] DATA_SECTION(D_001ADEF0_next) = {
#include "data_inc/D_001ADEF0_next.inc"
};

s32 g_info_panel_prompt_ids[2] DATA_SECTION(D_001ADF00) = {
#include "data_inc/D_001ADF00.inc"
};

u32 D_001ADF00_next[] DATA_SECTION(D_001ADF00_next) = {
#include "data_inc/D_001ADF00_next.inc"
};

char g_info_panel_count_desc_first[8] DATA_SECTION(D_001ADF10) = {
#include "data_inc/D_001ADF10.inc"
};

char g_info_panel_count_desc_second[8] DATA_SECTION(D_001ADF18) = {
#include "data_inc/D_001ADF18.inc"
};

char g_info_panel_count_desc_third[8] DATA_SECTION(D_001ADF20) = {
#include "data_inc/D_001ADF20.inc"
};

f32 g_info_panel_offset_x_first DATA_SECTION(D_001ADF28) = {
#include "data_inc/D_001ADF28.inc"
};

f32 g_info_panel_offset_y_first DATA_SECTION(D_001ADF2C) = {
#include "data_inc/D_001ADF2C.inc"
};

f32 g_info_panel_offset_x_second DATA_SECTION(D_001ADF30) = {
#include "data_inc/D_001ADF30.inc"
};

f32 g_info_panel_offset_y_second DATA_SECTION(D_001ADF34) = {
#include "data_inc/D_001ADF34.inc"
};

f32 g_info_panel_offset_x_third DATA_SECTION(D_001ADF38) = {
#include "data_inc/D_001ADF38.inc"
};

f32 g_info_panel_offset_y_third DATA_SECTION(D_001ADF3C) = {
#include "data_inc/D_001ADF3C.inc"
};

f32 g_info_panel_offset_x_fourth DATA_SECTION(D_001ADF40) = {
#include "data_inc/D_001ADF40.inc"
};

f32 g_info_panel_offset_y_fourth DATA_SECTION(D_001ADF44) = {
#include "data_inc/D_001ADF44.inc"
};

f32 g_info_panel_offset_x_fifth DATA_SECTION(D_001ADF48) = {
#include "data_inc/D_001ADF48.inc"
};

f32 g_info_panel_offset_y_fifth DATA_SECTION(D_001ADF4C) = {
#include "data_inc/D_001ADF4C.inc"
};

f32 g_info_panel_offset_x_sixth DATA_SECTION(D_001ADF50) = {
#include "data_inc/D_001ADF50.inc"
};

f32 g_info_panel_offset_y_sixth DATA_SECTION(D_001ADF54) = {
#include "data_inc/D_001ADF54.inc"
};

f32 g_info_panel_offset_x_seventh DATA_SECTION(D_001ADF58) = {
#include "data_inc/D_001ADF58.inc"
};

f32 g_info_panel_offset_y_seventh DATA_SECTION(D_001ADF5C) = {
#include "data_inc/D_001ADF5C.inc"
};

s32 g_info_panel_rect_left DATA_SECTION(D_001ADF80) = {
#include "data_inc/D_001ADF80.inc"
};

s32 g_info_panel_rect_top DATA_SECTION(D_001ADF84) = {
#include "data_inc/D_001ADF84.inc"
};

s32 g_info_panel_rect_right DATA_SECTION(D_001ADF88) = {
#include "data_inc/D_001ADF88.inc"
};

s32 g_info_panel_rect_bottom DATA_SECTION(D_001ADF8C) = {
#include "data_inc/D_001ADF8C.inc"
};

s32 g_info_panel_counter_shift_x DATA_SECTION(D_001ADF90) = {
#include "data_inc/D_001ADF90.inc"
};

char g_str_count_format[8] DATA_SECTION(D_001ADF98) = {
#include "data_inc/D_001ADF98.inc"
};

char g_menu_backdrop_desc[8] DATA_SECTION(D_001ADFA0) = {
#include "data_inc/D_001ADFA0.inc"
};

char g_radial_menu_hud_desc_first[8] DATA_SECTION(D_001ADFA8) = {
#include "data_inc/D_001ADFA8.inc"
};

char g_radial_menu_hud_desc_second[8] DATA_SECTION(D_001ADFB0) = {
#include "data_inc/D_001ADFB0.inc"
};

char g_radial_menu_hud_desc_third[8] DATA_SECTION(D_001ADFB8) = {
#include "data_inc/D_001ADFB8.inc"
};

char g_menu_frame_desc[8] DATA_SECTION(D_001ADFC0) = {
#include "data_inc/D_001ADFC0.inc"
};

char g_menu_panel_desc[8] DATA_SECTION(D_001ADFC8) = {
#include "data_inc/D_001ADFC8.inc"
};

char g_menu_extra_widget_desc[8] DATA_SECTION(D_001ADFD0) = {
#include "data_inc/D_001ADFD0.inc"
};

char g_menu_icon_desc[8] DATA_SECTION(D_001ADFD8) = {
#include "data_inc/D_001ADFD8.inc"
};

char g_ammo_bolt_widget_desc_first[16] DATA_SECTION(D_001ADFE0) = {
#include "data_inc/D_001ADFE0.inc"
};

char g_ammo_bolt_widget_desc_second[16] DATA_SECTION(D_001ADFF0) = {
#include "data_inc/D_001ADFF0.inc"
};

char g_ammo_bolt_widget_desc_third[16] DATA_SECTION(D_001AE000) = {
#include "data_inc/D_001AE000.inc"
};

char g_str_ammo_bolt_name_format_first[16] DATA_SECTION(D_001AE010) = {
#include "data_inc/D_001AE010.inc"
};

char g_str_ammo_bolt_name_format_second[16] DATA_SECTION(D_001AE020) = {
#include "data_inc/D_001AE020.inc"
};

char g_menu_hud_label_desc_alt[16] DATA_SECTION(D_001AE030) = {
#include "data_inc/D_001AE030.inc"
};

char g_menu_bar_desc[8] DATA_SECTION(D_001AE040) = {
#include "data_inc/D_001AE040.inc"
};

ScreenPoint g_radial_menu_pos_first[1] DATA_SECTION(D_001AE048) = {
#include "data_inc/D_001AE048.inc"
};

ScreenPoint g_radial_menu_pos_second[1] DATA_SECTION(D_001AE050) = {
#include "data_inc/D_001AE050.inc"
};

ScreenPoint g_radial_menu_pos_third[1] DATA_SECTION(D_001AE058) = {
#include "data_inc/D_001AE058.inc"
};

ScreenPoint g_radial_menu_pos_fourth[1] DATA_SECTION(D_001AE060) = {
#include "data_inc/D_001AE060.inc"
};

ScreenPoint g_radial_menu_pos_fifth[1] DATA_SECTION(D_001AE068) = {
#include "data_inc/D_001AE068.inc"
};

ScreenPoint g_radial_menu_cursor_pos[1] DATA_SECTION(D_001AE070) = {
#include "data_inc/D_001AE070.inc"
};

RadialWordPair g_radial_info_left_word_pair_a DATA_SECTION(D_001AE078) = {
#include "data_inc/D_001AE078.inc"
};

RadialWordPair g_radial_info_left_word_pair_b DATA_SECTION(D_001AE080) = {
#include "data_inc/D_001AE080.inc"
};

RadialWordPair g_radial_info_left_word_pair_c DATA_SECTION(D_001AE088) = {
#include "data_inc/D_001AE088.inc"
};

RadialWordPair g_radial_info_shared_word_pair DATA_SECTION(D_001AE090) = {
#include "data_inc/D_001AE090.inc"
};

RadialWordPair g_radial_info_second_word_pair_a DATA_SECTION(D_001AE098) = {
#include "data_inc/D_001AE098.inc"
};

RadialWordPair g_radial_info_second_word_pair_b DATA_SECTION(D_001AE0A0) = {
#include "data_inc/D_001AE0A0.inc"
};

RadialWordPair g_radial_info_second_word_pair_c DATA_SECTION(D_001AE0A8) = {
#include "data_inc/D_001AE0A8.inc"
};

RadialWordPair g_info_word_pair_page DATA_SECTION(D_001AE0B0) = {
#include "data_inc/D_001AE0B0.inc"
};

f32 D_001AE0B0_next[] DATA_SECTION(D_001AE0B0_next) = {
#include "data_inc/D_001AE0B0_next.inc"
};

char g_menu_small_icon_desc[8] DATA_SECTION(D_001AE0C0) = {
#include "data_inc/D_001AE0C0.inc"
};

s32 g_tab_screen_tab_values DATA_SECTION(D_001AE0C8) = {
#include "data_inc/D_001AE0C8.inc"
};

s32 D_001AE0C8_next DATA_SECTION(D_001AE0C8_next) = {
#include "data_inc/D_001AE0C8_next.inc"
};

u32 D_001AE0C8_next2[] DATA_SECTION(D_001AE0C8_next2) = {
#include "data_inc/D_001AE0C8_next2.inc"
};

f32 g_tab_screen_cursor_offset_x DATA_SECTION(D_001AE0D8) = {
#include "data_inc/D_001AE0D8.inc"
};

f32 g_tab_screen_cursor_base_y DATA_SECTION(D_001AE0DC) = {
#include "data_inc/D_001AE0DC.inc"
};

f32 g_tab_screen_cursor_step_y DATA_SECTION(D_001AE0E0) = {
#include "data_inc/D_001AE0E0.inc"
};

f32 g_tab_screen_list_offset_x DATA_SECTION(D_001AE0E8) = {
#include "data_inc/D_001AE0E8.inc"
};

f32 g_tab_screen_list_offset_y DATA_SECTION(D_001AE0EC) = {
#include "data_inc/D_001AE0EC.inc"
};

f32 g_tab_screen_list_setting_first DATA_SECTION(D_001AE0F0) = 0;

f32 g_tab_screen_list_setting_second DATA_SECTION(D_001AE0F4) = {
#include "data_inc/D_001AE0F4.inc"
};

f32 g_small_list_value_float DATA_SECTION(D_001AE12C) = {
#include "data_inc/D_001AE12C.inc"
};

f32 g_small_list_row_spacing DATA_SECTION(D_001AE130) = {
#include "data_inc/D_001AE130.inc"
};

f32 g_small_list_text_x_offset DATA_SECTION(D_001AE134) = {
#include "data_inc/D_001AE134.inc"
};

s32 g_small_list_menu_data DATA_SECTION(D_001AE138) = {
#include "data_inc/D_001AE138.inc"
};

s32 D_001AE138_next DATA_SECTION(D_001AE138_next) = {
#include "data_inc/D_001AE138_next.inc"
};

u32 D_001AE138_next2[] DATA_SECTION(D_001AE138_next2) = {
#include "data_inc/D_001AE138_next2.inc"
};

f32 g_list_menu_cursor_x_offset DATA_SECTION(D_001AE178) = {
#include "data_inc/D_001AE178.inc"
};

f32 g_list_menu_cursor_y_base DATA_SECTION(D_001AE17C) = {
#include "data_inc/D_001AE17C.inc"
};

f32 g_list_menu_cursor_y_step DATA_SECTION(D_001AE180) = {
#include "data_inc/D_001AE180.inc"
};

f32 g_list_menu_input_child_x_offset DATA_SECTION(D_001AE188) = {
#include "data_inc/D_001AE188.inc"
};

f32 g_list_menu_input_child_y_offset DATA_SECTION(D_001AE18C) = {
#include "data_inc/D_001AE18C.inc"
};

f32 g_list_menu_child_setting_first DATA_SECTION(D_001AE190) = 0;

f32 g_list_menu_child_setting_second DATA_SECTION(D_001AE194) = {
#include "data_inc/D_001AE194.inc"
};

f32 g_list_menu_label_x_offset DATA_SECTION(D_001AE198) = 0;

f32 g_list_menu_label_y_offset DATA_SECTION(D_001AE19C) = 0;

f32 g_list_menu_item_x_offset DATA_SECTION(D_001AE1A0) = 0;

f32 g_list_menu_item_y_offset DATA_SECTION(D_001AE1A4) = 0;

f32 g_list_menu_scales[2] DATA_SECTION(D_001AE1A8) = {0};

f32 D_001AE1A8_next[] DATA_SECTION(D_001AE1A8_next) = {
#include "data_inc/D_001AE1A8_next.inc"
};

s32 g_menu_list_visible_rows_limit DATA_SECTION(D_001AE1CC) = {
#include "data_inc/D_001AE1CC.inc"
};

f32 g_menu_list_highlight_float DATA_SECTION(D_001AE1D0) = {
#include "data_inc/D_001AE1D0.inc"
};

s32 g_menu_list_highlight_int DATA_SECTION(D_001AE1D4) = {
#include "data_inc/D_001AE1D4.inc"
};

MenuColourQuad g_menu_list_normal_colour DATA_SECTION(D_001AE1D8) = {
#include "data_inc/D_001AE1D8.inc"
};

MenuColourQuad g_menu_list_alternate_colour DATA_SECTION(D_001AE1E8) = {
#include "data_inc/D_001AE1E8.inc"
};

f32 g_menu_empty_label_x_offset DATA_SECTION(D_001AE210) = {
#include "data_inc/D_001AE210.inc"
};

f32 g_menu_empty_label_y_offset DATA_SECTION(D_001AE214) = {
#include "data_inc/D_001AE214.inc"
};

f32 g_menu_title_text_x_offset DATA_SECTION(D_001AE218) = {
#include "data_inc/D_001AE218.inc"
};

f32 g_menu_title_text_y_offset DATA_SECTION(D_001AE21C) = {
#include "data_inc/D_001AE21C.inc"
};

char g_str_menu_title_format[8] DATA_SECTION(D_001AE220) = {
#include "data_inc/D_001AE220.inc"
};

char g_grid_menu_widget_defaults[16] DATA_SECTION(D_001AE250) = {
#include "data_inc/D_001AE250.inc"
};

GridMenuValues g_grid_menu_text_ids DATA_SECTION(D_001AE260) = {
#include "data_inc/D_001AE260.inc"
};

GridMenuValues g_grid_menu_quad_template DATA_SECTION(D_001AE270) = {
#include "data_inc/D_001AE270.inc"
};

f32 g_grid_menu_cursor_x_offset DATA_SECTION(D_001AE280) = 0;

f32 g_grid_menu_cursor_y_offset DATA_SECTION(D_001AE284) = 0;

f32 g_grid_menu_icon_x_offset DATA_SECTION(D_001AE288) = 0;

f32 g_grid_menu_icon_y_offset DATA_SECTION(D_001AE28C) = 0;

f32 g_grid_menu_title_x_offset DATA_SECTION(D_001AE290) = 0;

f32 g_grid_menu_title_y_offset DATA_SECTION(D_001AE294) = 0;

f32 g_grid_menu_text_x_offset DATA_SECTION(D_001AE298) = 0;

f32 g_grid_menu_text_y_offset DATA_SECTION(D_001AE29C) = 0;

f32 g_grid_menu_frame_x_offset DATA_SECTION(D_001AE2A0) = 0;

f32 g_grid_menu_frame_y_offset DATA_SECTION(D_001AE2A4) = 0;

vec2 g_grid_menu_offsets[1] DATA_SECTION(D_001AE2A8) = {
#include "data_inc/D_001AE2A8.inc"
};

f32 g_grid_menu_panel_x_offset DATA_SECTION(D_001AE2B0) = {
#include "data_inc/D_001AE2B0.inc"
};

f32 g_grid_menu_panel_y_offset DATA_SECTION(D_001AE2B4) = {
#include "data_inc/D_001AE2B4.inc"
};

f32 g_grid_menu_label_x_offset DATA_SECTION(D_001AE2B8) = {
#include "data_inc/D_001AE2B8.inc"
};

f32 g_grid_menu_label_y_offset DATA_SECTION(D_001AE2BC) = {
#include "data_inc/D_001AE2BC.inc"
};

s32 g_grid_label_rect_left DATA_SECTION(D_001AE2E0) = {
#include "data_inc/D_001AE2E0.inc"
};

s32 g_grid_label_rect_top DATA_SECTION(D_001AE2E4) = {
#include "data_inc/D_001AE2E4.inc"
};

s32 g_grid_label_rect_right DATA_SECTION(D_001AE2E8) = {
#include "data_inc/D_001AE2E8.inc"
};

s32 g_grid_label_rect_bottom DATA_SECTION(D_001AE2EC) = {
#include "data_inc/D_001AE2EC.inc"
};

s32 g_grid_label_x_shift DATA_SECTION(D_001AE2F0) = {
#include "data_inc/D_001AE2F0.inc"
};

char g_str_grid_label_format[] DATA_SECTION(D_001AE2F8) = {
#include "data_inc/D_001AE2F8.inc"
};

s32 g_item_grid_third_mode_desc_a DATA_SECTION(D_001AE304) = {
#include "data_inc/D_001AE304.inc"
};

s32 g_item_grid_third_mode_desc_b DATA_SECTION(D_001AE308) = {
#include "data_inc/D_001AE308.inc"
};

s32 g_item_grid_third_mode_desc_c DATA_SECTION(D_001AE310) = {
#include "data_inc/D_001AE310.inc"
};

f32 D_001AE310_next DATA_SECTION(D_001AE310_next) = {
#include "data_inc/D_001AE310_next.inc"
};

s32 g_item_grid_third_mode_desc_d DATA_SECTION(D_001AE318) = {
#include "data_inc/D_001AE318.inc"
};

f32 D_001AE318_next DATA_SECTION(D_001AE318_next) = {
#include "data_inc/D_001AE318_next.inc"
};

s32 g_item_grid_third_mode_desc_e DATA_SECTION(D_001AE320) = {
#include "data_inc/D_001AE320.inc"
};

f32 D_001AE320_next DATA_SECTION(D_001AE320_next) = {
#include "data_inc/D_001AE320_next.inc"
};

s32 g_item_grid_third_mode_desc_f DATA_SECTION(D_001AE328) = {
#include "data_inc/D_001AE328.inc"
};

f32 D_001AE328_next DATA_SECTION(D_001AE328_next) = {
#include "data_inc/D_001AE328_next.inc"
};

s32 g_item_grid_third_mode_desc_g DATA_SECTION(D_001AE330) = {
#include "data_inc/D_001AE330.inc"
};

f32 D_001AE330_next DATA_SECTION(D_001AE330_next) = {
#include "data_inc/D_001AE330_next.inc"
};

s32 g_item_grid_second_mode_desc_a DATA_SECTION(D_001AE338) = {
#include "data_inc/D_001AE338.inc"
};

s32 g_item_grid_second_mode_desc_b DATA_SECTION(D_001AE33C) = {
#include "data_inc/D_001AE33C.inc"
};

s32 g_item_grid_second_mode_desc_c DATA_SECTION(D_001AE340) = {
#include "data_inc/D_001AE340.inc"
};

f32 D_001AE340_next DATA_SECTION(D_001AE340_next) = {
#include "data_inc/D_001AE340_next.inc"
};

s32 g_item_grid_second_mode_desc_d DATA_SECTION(D_001AE348) = {
#include "data_inc/D_001AE348.inc"
};

f32 D_001AE348_next DATA_SECTION(D_001AE348_next) = {
#include "data_inc/D_001AE348_next.inc"
};

s32 g_item_grid_second_mode_desc_e DATA_SECTION(D_001AE350) = {
#include "data_inc/D_001AE350.inc"
};

f32 D_001AE350_next DATA_SECTION(D_001AE350_next) = {
#include "data_inc/D_001AE350_next.inc"
};

s32 g_item_grid_second_mode_desc_f DATA_SECTION(D_001AE358) = {
#include "data_inc/D_001AE358.inc"
};

f32 D_001AE358_next DATA_SECTION(D_001AE358_next) = {
#include "data_inc/D_001AE358_next.inc"
};

s32 g_item_grid_second_mode_desc_g DATA_SECTION(D_001AE360) = {
#include "data_inc/D_001AE360.inc"
};

f32 D_001AE360_next DATA_SECTION(D_001AE360_next) = {
#include "data_inc/D_001AE360_next.inc"
};

s32 g_item_grid_fourth_mode_desc_a DATA_SECTION(D_001AE368) = {
#include "data_inc/D_001AE368.inc"
};

s32 g_item_grid_fourth_mode_desc_b DATA_SECTION(D_001AE36C) = {
#include "data_inc/D_001AE36C.inc"
};

s32 g_item_grid_fourth_mode_desc_c DATA_SECTION(D_001AE370) = {
#include "data_inc/D_001AE370.inc"
};

f32 D_001AE370_next DATA_SECTION(D_001AE370_next) = {
#include "data_inc/D_001AE370_next.inc"
};

s32 g_item_grid_fourth_mode_desc_d DATA_SECTION(D_001AE378) = {
#include "data_inc/D_001AE378.inc"
};

f32 D_001AE378_next DATA_SECTION(D_001AE378_next) = {
#include "data_inc/D_001AE378_next.inc"
};

s32 g_item_grid_fourth_mode_desc_e DATA_SECTION(D_001AE380) = {
#include "data_inc/D_001AE380.inc"
};

f32 D_001AE380_next DATA_SECTION(D_001AE380_next) = {
#include "data_inc/D_001AE380_next.inc"
};

s32 g_item_grid_fourth_mode_desc_f DATA_SECTION(D_001AE388) = {
#include "data_inc/D_001AE388.inc"
};

f32 D_001AE388_next DATA_SECTION(D_001AE388_next) = {
#include "data_inc/D_001AE388_next.inc"
};

s32 g_item_grid_fourth_mode_desc_g DATA_SECTION(D_001AE390) = {
#include "data_inc/D_001AE390.inc"
};

f32 D_001AE390_next DATA_SECTION(D_001AE390_next) = {
#include "data_inc/D_001AE390_next.inc"
};

s32 g_item_grid_first_mode_desc_a DATA_SECTION(D_001AE398) = {
#include "data_inc/D_001AE398.inc"
};

s32 g_item_grid_first_mode_desc_b DATA_SECTION(D_001AE39C) = {
#include "data_inc/D_001AE39C.inc"
};

s32 g_item_grid_first_mode_desc_c DATA_SECTION(D_001AE3A0) = {
#include "data_inc/D_001AE3A0.inc"
};

f32 D_001AE3A0_next DATA_SECTION(D_001AE3A0_next) = {
#include "data_inc/D_001AE3A0_next.inc"
};

s32 g_item_grid_first_mode_desc_d DATA_SECTION(D_001AE3A8) = {
#include "data_inc/D_001AE3A8.inc"
};

f32 D_001AE3A8_next DATA_SECTION(D_001AE3A8_next) = {
#include "data_inc/D_001AE3A8_next.inc"
};

s32 g_item_grid_first_mode_desc_e DATA_SECTION(D_001AE3B0) = {
#include "data_inc/D_001AE3B0.inc"
};

f32 D_001AE3B0_next DATA_SECTION(D_001AE3B0_next) = {
#include "data_inc/D_001AE3B0_next.inc"
};

s32 g_item_grid_first_mode_desc_f DATA_SECTION(D_001AE3B8) = {
#include "data_inc/D_001AE3B8.inc"
};

f32 D_001AE3B8_next DATA_SECTION(D_001AE3B8_next) = {
#include "data_inc/D_001AE3B8_next.inc"
};

s32 g_item_grid_first_mode_desc_g DATA_SECTION(D_001AE3C0) = {
#include "data_inc/D_001AE3C0.inc"
};

f32 D_001AE3C0_next DATA_SECTION(D_001AE3C0_next) = {
#include "data_inc/D_001AE3C0_next.inc"
};

char g_selection_menu_widget_defaults_a[16] DATA_SECTION(D_001AE3C8) = {
#include "data_inc/D_001AE3C8.inc"
};

char g_selection_menu_widget_defaults_b[16] DATA_SECTION(D_001AE3D8) = {
#include "data_inc/D_001AE3D8.inc"
};

char g_selection_menu_widget_defaults_c[8] DATA_SECTION(D_001AE3E8) = {
#include "data_inc/D_001AE3E8.inc"
};

s32 g_item_grid_page_desc_a DATA_SECTION(D_001AE440) = {
#include "data_inc/D_001AE440.inc"
};

s32 g_item_grid_page_desc_b DATA_SECTION(D_001AE444) = {
#include "data_inc/D_001AE444.inc"
};

s32 g_item_grid_page_desc_c DATA_SECTION(D_001AE448) = {
#include "data_inc/D_001AE448.inc"
};

f32 D_001AE448_next DATA_SECTION(D_001AE448_next) = {
#include "data_inc/D_001AE448_next.inc"
};

s32 g_item_grid_page_desc_d DATA_SECTION(D_001AE450) = {
#include "data_inc/D_001AE450.inc"
};

f32 D_001AE450_next DATA_SECTION(D_001AE450_next) = {
#include "data_inc/D_001AE450_next.inc"
};

s32 g_item_grid_page_desc_e DATA_SECTION(D_001AE458) = {
#include "data_inc/D_001AE458.inc"
};

f32 D_001AE458_next DATA_SECTION(D_001AE458_next) = {
#include "data_inc/D_001AE458_next.inc"
};

s32 g_item_grid_page_desc_f DATA_SECTION(D_001AE460) = {
#include "data_inc/D_001AE460.inc"
};

f32 D_001AE460_next DATA_SECTION(D_001AE460_next) = {
#include "data_inc/D_001AE460_next.inc"
};

s32 g_item_grid_page_desc_g DATA_SECTION(D_001AE468) = {
#include "data_inc/D_001AE468.inc"
};

f32 D_001AE468_next DATA_SECTION(D_001AE468_next) = {
#include "data_inc/D_001AE468_next.inc"
};

s32 g_item_grid_build_fourth_desc_a DATA_SECTION(D_001AE470) = {
#include "data_inc/D_001AE470.inc"
};

s32 g_item_grid_build_fourth_desc_b DATA_SECTION(D_001AE474) = {
#include "data_inc/D_001AE474.inc"
};

s32 g_item_grid_build_fourth_desc_c DATA_SECTION(D_001AE478) = {
#include "data_inc/D_001AE478.inc"
};

f32 D_001AE478_next DATA_SECTION(D_001AE478_next) = {
#include "data_inc/D_001AE478_next.inc"
};

s32 g_item_grid_build_fourth_desc_d DATA_SECTION(D_001AE480) = {
#include "data_inc/D_001AE480.inc"
};

f32 D_001AE480_next DATA_SECTION(D_001AE480_next) = {
#include "data_inc/D_001AE480_next.inc"
};

s32 g_item_grid_build_fourth_desc_e DATA_SECTION(D_001AE488) = {
#include "data_inc/D_001AE488.inc"
};

f32 D_001AE488_next DATA_SECTION(D_001AE488_next) = {
#include "data_inc/D_001AE488_next.inc"
};

s32 g_item_grid_build_fourth_desc_f DATA_SECTION(D_001AE490) = {
#include "data_inc/D_001AE490.inc"
};

f32 D_001AE490_next DATA_SECTION(D_001AE490_next) = {
#include "data_inc/D_001AE490_next.inc"
};

s32 g_item_grid_build_fourth_desc_g DATA_SECTION(D_001AE498) = {
#include "data_inc/D_001AE498.inc"
};

f32 D_001AE498_next DATA_SECTION(D_001AE498_next) = {
#include "data_inc/D_001AE498_next.inc"
};

s32 g_item_grid_build_second_desc_a DATA_SECTION(D_001AE4A0) = {
#include "data_inc/D_001AE4A0.inc"
};

s32 g_item_grid_build_second_desc_b DATA_SECTION(D_001AE4A4) = {
#include "data_inc/D_001AE4A4.inc"
};

s32 g_item_grid_build_second_desc_c DATA_SECTION(D_001AE4A8) = {
#include "data_inc/D_001AE4A8.inc"
};

f32 D_001AE4A8_next DATA_SECTION(D_001AE4A8_next) = {
#include "data_inc/D_001AE4A8_next.inc"
};

s32 g_item_grid_build_second_desc_d DATA_SECTION(D_001AE4B0) = {
#include "data_inc/D_001AE4B0.inc"
};

f32 D_001AE4B0_next DATA_SECTION(D_001AE4B0_next) = {
#include "data_inc/D_001AE4B0_next.inc"
};

s32 g_item_grid_build_second_desc_e DATA_SECTION(D_001AE4B8) = {
#include "data_inc/D_001AE4B8.inc"
};

f32 D_001AE4B8_next DATA_SECTION(D_001AE4B8_next) = {
#include "data_inc/D_001AE4B8_next.inc"
};

s32 g_item_grid_build_second_desc_f DATA_SECTION(D_001AE4C0) = {
#include "data_inc/D_001AE4C0.inc"
};

f32 D_001AE4C0_next DATA_SECTION(D_001AE4C0_next) = {
#include "data_inc/D_001AE4C0_next.inc"
};

s32 g_item_grid_build_second_desc_g DATA_SECTION(D_001AE4C8) = {
#include "data_inc/D_001AE4C8.inc"
};

f32 D_001AE4C8_next DATA_SECTION(D_001AE4C8_next) = {
#include "data_inc/D_001AE4C8_next.inc"
};

s8 g_item_grid_array_init_a[8] DATA_SECTION(D_001AE4D0) = {
#include "data_inc/D_001AE4D0.inc"
};

s8 g_item_grid_array_init_b[16] DATA_SECTION(D_001AE4D8) = {
#include "data_inc/D_001AE4D8.inc"
};

s8 g_item_grid_widget_defaults_a[16] DATA_SECTION(D_001AE4E8) = {
#include "data_inc/D_001AE4E8.inc"
};

s8 g_item_grid_widget_defaults_b[16] DATA_SECTION(D_001AE4F8) = {
#include "data_inc/D_001AE4F8.inc"
};

char g_shop_cursor_pos[8] DATA_SECTION(D_001AE508) = {
#include "data_inc/D_001AE508.inc"
};

char g_shop_item_pos_a[8] DATA_SECTION(D_001AE510) = {
#include "data_inc/D_001AE510.inc"
};

char g_shop_item_pos_b[8] DATA_SECTION(D_001AE518) = {
#include "data_inc/D_001AE518.inc"
};

char g_shop_item_pos_c[8] DATA_SECTION(D_001AE520) = {
#include "data_inc/D_001AE520.inc"
};

char g_str_shop_label_format[8] DATA_SECTION(D_001AE528) = {
#include "data_inc/D_001AE528.inc"
};

char g_str_shop_ammo_format[8] DATA_SECTION(D_001AE530) = {
#include "data_inc/D_001AE530.inc"
};

char g_str_shop_ammo_split_format[16] DATA_SECTION(D_001AE538) = {
#include "data_inc/D_001AE538.inc"
};

char g_str_shop_max_ammo_format[8] DATA_SECTION(D_001AE548) = {
#include "data_inc/D_001AE548.inc"
};

char g_list_menu_attach_widget_defaults[8] DATA_SECTION(D_001AE5A8) = {
#include "data_inc/D_001AE5A8.inc"
};

f32 g_centered_rows_rect_x_offset DATA_SECTION(D_001AE5D0) = {
#include "data_inc/D_001AE5D0.inc"
};

f32 g_centered_rows_rect_y_base DATA_SECTION(D_001AE5D4) = {
#include "data_inc/D_001AE5D4.inc"
};

f32 g_centered_rows_rect_y_step DATA_SECTION(D_001AE5D8) = {
#include "data_inc/D_001AE5D8.inc"
};

f32 g_centered_rows_alt_x_offset DATA_SECTION(D_001AE5E0) = 0;

s32 g_centered_rows_alt_y_base DATA_SECTION(D_001AE5E4) = {
#include "data_inc/D_001AE5E4.inc"
};

f32 g_centered_rows_alt_y_step DATA_SECTION(D_001AE5E8) = {
#include "data_inc/D_001AE5E8.inc"
};

f32 g_list_menu_value_float DATA_SECTION(D_001AE5EC) = {
#include "data_inc/D_001AE5EC.inc"
};

f32 g_list_menu_label_y DATA_SECTION(D_001AE5F0) = {
#include "data_inc/D_001AE5F0.inc"
};

f32 g_list_menu_input_threshold DATA_SECTION(D_001AE5F4) = {
#include "data_inc/D_001AE5F4.inc"
};

char g_hud_fade_widget_data_a[16] DATA_SECTION(D_001AE5F8) = {
#include "data_inc/D_001AE5F8.inc"
};

char g_hud_fade_widget_data_b[8] DATA_SECTION(D_001AE608) = {
#include "data_inc/D_001AE608.inc"
};

char g_hud_fade_widget_data_c[8] DATA_SECTION(D_001AE610) = {
#include "data_inc/D_001AE610.inc"
};

char g_hud_fade_label_data[16] DATA_SECTION(D_001AE618) = {
#include "data_inc/D_001AE618.inc"
};

StageFloatTable g_item_grid_spacing_table DATA_SECTION(D_001AE628) = {
#include "data_inc/D_001AE628.inc"
};

StageFloatTable g_item_grid_result_table DATA_SECTION(D_001AE638) = {
#include "data_inc/D_001AE638.inc"
};

StageIntTable g_item_grid_x_offsets DATA_SECTION(D_001AE648) = {
#include "data_inc/D_001AE648.inc"
};

StageIntTable g_item_grid_y_offsets DATA_SECTION(D_001AE658) = {
#include "data_inc/D_001AE658.inc"
};

char g_hud_ammo_bolt_widget_data_a[16] DATA_SECTION(D_001AE668) = {
#include "data_inc/D_001AE668.inc"
};

char g_hud_ammo_bolt_widget_data_b[16] DATA_SECTION(D_001AE678) = {
#include "data_inc/D_001AE678.inc"
};

char g_hud_ammo_bolt_widget_data_c[8] DATA_SECTION(D_001AE688) = {
#include "data_inc/D_001AE688.inc"
};

char g_hud_ammo_bolt_widget_data_d[16] DATA_SECTION(D_001AE690) = {
#include "data_inc/D_001AE690.inc"
};

char g_hud_ammo_bolt_widget_data_e[16] DATA_SECTION(D_001AE6A0) = {
#include "data_inc/D_001AE6A0.inc"
};

char g_hud_ammo_bolt_widget_data_f[16] DATA_SECTION(D_001AE6B0) = {
#include "data_inc/D_001AE6B0.inc"
};

char g_hud_ammo_bolt_widget_data_g[16] DATA_SECTION(D_001AE6C0) = {
#include "data_inc/D_001AE6C0.inc"
};

char g_hud_ammo_bolt_widget_data_h[16] DATA_SECTION(D_001AE6D0) = {
#include "data_inc/D_001AE6D0.inc"
};

char g_hud_ammo_bolt_widget_data_i[12] DATA_SECTION(D_001AE6E0) = {
#include "data_inc/D_001AE6E0.inc"
};

f32 g_hud_ammo_scale_factor DATA_SECTION(D_001AE6EC) = {
#include "data_inc/D_001AE6EC.inc"
};

char g_str_hud_ammo_format[8] DATA_SECTION(D_001AE6F0) = {
#include "data_inc/D_001AE6F0.inc"
};

char g_str_apostrophe[8] DATA_SECTION(D_001AE6F8) = {
#include "data_inc/D_001AE6F8.inc"
};

char g_str_period[8] DATA_SECTION(D_001AE700) = {
#include "data_inc/D_001AE700.inc"
};

char g_str_multiplier_format[8] DATA_SECTION(D_001AE708) = {
#include "data_inc/D_001AE708.inc"
};

char g_records_widget_data_a[16] DATA_SECTION(D_001AE710) = {
#include "data_inc/D_001AE710.inc"
};

char g_records_widget_data_b[12] DATA_SECTION(D_001AE720) = {
#include "data_inc/D_001AE720.inc"
};

f32 g_list_menu_positions[10] DATA_SECTION(D_001AE760) = {0};

char g_str_hermite_assert_file[24] DATA_SECTION(D_001AE7A0) = {
#include "data_inc/D_001AE7A0.inc"
};

char g_str_hermite_assert_expr[24] DATA_SECTION(D_001AE7B8) = {
#include "data_inc/D_001AE7B8.inc"
};

s32 g_mpeg_field_wait_flag[1] DATA_SECTION(D_001AE7D0) = {0};

s32 g_mpeg_vblank_count DATA_SECTION(D_001AE7D4) = {
#include "data_inc/D_001AE7D4.inc"
};

s32 g_mpeg_video_frame_state[1] DATA_SECTION(D_001AE7D8) = {0};

s32 g_gs_field_parity DATA_SECTION(D_001AE7DC) = {
#include "data_inc/D_001AE7DC.inc"
};

s32 g_paths_idle_result[2] DATA_SECTION(D_001AE7E0) = {0};

char g_str_mpeg_debug_value[16] DATA_SECTION(D_001AE820) = {
#include "data_inc/D_001AE820.inc"
};

char g_str_mpeg_feed_callback[24] DATA_SECTION(D_001AE830) = {
#include "data_inc/D_001AE830.inc"
};

char g_str_mpeg_buf_add_dma[24] DATA_SECTION(D_001AE848) = {
#include "data_inc/D_001AE848.inc"
};

MpegPacketHeader g_mpeg_packet_header DATA_SECTION(D_001AE860) = {
#include "data_inc/D_001AE860.inc"
};

char g_str_mpeg_dec_loop_message[24] DATA_SECTION(D_001AE868) = {
#include "data_inc/D_001AE868.inc"
};

char g_str_mpeg_dec_loop_debug[40] DATA_SECTION(D_001AE880) = {
#include "data_inc/D_001AE880.inc"
};

char g_str_mpeg_dec_message[8] DATA_SECTION(D_001AE8A8) = {
#include "data_inc/D_001AE8A8.inc"
};

f32 g_moby_scale_mult_a DATA_SECTION(D_001AE8B0) = {
#include "data_inc/D_001AE8B0.inc"
};

f32 g_moby_scale_mult_b DATA_SECTION(D_001AE8B4) = {
#include "data_inc/D_001AE8B4.inc"
};

f32 g_moby_scale_mult_c DATA_SECTION(D_001AE8B8) = {
#include "data_inc/D_001AE8B8.inc"
};

f32 g_moby_scale_mult_d DATA_SECTION(D_001AE8BC) = {
#include "data_inc/D_001AE8BC.inc"
};

f32 g_moby_scale_mult_e DATA_SECTION(D_001AE8C0) = {
#include "data_inc/D_001AE8C0.inc"
};

f32 g_moby_scale_mult_f DATA_SECTION(D_001AE8C4) = {
#include "data_inc/D_001AE8C4.inc"
};

f32 g_moby_scale_mult_g DATA_SECTION(D_001AE8C8) = {
#include "data_inc/D_001AE8C8.inc"
};

u32 D_001AE8C8_next[] DATA_SECTION(D_001AE8C8_next) = {
#include "data_inc/D_001AE8C8_next.inc"
};

char *g_moby_light_color DATA_SECTION(D_001AE8E0) = {
#include "data_inc/D_001AE8E0.inc"
};

f32 g_trail_puff_rise_speed DATA_SECTION(D_001AE8E8) = 0;

f32 D_001AE8E8_next DATA_SECTION(D_001AE8E8_next) = {
#include "data_inc/D_001AE8E8_next.inc"
};

f32 g_trail_puff_lifetime DATA_SECTION(D_001AE8F0) = {
#include "data_inc/D_001AE8F0.inc"
};

f32 D_001AE8F0_next DATA_SECTION(D_001AE8F0_next) = {
#include "data_inc/D_001AE8F0_next.inc"
};

f32 D_001AE8F0_next2[] DATA_SECTION(D_001AE8F0_next2) = {
#include "data_inc/D_001AE8F0_next2.inc"
};

s32 g_trail_puff_effect_id DATA_SECTION(D_001AE900) = {
#include "data_inc/D_001AE900.inc"
};

s32 D_001AE900_next DATA_SECTION(D_001AE900_next) = {
#include "data_inc/D_001AE900_next.inc"
};

u32 D_001AE900_next2[] DATA_SECTION(D_001AE900_next2) = {
#include "data_inc/D_001AE900_next2.inc"
};

f32 g_ground_effect_params[2] DATA_SECTION(D_001AE920) = {
#include "data_inc/D_001AE920.inc"
};

s32 g_ground_effect_spread DATA_SECTION(D_001AE928) = {
#include "data_inc/D_001AE928.inc"
};

s32 g_ground_effect_size DATA_SECTION(D_001AE92C) = {
#include "data_inc/D_001AE92C.inc"
};

s32 g_trail_puff_random_limit DATA_SECTION(D_001AE930) = {
#include "data_inc/D_001AE930.inc"
};

u32 D_001AE930_next[] DATA_SECTION(D_001AE930_next) = {
#include "data_inc/D_001AE930_next.inc"
};

s32 g_copy_source_index DATA_SECTION(D_001AEBB8) = 0;

s32 g_copy_dest_index DATA_SECTION(D_001AEBBC) = {
#include "data_inc/D_001AEBBC.inc"
};

f32 g_projectile_target_range DATA_SECTION(D_001AEC04) = {
#include "data_inc/D_001AEC04.inc"
};

s32 g_miniturret_shot_param DATA_SECTION(D_001AEC08) = {
#include "data_inc/D_001AEC08.inc"
};

s32 g_megaturret_slot_counter DATA_SECTION(D_001AEC0C) = 0;

f32 g_megaturret_speed DATA_SECTION(D_001AEC50) = {
#include "data_inc/D_001AEC50.inc"
};

f32 D_001AEC50_next DATA_SECTION(D_001AEC50_next) = {
#include "data_inc/D_001AEC50_next.inc"
};

f32 g_megaturret_sweep_step DATA_SECTION(D_001AEC58) = {
#include "data_inc/D_001AEC58.inc"
};

f32 D_001AEC58_next DATA_SECTION(D_001AEC58_next) = {
#include "data_inc/D_001AEC58_next.inc"
};

f32 D_001AEC58_next2[] DATA_SECTION(D_001AEC58_next2) = {
#include "data_inc/D_001AEC58_next2.inc"
};

f32 g_megaturret_target_range DATA_SECTION(D_001AEC64) = {
#include "data_inc/D_001AEC64.inc"
};

s32 g_megaturret_shot_param DATA_SECTION(D_001AEC68) = {
#include "data_inc/D_001AEC68.inc"
};

char g_museum_entry_vec[24] DATA_SECTION(D_001AEC98) = {
#include "data_inc/D_001AEC98.inc"
};

u32 g_megaturret_spawn_params[] DATA_SECTION(D_001AEC70) = {
#include "data_inc/D_001AEC70.inc"
};

f32 g_beam_quad_offsets_a[4][4] DATA_SECTION(D_001AECF0) = {
#include "data_inc/D_001AECF0.inc"
};

f32 g_beam_quad_offsets_b[4][4] DATA_SECTION(D_001AED30) = {
#include "data_inc/D_001AED30.inc"
};

EffectUV g_beam_quad_uvs[4] DATA_SECTION(D_001AED70) = {
#include "data_inc/D_001AED70.inc"
};

PAIR8 g_beam_ids_a DATA_SECTION(D_001AED90) = {
#include "data_inc/D_001AED90.inc"
};

PAIR8 g_beam_ids_b DATA_SECTION(D_001AED98) = {
#include "data_inc/D_001AED98.inc"
};

f32 D_001AED98_next[] DATA_SECTION(D_001AED98_next) = {
#include "data_inc/D_001AED98_next.inc"
};

s32 g_tether_reset_flag DATA_SECTION(D_001AEDF0) = {
#include "data_inc/D_001AEDF0.inc"
};

f32 g_tether_reach DATA_SECTION(D_001AEDF4) = {
#include "data_inc/D_001AEDF4.inc"
};

f32 D_001AEDF4_next[] DATA_SECTION(D_001AEDF4_next) = {
#include "data_inc/D_001AEDF4_next.inc"
};

f32 g_tether_side_limit DATA_SECTION(D_001AEDF8) = {
#include "data_inc/D_001AEDF8.inc"
};

f32 g_tether_angle_limit DATA_SECTION(D_001AEDFC) = {
#include "data_inc/D_001AEDFC.inc"
};

f32 g_tether_height_phase_step DATA_SECTION(D_001AEE00) = {
#include "data_inc/D_001AEE00.inc"
};

f32 g_tether_amp_start DATA_SECTION(D_001AEE04) = {
#include "data_inc/D_001AEE04.inc"
};

f32 g_tether_amp_end DATA_SECTION(D_001AEE08) = {
#include "data_inc/D_001AEE08.inc"
};

s32 g_tether_height_phase DATA_SECTION(D_001AEE0C) = 0;

f32 D_001AEE0C_next[] DATA_SECTION(D_001AEE0C_next) = {
#include "data_inc/D_001AEE0C_next.inc"
};

f32 g_tether_height_phase_speed DATA_SECTION(D_001AEE10) = {
#include "data_inc/D_001AEE10.inc"
};

s32 g_tether_angle_phase DATA_SECTION(D_001AEE14) = 0;

f32 D_001AEE14_next[] DATA_SECTION(D_001AEE14_next) = {
#include "data_inc/D_001AEE14_next.inc"
};

f32 g_tether_angle_phase_speed DATA_SECTION(D_001AEE18) = {
#include "data_inc/D_001AEE18.inc"
};

f32 g_tether_angle_step DATA_SECTION(D_001AEE1C) = {
#include "data_inc/D_001AEE1C.inc"
};

f32 g_tether_wave_amp DATA_SECTION(D_001AEE20) = {
#include "data_inc/D_001AEE20.inc"
};

f32 g_tether_radial_scale DATA_SECTION(D_001AEE24) = {
#include "data_inc/D_001AEE24.inc"
};

s32 g_tether_wave_phase DATA_SECTION(D_001AEE28) = 0;

f32 D_001AEE28_next DATA_SECTION(D_001AEE28_next) = {
#include "data_inc/D_001AEE28_next.inc"
};

char D_001AEE28_next2[] DATA_SECTION(D_001AEE28_next2) = {
#include "data_inc/D_001AEE28_next2.inc"
};

f32 g_tether_wave_phase_speed DATA_SECTION(D_001AEE2C) = {
#include "data_inc/D_001AEE2C.inc"
};

f32 g_tether_wave_step DATA_SECTION(D_001AEE30) = {
#include "data_inc/D_001AEE30.inc"
};

f32 g_tether_jitter_min DATA_SECTION(D_001AEE44) = 0;

f32 g_tether_jitter_max DATA_SECTION(D_001AEE48) = {
#include "data_inc/D_001AEE48.inc"
};

f32 g_beam_core_uv_offset DATA_SECTION(D_001AEE4C) = 0;

s32 g_beam_core_color DATA_SECTION(D_001AEE54) = {
#include "data_inc/D_001AEE54.inc"
};

s32 g_beam_halo_color DATA_SECTION(D_001AEE58) = {
#include "data_inc/D_001AEE58.inc"
};

s32 g_beam_normal_scale DATA_SECTION(D_001AEE5C) = {
#include "data_inc/D_001AEE5C.inc"
};

s32 g_tether_copy_value DATA_SECTION(D_001AEE84) = {
#include "data_inc/D_001AEE84.inc"
};

f32 D_001AEE84_next[] DATA_SECTION(D_001AEE84_next) = {
#include "data_inc/D_001AEE84_next.inc"
};

f32 g_tether_scratch_scale DATA_SECTION(D_001AEE88) = {
#include "data_inc/D_001AEE88.inc"
};

f32 g_tether_angle_weight DATA_SECTION(D_001AEE8C) = {
#include "data_inc/D_001AEE8C.inc"
};

s32 g_beam_core_texture DATA_SECTION(D_001AEE98) = {
#include "data_inc/D_001AEE98.inc"
};

s32 g_beam_halo_texture DATA_SECTION(D_001AEE9C) = {
#include "data_inc/D_001AEE9C.inc"
};

EffectRow g_anchor_glow_quad_offsets[4] DATA_SECTION(D_001AEEA0) = {
#include "data_inc/D_001AEEA0.inc"
};

u32 g_anchor_glow_uv_u[] DATA_SECTION(D_001AEEE0) = {
#include "data_inc/D_001AEEE0.inc"
};

s32 g_anchor_glow_uv_v DATA_SECTION(D_001AEEE4) = {
#include "data_inc/D_001AEEE4.inc"
};

f32 D_001AEEE4_next[] DATA_SECTION(D_001AEEE4_next) = {
#include "data_inc/D_001AEEE4_next.inc"
};

u32 g_anchor_glow_color DATA_SECTION(D_001AEF00) = {
#include "data_inc/D_001AEF00.inc"
};

s32 D_001AEF00_next DATA_SECTION(D_001AEF00_next) = {
#include "data_inc/D_001AEF00_next.inc"
};

f32 g_anchor_glow_size_small DATA_SECTION(D_001AEF08) = {
#include "data_inc/D_001AEF08.inc"
};

f32 g_anchor_glow_size_large DATA_SECTION(D_001AEF0C) = {
#include "data_inc/D_001AEF0C.inc"
};

u32 D_001AEF0C_next[] DATA_SECTION(D_001AEF0C_next) = {
#include "data_inc/D_001AEF0C_next.inc"
};

s32 g_random_vector_frame DATA_SECTION(D_001AEF60) = 0;

s32 g_beam_reset_flag DATA_SECTION(D_001AEFA0) = {
#include "data_inc/D_001AEFA0.inc"
};

f32 g_beam_reach DATA_SECTION(D_001AEFA4) = {
#include "data_inc/D_001AEFA4.inc"
};

f32 D_001AEFA4_next[] DATA_SECTION(D_001AEFA4_next) = {
#include "data_inc/D_001AEFA4_next.inc"
};

s32 g_beam_state_word_a DATA_SECTION(D_001AEFBC) = 0;

s32 g_beam_state_word_b DATA_SECTION(D_001AEFC4) = 0;

s32 g_beam_state_word_c DATA_SECTION(D_001AEFD8) = 0;

s32 g_ribbon_top_alpha DATA_SECTION(D_001AEFE4) = {
#include "data_inc/D_001AEFE4.inc"
};

u32 D_001AEFE4_next[] DATA_SECTION(D_001AEFE4_next) = {
#include "data_inc/D_001AEFE4_next.inc"
};

s32 g_ribbon_bottom_alpha DATA_SECTION(D_001AEFEC) = {
#include "data_inc/D_001AEFEC.inc"
};

u32 D_001AEFEC_next[] DATA_SECTION(D_001AEFEC_next) = {
#include "data_inc/D_001AEFEC_next.inc"
};

f32 g_ribbon_uv_scroll DATA_SECTION(D_001AEFFC) = 0;

f32 g_ribbon_scroll_step DATA_SECTION(D_001AF000) = {
#include "data_inc/D_001AF000.inc"
};

s32 g_ribbon_core_end_color DATA_SECTION(D_001AF004) = {
#include "data_inc/D_001AF004.inc"
};

s32 g_ribbon_halo_color DATA_SECTION(D_001AF008) = {
#include "data_inc/D_001AF008.inc"
};

s32 g_ribbon_bottom_color DATA_SECTION(D_001AF00C) = {
#include "data_inc/D_001AF00C.inc"
};

f32 g_ribbon_normal_scale DATA_SECTION(D_001AF018) = {
#include "data_inc/D_001AF018.inc"
};

f32 g_ribbon_core_width DATA_SECTION(D_001AF01C) = {
#include "data_inc/D_001AF01C.inc"
};

u32 D_001AF01C_next[] DATA_SECTION(D_001AF01C_next) = {
#include "data_inc/D_001AF01C_next.inc"
};

f32 g_ribbon_outer_normal_scale DATA_SECTION(D_001AF028) = {
#include "data_inc/D_001AF028.inc"
};

f32 g_ribbon_outer_core_width DATA_SECTION(D_001AF02C) = {
#include "data_inc/D_001AF02C.inc"
};

u32 D_001AF02C_next[] DATA_SECTION(D_001AF02C_next) = {
#include "data_inc/D_001AF02C_next.inc"
};

s32 g_beam_copy_value DATA_SECTION(D_001AF040) = {
#include "data_inc/D_001AF040.inc"
};

f32 g_beam_particle_speed DATA_SECTION(D_001AF044) = {
#include "data_inc/D_001AF044.inc"
};

f32 D_001AF044_next[] DATA_SECTION(D_001AF044_next) = {
#include "data_inc/D_001AF044_next.inc"
};

f32 g_ribbon_halo_width DATA_SECTION(D_001AF04C) = {
#include "data_inc/D_001AF04C.inc"
};

f32 g_ribbon_outer_halo_width DATA_SECTION(D_001AF050) = {
#include "data_inc/D_001AF050.inc"
};

s32 g_ribbon_core_texture DATA_SECTION(D_001AF054) = {
#include "data_inc/D_001AF054.inc"
};

s32 g_ribbon_halo_texture DATA_SECTION(D_001AF058) = {
#include "data_inc/D_001AF058.inc"
};

EffectRow g_anchor_glow_level_offsets[4] DATA_SECTION(D_001AF060) = {
#include "data_inc/D_001AF060.inc"
};

u32 g_anchor_glow_level_uv_u[] DATA_SECTION(D_001AF0A0) = {
#include "data_inc/D_001AF0A0.inc"
};

s32 g_anchor_glow_level_uv_v DATA_SECTION(D_001AF0A4) = {
#include "data_inc/D_001AF0A4.inc"
};

f32 D_001AF0A4_next[] DATA_SECTION(D_001AF0A4_next) = {
#include "data_inc/D_001AF0A4_next.inc"
};

u32 g_anchor_glow_level_color DATA_SECTION(D_001AF0C0) = {
#include "data_inc/D_001AF0C0.inc"
};

s32 D_001AF0C0_next DATA_SECTION(D_001AF0C0_next) = {
#include "data_inc/D_001AF0C0_next.inc"
};

f32 g_anchor_glow_level_size_small DATA_SECTION(D_001AF0C8) = {
#include "data_inc/D_001AF0C8.inc"
};

f32 g_anchor_glow_level_size_large DATA_SECTION(D_001AF0CC) = {
#include "data_inc/D_001AF0CC.inc"
};

u32 D_001AF0CC_next[] DATA_SECTION(D_001AF0CC_next) = {
#include "data_inc/D_001AF0CC_next.inc"
};

s32 g_nanotech_last_time DATA_SECTION(D_001AF0F8) = 0;

s32 g_nanotech_cooldown DATA_SECTION(D_001AF0FC) = 0;

f32 D_001AF0FC_next[] DATA_SECTION(D_001AF0FC_next) = {
#include "data_inc/D_001AF0FC_next.inc"
};

f32 g_nanotech_slot_rotation_step DATA_SECTION(D_001AF108) = {
#include "data_inc/D_001AF108.inc"
};

u8 g_nanotech_phase_step DATA_SECTION(D_001AF10C) = {
#include "data_inc/D_001AF10C.inc"
};

f32 g_nanotech_slot_scale DATA_SECTION(D_001AF110) = {
#include "data_inc/D_001AF110.inc"
};

f32 g_nanotech_slot_scale_alt DATA_SECTION(D_001AF114) = {
#include "data_inc/D_001AF114.inc"
};

s32 g_nanotech_slot_phase DATA_SECTION(D_001AF118) = {
#include "data_inc/D_001AF118.inc"
};

s32 g_nanotech_special_phase DATA_SECTION(D_001AF11C) = {
#include "data_inc/D_001AF11C.inc"
};

u32 D_001AF11C_next[] DATA_SECTION(D_001AF11C_next) = {
#include "data_inc/D_001AF11C_next.inc"
};

f32 g_nanotech_spin_step DATA_SECTION(D_001AF128) = {
#include "data_inc/D_001AF128.inc"
};

f32 g_nanotech_pulse_amp DATA_SECTION(D_001AF12C) = {
#include "data_inc/D_001AF12C.inc"
};

f32 g_nanotech_base_length DATA_SECTION(D_001AF130) = {
#include "data_inc/D_001AF130.inc"
};

u32 D_001AF130_next[] DATA_SECTION(D_001AF130_next) = {
#include "data_inc/D_001AF130_next.inc"
};

u16 g_nanotech_timer_init DATA_SECTION(D_001AF158) = {
#include "data_inc/D_001AF158.inc"
};

s32 g_nanotech_random_value DATA_SECTION(D_001AF15C) = {
#include "data_inc/D_001AF15C.inc"
};

s32 g_nanotech_life_min DATA_SECTION(D_001AF160) = {
#include "data_inc/D_001AF160.inc"
};

s32 g_nanotech_life_max DATA_SECTION(D_001AF164) = {
#include "data_inc/D_001AF164.inc"
};

f32 D_001AF164_next[] DATA_SECTION(D_001AF164_next) = {
#include "data_inc/D_001AF164_next.inc"
};

f32 g_nanotech_hero_push DATA_SECTION(D_001AF16C) = {
#include "data_inc/D_001AF16C.inc"
};

f32 g_nanotech_hero_offset DATA_SECTION(D_001AF170) = {
#include "data_inc/D_001AF170.inc"
};

s32 g_nanotech_duration DATA_SECTION(D_001AF174) = {
#include "data_inc/D_001AF174.inc"
};

f32 g_nanotech_scale_wobble DATA_SECTION(D_001AF178) = {
#include "data_inc/D_001AF178.inc"
};

f32 g_nanotech_float_params[8] DATA_SECTION(D_001AF180) = {
#include "data_inc/D_001AF180.inc"
};

s32 g_nanotech_amount_alt DATA_SECTION(D_001AF1A0) = {
#include "data_inc/D_001AF1A0.inc"
};

f32 g_sparkle_time_min DATA_SECTION(D_001AF1A4) = {
#include "data_inc/D_001AF1A4.inc"
};

f32 g_sparkle_time_max DATA_SECTION(D_001AF1A8) = {
#include "data_inc/D_001AF1A8.inc"
};

u8 g_sparkle_life DATA_SECTION(D_001AF1AC) = {
#include "data_inc/D_001AF1AC.inc"
};

void *g_sparkle_default_color DATA_SECTION(D_001AF1B0) = {
#include "data_inc/D_001AF1B0.inc"
};

void *g_sparkle_effect_third DATA_SECTION(D_001AF1B4) = {
#include "data_inc/D_001AF1B4.inc"
};

void *g_sparkle_other_color DATA_SECTION(D_001AF1B8) = {
#include "data_inc/D_001AF1B8.inc"
};

f32 g_sparkle_scale DATA_SECTION(D_001AF1BC) = {
#include "data_inc/D_001AF1BC.inc"
};

f32 g_sparkle_scale_third DATA_SECTION(D_001AF1C0) = {
#include "data_inc/D_001AF1C0.inc"
};

u32 g_spark_color_a_from DATA_SECTION(D_001AF1C4) = {
#include "data_inc/D_001AF1C4.inc"
};

u32 g_spark_color_a_to DATA_SECTION(D_001AF1C8) = {
#include "data_inc/D_001AF1C8.inc"
};

u32 g_spark_color_b_from DATA_SECTION(D_001AF1CC) = {
#include "data_inc/D_001AF1CC.inc"
};

u32 g_spark_color_b_to DATA_SECTION(D_001AF1D0) = {
#include "data_inc/D_001AF1D0.inc"
};

s32 g_spark_param_a DATA_SECTION(D_001AF1D4) = 0;

s32 g_spark_param_b DATA_SECTION(D_001AF1D8) = {
#include "data_inc/D_001AF1D8.inc"
};

f32 g_spark_spin_table[4] DATA_SECTION(D_001AF1E0) = {
#include "data_inc/D_001AF1E0.inc"
};

f32 g_spark_size_table[4] DATA_SECTION(D_001AF1F0) = {
#include "data_inc/D_001AF1F0.inc"
};

f32 g_spark_height_table[4] DATA_SECTION(D_001AF200) = {
#include "data_inc/D_001AF200.inc"
};

s16 g_nanotech_ball_rows[16] DATA_SECTION(D_001AF210) = {
#include "data_inc/D_001AF210.inc"
};

s32 g_ball_texture_word_a DATA_SECTION(D_001AF230) = 0;

s32 g_ball_texture_word_b DATA_SECTION(D_001AF234) = {
#include "data_inc/D_001AF234.inc"
};

s32 g_ball_texture_word_c DATA_SECTION(D_001AF238) = 0;

s32 g_nanotech_ball_tex_bits_low DATA_SECTION(D_001AF23C) = {
#include "data_inc/D_001AF23C.inc"
};

s32 g_nanotech_ball_tex_bits_high DATA_SECTION(D_001AF240) = {
#include "data_inc/D_001AF240.inc"
};

u32 g_nanotech_ball_texture_id DATA_SECTION(D_001AF244) = {
#include "data_inc/D_001AF244.inc"
};

u32 g_nanotech_ball_color_a DATA_SECTION(D_001AF248) = {
#include "data_inc/D_001AF248.inc"
};

u32 g_nanotech_ball_color_b DATA_SECTION(D_001AF24C) = {
#include "data_inc/D_001AF24C.inc"
};

f32 g_nanotech_ball_inner_scale DATA_SECTION(D_001AF250) = {
#include "data_inc/D_001AF250.inc"
};

u32 g_nanotech_ball_alpha_color_a DATA_SECTION(D_001AF254) = {
#include "data_inc/D_001AF254.inc"
};

u32 g_nanotech_ball_alpha_color_b DATA_SECTION(D_001AF258) = {
#include "data_inc/D_001AF258.inc"
};

u32 g_nanotech_ball_texture_id_alt DATA_SECTION(D_001AF25C) = {
#include "data_inc/D_001AF25C.inc"
};

f32 g_nanotech_ball_normalize_length DATA_SECTION(D_001AF260) = {
#include "data_inc/D_001AF260.inc"
};

f32 g_nanotech_ball_scale_factor DATA_SECTION(D_001AF264) = {
#include "data_inc/D_001AF264.inc"
};

u32 D_001AF264_next[] DATA_SECTION(D_001AF264_next) = {
#include "data_inc/D_001AF264_next.inc"
};

s32 g_dynamo_launch_mode DATA_SECTION(D_001AF548) = 0;

f32 g_nearest_search_range DATA_SECTION(D_001AF54C) = {
#include "data_inc/D_001AF54C.inc"
};

u32 D_001AF54C_next[] DATA_SECTION(D_001AF54C_next) = {
#include "data_inc/D_001AF54C_next.inc"
};

f32 g_lock_on_sprite_angle DATA_SECTION(D_001AF57C) = 0;

u32 D_001AF57C_next[] DATA_SECTION(D_001AF57C_next) = {
#include "data_inc/D_001AF57C_next.inc"
};

char *g_linked_moby_private_data DATA_SECTION(D_001AF880) = 0;

u32 D_001AF880_next[] DATA_SECTION(D_001AF880_next) = {
#include "data_inc/D_001AF880_next.inc"
};

f32 g_spark_ring_radius DATA_SECTION(D_001AF908) = {
#include "data_inc/D_001AF908.inc"
};

s32 g_spark_ring_spark_count DATA_SECTION(D_001AF918) = {
#include "data_inc/D_001AF918.inc"
};

u16 g_spark_ring_life DATA_SECTION(D_001AF91C) = {
#include "data_inc/D_001AF91C.inc"
};

f32 g_spark_ring_speed DATA_SECTION(D_001AF920) = {
#include "data_inc/D_001AF920.inc"
};

f32 g_spark_ring_size DATA_SECTION(D_001AF924) = {
#include "data_inc/D_001AF924.inc"
};

s32 g_spark_ring_color DATA_SECTION(D_001AF928) = {
#include "data_inc/D_001AF928.inc"
};

u8 g_spark_ring_alpha DATA_SECTION(D_001AF92C) = {
#include "data_inc/D_001AF92C.inc"
};

f32 g_spark_ring_max_growth DATA_SECTION(D_001AF930) = {
#include "data_inc/D_001AF930.inc"
};

char g_str_hover_enemy_debug[32] DATA_SECTION(D_001AFA80) = {
#include "data_inc/D_001AFA80.inc"
};

Words128 g_gfx_quad_template_table[4] DATA_SECTION(D_001AFAA0) = {
#include "data_inc/D_001AFAA0.inc"
};

u32 D_001AFAA0_next[] DATA_SECTION(D_001AFAA0_next) = {
#include "data_inc/D_001AFAA0_next.inc"
};

char g_str_turret_ticks_debug[24] DATA_SECTION(D_001AFAE0) = {
#include "data_inc/D_001AFAE0.inc"
};

f32 g_turret_part_scale DATA_SECTION(D_001AFAF8) = {
#include "data_inc/D_001AFAF8.inc"
};

s32 g_turret_random_range DATA_SECTION(D_001AFAFC) = {
#include "data_inc/D_001AFAFC.inc"
};

s32 g_explosion_particle_trim DATA_SECTION(D_001AFC6C) = 0;

u32 D_001AFC6C_next[] DATA_SECTION(D_001AFC6C_next) = {
#include "data_inc/D_001AFC6C_next.inc"
};

s32 g_shot_moby_initialized DATA_SECTION(D_001AFDF4) = 0;

u32 g_shot_query_params[] DATA_SECTION(D_001AFE00) = {
#include "data_inc/D_001AFE00.inc"
};

f32 g_hit_sparks_speed_min DATA_SECTION(D_001AFE0C) = {
#include "data_inc/D_001AFE0C.inc"
};

f32 g_hit_sparks_speed_max DATA_SECTION(D_001AFE10) = {
#include "data_inc/D_001AFE10.inc"
};

f32 g_hit_sparks_velocity_z_min DATA_SECTION(D_001AFE14) = {
#include "data_inc/D_001AFE14.inc"
};

f32 g_hit_sparks_velocity_z_max DATA_SECTION(D_001AFE18) = {
#include "data_inc/D_001AFE18.inc"
};

f32 g_hit_sparks_ground_param DATA_SECTION(D_001AFE1C) = {
#include "data_inc/D_001AFE1C.inc"
};

f32 g_hit_sparks_size_min DATA_SECTION(D_001AFE20) = {
#include "data_inc/D_001AFE20.inc"
};

f32 g_hit_sparks_size_max DATA_SECTION(D_001AFE24) = {
#include "data_inc/D_001AFE24.inc"
};

u32 D_001AFE24_next[] DATA_SECTION(D_001AFE24_next) = {
#include "data_inc/D_001AFE24_next.inc"
};

f32 g_moby_fire_shot_extra DATA_SECTION(D_001AFF08) = {
#include "data_inc/D_001AFF08.inc"
};

char g_str_hovering_robot_debug[24] DATA_SECTION(D_001AFFD8) = {
#include "data_inc/D_001AFFD8.inc"
};

s32 g_robot_glow_flash_param_a DATA_SECTION(D_001AFFF0) = {
#include "data_inc/D_001AFFF0.inc"
};

s32 g_robot_glow_flash_param_b DATA_SECTION(D_001AFFF4) = {
#include "data_inc/D_001AFFF4.inc"
};

f32 D_001AFFF4_next[] DATA_SECTION(D_001AFFF4_next) = {
#include "data_inc/D_001AFFF4_next.inc"
};

char g_str_robot_debug[32] DATA_SECTION(D_001B0020) = {
#include "data_inc/D_001B0020.inc"
};

u32 g_path_enemy_refresh_range DATA_SECTION(D_001B00A4) = {
#include "data_inc/D_001B00A4.inc"
};

f32 g_thrown_object_speed DATA_SECTION(D_001B00F8) = {
#include "data_inc/D_001B00F8.inc"
};

f32 g_vehicle_probe_lift DATA_SECTION(D_001B0108) = {
#include "data_inc/D_001B0108.inc"
};

f32 g_vehicle_probe_radius DATA_SECTION(D_001B010C) = {
#include "data_inc/D_001B010C.inc"
};

char g_str_hud_timer_a_format[20] DATA_SECTION(D_001B0110) = {
#include "data_inc/D_001B0110.inc"
};

f32 g_vehicle_ground_lerp_rate DATA_SECTION(D_001B0130) = {
#include "data_inc/D_001B0130.inc"
};

f32 g_vehicle_ground_angle_scale DATA_SECTION(D_001B0134) = {
#include "data_inc/D_001B0134.inc"
};

u32 D_001B01B4_prev[] DATA_SECTION(D_001B01B4_prev) = {
#include "data_inc/D_001B01B4_prev.inc"
};

s32 g_distortion_ring_bits_base DATA_SECTION(D_001B01B4) = {
#include "data_inc/D_001B01B4.inc"
};

s32 g_distortion_ring_bits_mid_a DATA_SECTION(D_001B01B8) = {
#include "data_inc/D_001B01B8.inc"
};

s32 g_distortion_ring_bits_mid_b DATA_SECTION(D_001B01BC) = 0;

s32 g_distortion_ring_bits_mid_c DATA_SECTION(D_001B01C0) = 0;

s32 g_distortion_ring_bits_high DATA_SECTION(D_001B01C4) = {
#include "data_inc/D_001B01C4.inc"
};

s32 g_distortion_ring_texture_id DATA_SECTION(D_001B01C8) = {
#include "data_inc/D_001B01C8.inc"
};

u32 g_distortion_ring_color DATA_SECTION(D_001B01CC) = {
#include "data_inc/D_001B01CC.inc"
};

u32 D_001B01CC_next[] DATA_SECTION(D_001B01CC_next) = {
#include "data_inc/D_001B01CC_next.inc"
};

s32 g_thrown_burst_initialized DATA_SECTION(D_001B01E8) = 0;

char g_str_hero_hit_by_object_debug[56] DATA_SECTION(D_001B01F0) = {
#include "data_inc/D_001B01F0.inc"
};

f32 g_falling_chunk_random_range DATA_SECTION(D_001B0228) = {
#include "data_inc/D_001B0228.inc"
};

u32 D_001B0228_next[] DATA_SECTION(D_001B0228_next) = {
#include "data_inc/D_001B0228_next.inc"
};

char g_str_hero_under_falling_debug[] DATA_SECTION(D_001B0238) = {
#include "data_inc/D_001B0238.inc"
};

s32 g_blast_state_flag DATA_SECTION(D_001B0590) = 0;

f32 g_trail_sparkle_size DATA_SECTION(D_001B0594) = {
#include "data_inc/D_001B0594.inc"
};

f32 g_trail_sparkle_red_size DATA_SECTION(D_001B0598) = {
#include "data_inc/D_001B0598.inc"
};

s32 g_quad_packet_tag_bits_base DATA_SECTION(D_001B059C) = 0;

s32 g_quad_packet_tag_bits_mid_a DATA_SECTION(D_001B05A0) = {
#include "data_inc/D_001B05A0.inc"
};

s32 g_quad_packet_tag_bits_mid_b DATA_SECTION(D_001B05A4) = 0;

s32 g_quad_packet_tag_bits_mid_c DATA_SECTION(D_001B05A8) = {
#include "data_inc/D_001B05A8.inc"
};

s32 g_quad_packet_tag_bits_high DATA_SECTION(D_001B05AC) = {
#include "data_inc/D_001B05AC.inc"
};

u32 g_quad_packet_color DATA_SECTION(D_001B05B0) = {
#include "data_inc/D_001B05B0.inc"
};

f32 D_001B05B0_next DATA_SECTION(D_001B05B0_next) = {
#include "data_inc/D_001B05B0_next.inc"
};

u32 D_001B05B0_next2[] DATA_SECTION(D_001B05B0_next2) = {
#include "data_inc/D_001B05B0_next2.inc"
};

HoverbikeAxes g_hoverbike_axes DATA_SECTION(D_001B0630) = {
#include "data_inc/D_001B0630.inc"
};

f32 g_explosion_angle_scale DATA_SECTION(D_001B06C4) = {
#include "data_inc/D_001B06C4.inc"
};

f32 g_explosion_size_scale DATA_SECTION(D_001B06C8) = {
#include "data_inc/D_001B06C8.inc"
};

s32 g_explosion_particle_kind DATA_SECTION(D_001B06CC) = {
#include "data_inc/D_001B06CC.inc"
};

f32 D_001B06CC_next DATA_SECTION(D_001B06CC_next) = {
#include "data_inc/D_001B06CC_next.inc"
};

s32 D_001B06CC_next2 DATA_SECTION(D_001B06CC_next2) = {
#include "data_inc/D_001B06CC_next2.inc"
};

s32 D_001B06CC_next3 DATA_SECTION(D_001B06CC_next3) = {
#include "data_inc/D_001B06CC_next3.inc"
};

f32 D_001B06CC_next4 DATA_SECTION(D_001B06CC_next4) = {
#include "data_inc/D_001B06CC_next4.inc"
};

f32 D_001B06CC_next5 DATA_SECTION(D_001B06CC_next5) = {
#include "data_inc/D_001B06CC_next5.inc"
};

u32 D_001B06CC_next6[] DATA_SECTION(D_001B06CC_next6) = {
#include "data_inc/D_001B06CC_next6.inc"
};

s16 g_blast_moby_first_id_a DATA_SECTION(D_001B0750) = {
#include "data_inc/D_001B0750.inc"
};

s16 g_blast_moby_first_id_b DATA_SECTION(D_001B0754) = {
#include "data_inc/D_001B0754.inc"
};

u32 D_001B0754_next[] DATA_SECTION(D_001B0754_next) = {
#include "data_inc/D_001B0754_next.inc"
};

s16 g_blast_moby_second_id DATA_SECTION(D_001B0778) = {
#include "data_inc/D_001B0778.inc"
};

s16 g_blast_moby_first_id_c DATA_SECTION(D_001B077C) = {
#include "data_inc/D_001B077C.inc"
};

f32 g_blast_size_min DATA_SECTION(D_001B0780) = {
#include "data_inc/D_001B0780.inc"
};

f32 g_blast_size_max DATA_SECTION(D_001B0784) = {
#include "data_inc/D_001B0784.inc"
};

f32 g_blast_speed_min DATA_SECTION(D_001B0788) = {
#include "data_inc/D_001B0788.inc"
};

f32 g_blast_speed_max DATA_SECTION(D_001B078C) = {
#include "data_inc/D_001B078C.inc"
};

f32 g_blast_velocity_z_min DATA_SECTION(D_001B0790) = 0;

f32 g_blast_velocity_z_max DATA_SECTION(D_001B0794) = {
#include "data_inc/D_001B0794.inc"
};

f32 g_blast_fade_life_scale DATA_SECTION(D_001B0798) = {
#include "data_inc/D_001B0798.inc"
};

f32 g_blast_position_spread DATA_SECTION(D_001B079C) = {
#include "data_inc/D_001B079C.inc"
};

s32 g_blast_kind_min DATA_SECTION(D_001B07A0) = {
#include "data_inc/D_001B07A0.inc"
};

s32 g_blast_kind_max DATA_SECTION(D_001B07A4) = {
#include "data_inc/D_001B07A4.inc"
};

u32 D_001B07A4_next[] DATA_SECTION(D_001B07A4_next) = {
#include "data_inc/D_001B07A4_next.inc"
};

f32 g_blast_energy_min DATA_SECTION(D_001B07E4) = {
#include "data_inc/D_001B07E4.inc"
};

f32 g_blast_energy_max DATA_SECTION(D_001B07E8) = {
#include "data_inc/D_001B07E8.inc"
};

f32 g_blast_other_spread DATA_SECTION(D_001B07EC) = {
#include "data_inc/D_001B07EC.inc"
};

f32 g_blast_back_speed_min DATA_SECTION(D_001B07F0) = {
#include "data_inc/D_001B07F0.inc"
};

f32 g_blast_back_speed_max DATA_SECTION(D_001B07F4) = {
#include "data_inc/D_001B07F4.inc"
};

u8 g_blast_sub_byte DATA_SECTION(D_001B07F8) = {
#include "data_inc/D_001B07F8.inc"
};

s32 g_blast_kind_alt_min DATA_SECTION(D_001B07FC) = {
#include "data_inc/D_001B07FC.inc"
};

s32 g_blast_kind_alt_max DATA_SECTION(D_001B0800) = {
#include "data_inc/D_001B0800.inc"
};

f32 g_blast_delta_length DATA_SECTION(D_001B0804) = {
#include "data_inc/D_001B0804.inc"
};

f32 g_blast_spark_size DATA_SECTION(D_001B0808) = {
#include "data_inc/D_001B0808.inc"
};

f32 g_blast_spark_spread DATA_SECTION(D_001B080C) = {
#include "data_inc/D_001B080C.inc"
};

s32 g_blast_spark_param DATA_SECTION(D_001B0810) = {
#include "data_inc/D_001B0810.inc"
};

s32 D_001B0810_next DATA_SECTION(D_001B0810_next) = {
#include "data_inc/D_001B0810_next.inc"
};

f32 D_001B0810_next2[] DATA_SECTION(D_001B0810_next2) = {
#include "data_inc/D_001B0810_next2.inc"
};

f32 g_blast_moby_height_limit DATA_SECTION(D_001B081C) = {
#include "data_inc/D_001B081C.inc"
};

s32 g_cam_zoom_effect_source DATA_SECTION(D_001B0820) = {
#include "data_inc/D_001B0820.inc"
};

s32 g_cam_zoom_effect_target DATA_SECTION(D_001B0824) = 0;

s16 g_blast_moby_state_short_a DATA_SECTION(D_001B0828) = {
#include "data_inc/D_001B0828.inc"
};

s16 g_blast_moby_state_short_b DATA_SECTION(D_001B082C) = {
#include "data_inc/D_001B082C.inc"
};

f32 D_001B082C_next[] DATA_SECTION(D_001B082C_next) = {
#include "data_inc/D_001B082C_next.inc"
};

s32 g_blast_moby_state_word DATA_SECTION(D_001B0834) = {
#include "data_inc/D_001B0834.inc"
};

s32 g_blast_moby_extra_word DATA_SECTION(D_001B0838) = {
#include "data_inc/D_001B0838.inc"
};

u32 D_001B0838_next[] DATA_SECTION(D_001B0838_next) = {
#include "data_inc/D_001B0838_next.inc"
};

f32 g_cam_zoom_scale DATA_SECTION(D_001B0870) = {
#include "data_inc/D_001B0870.inc"
};

s32 D_001B0870_next DATA_SECTION(D_001B0870_next) = {
#include "data_inc/D_001B0870_next.inc"
};

u32 D_001B0870_next2[] DATA_SECTION(D_001B0870_next2) = {
#include "data_inc/D_001B0870_next2.inc"
};

f32 g_shockwave_ring_duration DATA_SECTION(D_001B0954) = {
#include "data_inc/D_001B0954.inc"
};

f32 g_ridden_vehicle_rate DATA_SECTION(D_001B0958) = {
#include "data_inc/D_001B0958.inc"
};

s32 g_vehicle_gun_sound_voice DATA_SECTION(D_001B095C) = {
#include "data_inc/D_001B095C.inc"
};

s32 g_ridden_vehicle_value DATA_SECTION(D_001B0964) = {
#include "data_inc/D_001B0964.inc"
};

f32 D_001B0964_next[] DATA_SECTION(D_001B0964_next) = {
#include "data_inc/D_001B0964_next.inc"
};

f32 g_ridden_vehicle_probe_lift DATA_SECTION(D_001B096C) = {
#include "data_inc/D_001B096C.inc"
};

f32 g_ridden_vehicle_probe_radius DATA_SECTION(D_001B0970) = {
#include "data_inc/D_001B0970.inc"
};

char g_str_hud_timer_b_format[16] DATA_SECTION(D_001B0978) = {
#include "data_inc/D_001B0978.inc"
};

u32 g_vehicle_gun_aim_params[] DATA_SECTION(D_001B0988) = {
#include "data_inc/D_001B0988.inc"
};

f32 g_vehicle_gun_aim_phase_a DATA_SECTION(D_001B0994) = 0;

f32 g_vehicle_gun_aim_phase_b DATA_SECTION(D_001B0998) = {
#include "data_inc/D_001B0998.inc"
};

f32 D_001B0998_next DATA_SECTION(D_001B0998_next) = {
#include "data_inc/D_001B0998_next.inc"
};

f32 g_vehicle_max_speed DATA_SECTION(D_001B09A0) = {
#include "data_inc/D_001B09A0.inc"
};

f32 D_001B09A0_next DATA_SECTION(D_001B09A0_next) = {
#include "data_inc/D_001B09A0_next.inc"
};

f32 D_001B09A0_next2[] DATA_SECTION(D_001B09A0_next2) = {
#include "data_inc/D_001B09A0_next2.inc"
};

SweepRecord g_vehicle_sweep_settings DATA_SECTION(D_001B09B0) = {
#include "data_inc/D_001B09B0.inc"
};

f32 g_ridden_vehicle_ground_lerp_rate DATA_SECTION(D_001B09C8) = {
#include "data_inc/D_001B09C8.inc"
};

f32 g_ridden_vehicle_ground_angle_scale DATA_SECTION(D_001B09CC) = {
#include "data_inc/D_001B09CC.inc"
};

u32 D_001B0A4C_prev[] DATA_SECTION(D_001B0A4C_prev) = {
#include "data_inc/D_001B0A4C_prev.inc"
};

s32 g_shockwave_ring_bits_base DATA_SECTION(D_001B0A4C) = {
#include "data_inc/D_001B0A4C.inc"
};

s32 g_shockwave_ring_bits_mid_a DATA_SECTION(D_001B0A50) = {
#include "data_inc/D_001B0A50.inc"
};

s32 g_shockwave_ring_bits_mid_b DATA_SECTION(D_001B0A54) = 0;

s32 g_shockwave_ring_bits_mid_c DATA_SECTION(D_001B0A58) = 0;

s32 g_shockwave_ring_bits_high DATA_SECTION(D_001B0A5C) = {
#include "data_inc/D_001B0A5C.inc"
};

s32 g_shockwave_ring_texture_id DATA_SECTION(D_001B0A60) = {
#include "data_inc/D_001B0A60.inc"
};

u32 g_shockwave_ring_color DATA_SECTION(D_001B0A64) = {
#include "data_inc/D_001B0A64.inc"
};

f32 D_001B0A64_next[] DATA_SECTION(D_001B0A64_next) = {
#include "data_inc/D_001B0A64_next.inc"
};

void *g_active_root_object DATA_SECTION(D_001B0A70) = 0;

u32 D_001B0A70_next[] DATA_SECTION(D_001B0A70_next) = {
#include "data_inc/D_001B0A70_next.inc"
};

f32 g_explosion_speed_a DATA_SECTION(D_001B0A80) = {
#include "data_inc/D_001B0A80.inc"
};

f32 g_explosion_speed_b DATA_SECTION(D_001B0A84) = {
#include "data_inc/D_001B0A84.inc"
};

char g_str_moby_release_debug[] DATA_SECTION(D_001B0A88) = {
#include "data_inc/D_001B0A88.inc"
};

s32 g_box_margin DATA_SECTION(D_001B0ACC) = {
#include "data_inc/D_001B0ACC.inc"
};

f32 D_w DATA_SECTION(D_w) = {
#include "data_inc/D_w.inc"
};

f32 D_glow DATA_SECTION(D_glow) = {
#include "data_inc/D_glow.inc"
};

f32 D_len DATA_SECTION(D_len) = {
#include "data_inc/D_len.inc"
};

f32 g_explode_hurt_distance_a DATA_SECTION(D_001B0C30) = {
#include "data_inc/D_001B0C30.inc"
};

f32 g_explode_hurt_distance_b DATA_SECTION(D_001B0C34) = {
#include "data_inc/D_001B0C34.inc"
};

s32 D_001B0C34_next DATA_SECTION(D_001B0C34_next) = {
#include "data_inc/D_001B0C34_next.inc"
};

f32 D_001B0C34_next2 DATA_SECTION(D_001B0C34_next2) = {
#include "data_inc/D_001B0C34_next2.inc"
};

f32 D_001B0C34_next3 DATA_SECTION(D_001B0C34_next3) = {
#include "data_inc/D_001B0C34_next3.inc"
};

f32 D_001B0C34_next4 DATA_SECTION(D_001B0C34_next4) = {
#include "data_inc/D_001B0C34_next4.inc"
};

f32 D_001B0C34_next5 DATA_SECTION(D_001B0C34_next5) = {
#include "data_inc/D_001B0C34_next5.inc"
};

f32 D_001B0C34_next6 DATA_SECTION(D_001B0C34_next6) = {
#include "data_inc/D_001B0C34_next6.inc"
};

s32 D_001B0C34_next7 DATA_SECTION(D_001B0C34_next7) = {
#include "data_inc/D_001B0C34_next7.inc"
};

u32 D_001B0C34_next8[] DATA_SECTION(D_001B0C34_next8) = {
#include "data_inc/D_001B0C34_next8.inc"
};

char g_str_item_reward_trigger_debug[56] DATA_SECTION(D_001B0ED0) = {
#include "data_inc/D_001B0ED0.inc"
};

s32 g_thermanator_beam_colors[] DATA_SECTION(D_001B0F08) = {
#include "data_inc/D_001B0F08.inc"
};

void *g_health_drain_attacker DATA_SECTION(D_001B1000) = 0;

f32 D_001B1000_next DATA_SECTION(D_001B1000_next) = {
#include "data_inc/D_001B1000_next.inc"
};

u32 D_001B1000_next2[] DATA_SECTION(D_001B1000_next2) = {
#include "data_inc/D_001B1000_next2.inc"
};

f32 g_cam_pivot_angle_limit_a DATA_SECTION(D_001B11C0) = {
#include "data_inc/D_001B11C0.inc"
};

f32 g_cam_pivot_angle_limit_b DATA_SECTION(D_001B11C4) = {
#include "data_inc/D_001B11C4.inc"
};

u32 D_001B11C4_next[] DATA_SECTION(D_001B11C4_next) = {
#include "data_inc/D_001B11C4_next.inc"
};

s16 g_cam_pivot_mode_value DATA_SECTION(D_001B11D8) = {
#include "data_inc/D_001B11D8.inc"
};

f32 D_001B11D8_next DATA_SECTION(D_001B11D8_next) = {
#include "data_inc/D_001B11D8_next.inc"
};

u32 D_001B11D8_next2[] DATA_SECTION(D_001B11D8_next2) = {
#include "data_inc/D_001B11D8_next2.inc"
};

s16 g_cam_pivot_state_value_a DATA_SECTION(D_001B11F0) = {
#include "data_inc/D_001B11F0.inc"
};

s16 g_cam_pivot_state_value_b DATA_SECTION(D_001B11F4) = {
#include "data_inc/D_001B11F4.inc"
};

u32 D_001B11F4_next[] DATA_SECTION(D_001B11F4_next) = {
#include "data_inc/D_001B11F4_next.inc"
};

s16 g_cam_pivot_state_value_c DATA_SECTION(D_001B1208) = {
#include "data_inc/D_001B1208.inc"
};

f32 g_cam_pivot_offset_scale DATA_SECTION(D_001B120C) = {
#include "data_inc/D_001B120C.inc"
};

u32 D_001B120C_next[] DATA_SECTION(D_001B120C_next) = {
#include "data_inc/D_001B120C_next.inc"
};

s16 g_cam_pivot_state_half DATA_SECTION(D_001B1220) = {
#include "data_inc/D_001B1220.inc"
};

s32 D_001B1220_next DATA_SECTION(D_001B1220_next) = {
#include "data_inc/D_001B1220_next.inc"
};

u32 D_001B1220_next2[] DATA_SECTION(D_001B1220_next2) = {
#include "data_inc/D_001B1220_next2.inc"
};

f32 g_cam_pivot_lerp_factor DATA_SECTION(D_001B1234) = {
#include "data_inc/D_001B1234.inc"
};

u32 D_001B1234_next[] DATA_SECTION(D_001B1234_next) = {
#include "data_inc/D_001B1234_next.inc"
};

s32 g_dust_puff_param_a DATA_SECTION(D_001B193C) = {
#include "data_inc/D_001B193C.inc"
};

s32 g_dust_puff_param_b DATA_SECTION(D_001B1940) = {
#include "data_inc/D_001B1940.inc"
};

f32 g_dust_puff_scale_a DATA_SECTION(D_001B197C) = {
#include "data_inc/D_001B197C.inc"
};

f32 g_dust_puff_scale_b DATA_SECTION(D_001B1980) = {
#include "data_inc/D_001B1980.inc"
};

s32 g_shard_color DATA_SECTION(D_001B1FC4) = {
#include "data_inc/D_001B1FC4.inc"
};

char ref_0027BD70_04[32] DATA_SECTION(ref_0027BD70_04) = {
#include "data_inc/ref_0027BD70_04.inc"
};

char ref_0027BD70_05[144] DATA_SECTION(ref_0027BD70_05) = {
#include "data_inc/ref_0027BD70_05.inc"
};

Words128 ref_0027EA28_01 DATA_SECTION(ref_0027EA28_01) = {
#include "data_inc/ref_0027EA28_01.inc"
};

u32 ref_0027EA28_01_next[] DATA_SECTION(ref_0027EA28_01_next) = {
#include "data_inc/ref_0027EA28_01_next.inc"
};

s32 ref_00286738_00 DATA_SECTION(ref_00286738_00) = {
#include "data_inc/ref_00286738_00.inc"
};

char ref_002934F8_00[] DATA_SECTION(ref_002934F8_00) = {
#include "data_inc/ref_002934F8_00.inc"
};

char ref_0029EFD0_05[128] DATA_SECTION(ref_0029EFD0_05) = {
#include "data_inc/ref_0029EFD0_05.inc"
};

s32 ref_002D2188_01 DATA_SECTION(ref_002D2188_01) = {
#include "data_inc/ref_002D2188_01.inc"
};

f32 ref_00300AA8_02[16] DATA_SECTION(ref_00300AA8_02) = {
#include "data_inc/ref_00300AA8_02.inc"
};

Words128 ref_00300AA8_06 DATA_SECTION(ref_00300AA8_06) = {
#include "data_inc/ref_00300AA8_06.inc"
};

f32 g_projectile_speed[] DATA_SECTION(D_001AEBF0) = {
#include "data_inc/D_001AEBF0.inc"
};

f32 ref_00304210_02 DATA_SECTION(ref_00304210_02) = {
#include "data_inc/ref_00304210_02.inc"
};

f32 ref_00304210_02_next DATA_SECTION(ref_00304210_02_next) = {
#include "data_inc/ref_00304210_02_next.inc"
};

f32 ref_00304210_02_next2[] DATA_SECTION(ref_00304210_02_next2) = {
#include "data_inc/ref_00304210_02_next2.inc"
};

u32 g_projectile_spawn_params[] DATA_SECTION(D_001AEC10) = {
#include "data_inc/D_001AEC10.inc"
};

f32 ref_00306680_01 DATA_SECTION(ref_00306680_01) = {
#include "data_inc/ref_00306680_01.inc"
};

f32 ref_00306680_02 DATA_SECTION(ref_00306680_02) = {
#include "data_inc/ref_00306680_02.inc"
};

f32 ref_00306680_03 DATA_SECTION(ref_00306680_03) = {
#include "data_inc/ref_00306680_03.inc"
};

f32 ref_00306680_04 DATA_SECTION(ref_00306680_04) = {
#include "data_inc/ref_00306680_04.inc"
};

f32 ref_00306680_05 DATA_SECTION(ref_00306680_05) = {
#include "data_inc/ref_00306680_05.inc"
};

f32 ref_00306680_06 DATA_SECTION(ref_00306680_06) = {
#include "data_inc/ref_00306680_06.inc"
};

f32 ref_00306680_07 DATA_SECTION(ref_00306680_07) = {
#include "data_inc/ref_00306680_07.inc"
};

ScreenPoint ref_00338AD8_00 DATA_SECTION(ref_00338AD8_00) = {
#include "data_inc/ref_00338AD8_00.inc"
};

ScreenPoint ref_00338AD8_01 DATA_SECTION(ref_00338AD8_01) = {
#include "data_inc/ref_00338AD8_01.inc"
};

TextOffset ref_00338AD8_02[] DATA_SECTION(ref_00338AD8_02) = {
#include "data_inc/ref_00338AD8_02.inc"
};

MenuLabelOffset ref_003472B8_00 DATA_SECTION(ref_003472B8_00) = {
#include "data_inc/ref_003472B8_00.inc"
};

MenuIntegerPair ref_00347468_00[1] DATA_SECTION(ref_00347468_00) = {
#include "data_inc/ref_00347468_00.inc"
};

f32 ref_00347468_01 DATA_SECTION(ref_00347468_01) = {
#include "data_inc/ref_00347468_01.inc"
};

f32 ref_00347468_02 DATA_SECTION(ref_00347468_02) = {
#include "data_inc/ref_00347468_02.inc"
};

f32 ref_00347468_03 DATA_SECTION(ref_00347468_03) = {
#include "data_inc/ref_00347468_03.inc"
};

f32 ref_00347468_04 DATA_SECTION(ref_00347468_04) = {
#include "data_inc/ref_00347468_04.inc"
};

f32 ref_00347468_05 DATA_SECTION(ref_00347468_05) = {
#include "data_inc/ref_00347468_05.inc"
};

f32 ref_00347468_06 DATA_SECTION(ref_00347468_06) = {
#include "data_inc/ref_00347468_06.inc"
};

f32 ref_00347468_07 DATA_SECTION(ref_00347468_07) = {
#include "data_inc/ref_00347468_07.inc"
};

f32 ref_00347468_08 DATA_SECTION(ref_00347468_08) = {
#include "data_inc/ref_00347468_08.inc"
};

f32 ref_00347468_09 DATA_SECTION(ref_00347468_09) = {
#include "data_inc/ref_00347468_09.inc"
};

s32 ref_003478F0_00 DATA_SECTION(ref_003478F0_00) = {
#include "data_inc/ref_003478F0_00.inc"
};

s32 ref_003478F0_01 DATA_SECTION(ref_003478F0_01) = {
#include "data_inc/ref_003478F0_01.inc"
};

f32 D_gp_F73C DATA_SECTION(D_gp_F73C) = {
#include "data_inc/D_gp_F73C.inc"
};

f32 D_gp_F740[] DATA_SECTION(D_gp_F740) = {
#include "data_inc/D_gp_F740.inc"
};

s32 D_gp_F744 DATA_SECTION(D_gp_F744) = {
#include "data_inc/D_gp_F744.inc"
};

u32 D_gp_F748[] DATA_SECTION(D_gp_F748) = {
#include "data_inc/D_gp_F748.inc"
};

s32 ref_003478F0_02 DATA_SECTION(ref_003478F0_02) = {
#include "data_inc/ref_003478F0_02.inc"
};

s32 ref_003478F0_03 DATA_SECTION(ref_003478F0_03) = {
#include "data_inc/ref_003478F0_03.inc"
};

f32 ref_003478F0_06 DATA_SECTION(ref_003478F0_06) = {
#include "data_inc/ref_003478F0_06.inc"
};

f32 ref_003478F0_07 DATA_SECTION(ref_003478F0_07) = {
#include "data_inc/ref_003478F0_07.inc"
};

MenuIntegerPair ref_003478F0_08[1] DATA_SECTION(ref_003478F0_08) = {
#include "data_inc/ref_003478F0_08.inc"
};

MenuIntegerPair ref_003478F0_09[1] DATA_SECTION(ref_003478F0_09) = {
#include "data_inc/ref_003478F0_09.inc"
};

MenuFloatPair ref_003478F0_10[1] DATA_SECTION(ref_003478F0_10) = {
#include "data_inc/ref_003478F0_10.inc"
};

MenuFloatPair ref_003478F0_11[1] DATA_SECTION(ref_003478F0_11) = {
#include "data_inc/ref_003478F0_11.inc"
};

char ref_003486A8_05[8] DATA_SECTION(ref_003486A8_05) = {
#include "data_inc/ref_003486A8_05.inc"
};

char ref_003486A8_06[16] DATA_SECTION(ref_003486A8_06) = {
#include "data_inc/ref_003486A8_06.inc"
};

char ref_003486A8_07[8] DATA_SECTION(ref_003486A8_07) = {
#include "data_inc/ref_003486A8_07.inc"
};

f32 g_001B1B24 DATA_SECTION(g_001B1B24) = {
#include "data_inc/g_001B1B24.inc"
};
