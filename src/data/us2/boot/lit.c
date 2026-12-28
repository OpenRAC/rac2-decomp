/* The boot executable: objects of its lit section, by address (tools/data_in_c.py). */
#include "data.h"

s32 g_level_event_state DATA_SECTION(D_US2_001A9050) = 0;

s16 g_map_window_size_c DATA_SECTION(D_US2_001A95F8) = {
#include "data_inc/D_US2_001A95F8.inc"
};

s16 g_map_window_size_d DATA_SECTION(D_US2_001A95FC) = {
#include "data_inc/D_US2_001A95FC.inc"
};

s16 g_map_window_size_a DATA_SECTION(D_US2_001A9600) = {
#include "data_inc/D_US2_001A9600.inc"
};

s16 g_map_window_size_b DATA_SECTION(D_US2_001A9604) = {
#include "data_inc/D_US2_001A9604.inc"
};

s32 g_screen_line_table_a[4] DATA_SECTION(D_US2_001A9768) = {
#include "data_inc/D_US2_001A9768.inc"
};

s32 g_screen_line_table_b[4] DATA_SECTION(D_US2_001A9778) = {
#include "data_inc/D_US2_001A9778.inc"
};

s32 g_screen_line_color_a DATA_SECTION(D_US2_001A9788) = {
#include "data_inc/D_US2_001A9788.inc"
};

s32 g_screen_line_color_b DATA_SECTION(D_US2_001A978C) = {
#include "data_inc/D_US2_001A978C.inc"
};

u8 g_pulse_alpha DATA_SECTION(D_US2_001A9790) = {
#include "data_inc/D_US2_001A9790.inc"
};

u8 g_pulse_step_up DATA_SECTION(D_US2_001A9794) = {
#include "data_inc/D_US2_001A9794.inc"
};

u8 g_pulse_step_down DATA_SECTION(D_US2_001A9798) = {
#include "data_inc/D_US2_001A9798.inc"
};

s32 g_pulse_rising DATA_SECTION(D_US2_001A979C) = 0;

s32 g_screen_line_spread DATA_SECTION(D_US2_001A97A0) = {
#include "data_inc/D_US2_001A97A0.inc"
};

s32 g_screen_line_offset DATA_SECTION(D_US2_001A97A4) = {
#include "data_inc/D_US2_001A97A4.inc"
};

char D_US2_001A97A4_next[] DATA_SECTION(D_US2_001A97A4_next) = {
#include "data_inc/D_US2_001A97A4_next.inc"
};

char g_str_object_label_a[6] DATA_SECTION(D_US2_001AA850) = {
#include "data_inc/D_US2_001AA850.inc"
};

char g_str_object_label_b[40] DATA_SECTION(D_US2_001AA890) = {
#include "data_inc/D_US2_001AA890.inc"
};

s32 g_last_window_value DATA_SECTION(D_US2_001AB9D0) = {
#include "data_inc/D_US2_001AB9D0.inc"
};

s32 g_centered_text_x DATA_SECTION(D_US2_001AB9D8) = {
#include "data_inc/D_US2_001AB9D8.inc"
};

s32 g_centered_text_y DATA_SECTION(D_US2_001AB9DC) = {
#include "data_inc/D_US2_001AB9DC.inc"
};

s32 g_right_text_x DATA_SECTION(D_US2_001AB9E0) = {
#include "data_inc/D_US2_001AB9E0.inc"
};

s32 g_right_text_y DATA_SECTION(D_US2_001AB9E4) = {
#include "data_inc/D_US2_001AB9E4.inc"
};

s32 g_right_text_alt_x DATA_SECTION(D_US2_001ABA28) = {
#include "data_inc/D_US2_001ABA28.inc"
};

s32 g_right_text_alt_y DATA_SECTION(D_US2_001ABA2C) = {
#include "data_inc/D_US2_001ABA2C.inc"
};

s32 g_screen_mode_values[2] DATA_SECTION(D_US2_001ABAF0) = {0};

u32 D_US2_001ABAF0_next[] DATA_SECTION(D_US2_001ABAF0_next) = {
#include "data_inc/D_US2_001ABAF0_next.inc"
};

s32 g_data_header_offset DATA_SECTION(D_US2_001ABB38) = 0;

s32 g_initial_field_value DATA_SECTION(D_US2_001ABB3C) = 0;

s32 g_score_x_offset_2 DATA_SECTION(D_US2_001ABC9C) = {
#include "data_inc/D_US2_001ABC9C.inc"
};

s32 g_score_comma_offset_x DATA_SECTION(D_US2_001ABCA0) = {
#include "data_inc/D_US2_001ABCA0.inc"
};

s32 g_score_comma_offset_y DATA_SECTION(D_US2_001ABCA4) = {
#include "data_inc/D_US2_001ABCA4.inc"
};

s32 g_score_plain_offset_x DATA_SECTION(D_US2_001ABCA8) = 0;

s32 g_score_plain_offset_y DATA_SECTION(D_US2_001ABCAC) = {
#include "data_inc/D_US2_001ABCAC.inc"
};

f32 g_score_digit_spacing_2 DATA_SECTION(D_US2_001ABCB0) = {
#include "data_inc/D_US2_001ABCB0.inc"
};

char g_str_score_comma_format_2[8] DATA_SECTION(D_US2_001ABCB8) = {
#include "data_inc/D_US2_001ABCB8.inc"
};

char g_str_score_plain_format_2[8] DATA_SECTION(D_US2_001ABCC0) = {
#include "data_inc/D_US2_001ABCC0.inc"
};

s32 g_child_param_pair_a[2] DATA_SECTION(D_US2_001ADE60) = {
#include "data_inc/D_US2_001ADE60.inc"
};

u32 D_US2_001ADE60_next[] DATA_SECTION(D_US2_001ADE60_next) = {
#include "data_inc/D_US2_001ADE60_next.inc"
};

s32 g_child_param_pair_b[2] DATA_SECTION(D_US2_001ADE70) = {
#include "data_inc/D_US2_001ADE70.inc"
};

u32 D_US2_001ADE70_next[] DATA_SECTION(D_US2_001ADE70_next) = {
#include "data_inc/D_US2_001ADE70_next.inc"
};

s32 g_child_param_pair_c[2] DATA_SECTION(D_US2_001ADE80) = {
#include "data_inc/D_US2_001ADE80.inc"
};

u32 D_US2_001ADE80_next[] DATA_SECTION(D_US2_001ADE80_next) = {
#include "data_inc/D_US2_001ADE80_next.inc"
};

s32 g_child_param_pair_d[2] DATA_SECTION(D_US2_001ADE90) = {
#include "data_inc/D_US2_001ADE90.inc"
};

u32 D_US2_001ADE90_next[] DATA_SECTION(D_US2_001ADE90_next) = {
#include "data_inc/D_US2_001ADE90_next.inc"
};

f32 g_object_offset_x_a_2 DATA_SECTION(D_US2_001AE298) = {
#include "data_inc/D_US2_001AE298.inc"
};

f32 g_object_offset_y_a_2 DATA_SECTION(D_US2_001AE29C) = {
#include "data_inc/D_US2_001AE29C.inc"
};

f32 g_object_offset_x_b_2 DATA_SECTION(D_US2_001AE2A0) = {
#include "data_inc/D_US2_001AE2A0.inc"
};

f32 g_object_offset_y_b_2 DATA_SECTION(D_US2_001AE2A4) = {
#include "data_inc/D_US2_001AE2A4.inc"
};

f32 g_object_offset_x_c_2 DATA_SECTION(D_US2_001AE2A8) = {
#include "data_inc/D_US2_001AE2A8.inc"
};

f32 g_object_offset_y_c_2 DATA_SECTION(D_US2_001AE2AC) = {
#include "data_inc/D_US2_001AE2AC.inc"
};

f32 g_object_offset_x_d_2 DATA_SECTION(D_US2_001AE2B0) = {
#include "data_inc/D_US2_001AE2B0.inc"
};

f32 g_object_offset_y_d_2 DATA_SECTION(D_US2_001AE2B4) = {
#include "data_inc/D_US2_001AE2B4.inc"
};

s32 g_child_offset_x DATA_SECTION(D_US2_001AE2E8) = {
#include "data_inc/D_US2_001AE2E8.inc"
};

s32 g_child_offset_y DATA_SECTION(D_US2_001AE2EC) = {
#include "data_inc/D_US2_001AE2EC.inc"
};

s32 g_object_desc_a_one DATA_SECTION(D_US2_001AE320) = {
#include "data_inc/D_US2_001AE320.inc"
};

s32 g_object_desc_a_two DATA_SECTION(D_US2_001AE324) = {
#include "data_inc/D_US2_001AE324.inc"
};

s32 g_object_desc_a_five DATA_SECTION(D_US2_001AE328) = {
#include "data_inc/D_US2_001AE328.inc"
};

f32 D_US2_001AE328_next DATA_SECTION(D_US2_001AE328_next) = {
#include "data_inc/D_US2_001AE328_next.inc"
};

s32 g_object_desc_a_six DATA_SECTION(D_US2_001AE330) = {
#include "data_inc/D_US2_001AE330.inc"
};

f32 D_US2_001AE330_next DATA_SECTION(D_US2_001AE330_next) = {
#include "data_inc/D_US2_001AE330_next.inc"
};

s32 g_object_desc_a_seven DATA_SECTION(D_US2_001AE338) = {
#include "data_inc/D_US2_001AE338.inc"
};

f32 D_US2_001AE338_next DATA_SECTION(D_US2_001AE338_next) = {
#include "data_inc/D_US2_001AE338_next.inc"
};

s32 g_object_desc_a_eight DATA_SECTION(D_US2_001AE340) = {
#include "data_inc/D_US2_001AE340.inc"
};

f32 D_US2_001AE340_next DATA_SECTION(D_US2_001AE340_next) = {
#include "data_inc/D_US2_001AE340_next.inc"
};

s32 g_object_desc_a_nine DATA_SECTION(D_US2_001AE348) = {
#include "data_inc/D_US2_001AE348.inc"
};

f32 D_US2_001AE348_next DATA_SECTION(D_US2_001AE348_next) = {
#include "data_inc/D_US2_001AE348_next.inc"
};

s32 g_object_desc_b_one DATA_SECTION(D_US2_001AE350) = {
#include "data_inc/D_US2_001AE350.inc"
};

s32 g_object_desc_b_two DATA_SECTION(D_US2_001AE354) = {
#include "data_inc/D_US2_001AE354.inc"
};

s32 g_object_desc_b_five DATA_SECTION(D_US2_001AE358) = {
#include "data_inc/D_US2_001AE358.inc"
};

f32 D_US2_001AE358_next DATA_SECTION(D_US2_001AE358_next) = {
#include "data_inc/D_US2_001AE358_next.inc"
};

s32 g_object_desc_b_six DATA_SECTION(D_US2_001AE360) = {
#include "data_inc/D_US2_001AE360.inc"
};

f32 D_US2_001AE360_next DATA_SECTION(D_US2_001AE360_next) = {
#include "data_inc/D_US2_001AE360_next.inc"
};

s32 g_object_desc_b_seven DATA_SECTION(D_US2_001AE368) = {
#include "data_inc/D_US2_001AE368.inc"
};

f32 D_US2_001AE368_next DATA_SECTION(D_US2_001AE368_next) = {
#include "data_inc/D_US2_001AE368_next.inc"
};

s32 g_object_desc_b_eight DATA_SECTION(D_US2_001AE370) = {
#include "data_inc/D_US2_001AE370.inc"
};

f32 D_US2_001AE370_next DATA_SECTION(D_US2_001AE370_next) = {
#include "data_inc/D_US2_001AE370_next.inc"
};

s32 g_object_desc_b_nine DATA_SECTION(D_US2_001AE378) = {
#include "data_inc/D_US2_001AE378.inc"
};

f32 D_US2_001AE378_next DATA_SECTION(D_US2_001AE378_next) = {
#include "data_inc/D_US2_001AE378_next.inc"
};

s32 ref_US2_002D3138_01 DATA_SECTION(ref_US2_002D3138_01) = {
#include "data_inc/ref_US2_002D3138_01.inc"
};

s32 ref_US2_00348628_00 DATA_SECTION(ref_US2_00348628_00) = {
#include "data_inc/ref_US2_00348628_00.inc"
};

s32 ref_US2_00348628_01 DATA_SECTION(ref_US2_00348628_01) = {
#include "data_inc/ref_US2_00348628_01.inc"
};

s32 ref_US2_00348628_02 DATA_SECTION(ref_US2_00348628_02) = {
#include "data_inc/ref_US2_00348628_02.inc"
};

s32 ref_US2_00348628_03 DATA_SECTION(ref_US2_00348628_03) = {
#include "data_inc/ref_US2_00348628_03.inc"
};

f32 ref_US2_00348628_06 DATA_SECTION(ref_US2_00348628_06) = {
#include "data_inc/ref_US2_00348628_06.inc"
};

f32 ref_US2_00348628_07 DATA_SECTION(ref_US2_00348628_07) = {
#include "data_inc/ref_US2_00348628_07.inc"
};

MenuIntegerPair ref_US2_00348628_08[1] DATA_SECTION(ref_US2_00348628_08) = {
#include "data_inc/ref_US2_00348628_08.inc"
};

MenuIntegerPair ref_US2_00348628_09[1] DATA_SECTION(ref_US2_00348628_09) = {
#include "data_inc/ref_US2_00348628_09.inc"
};

MenuFloatPair ref_US2_00348628_10[1] DATA_SECTION(ref_US2_00348628_10) = {
#include "data_inc/ref_US2_00348628_10.inc"
};

MenuFloatPair ref_US2_00348628_11[1] DATA_SECTION(ref_US2_00348628_11) = {
#include "data_inc/ref_US2_00348628_11.inc"
};
