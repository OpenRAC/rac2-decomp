/* The boot executable: objects of its data section, by address (tools/data_in_c.py). */
#include "data.h"

char g_loader_buffer[640] DATA_SECTION(D_00238C80) = {
#include "data_inc/D_00238C80.inc"
};

char g_tex_upload_scratch[] DATA_SECTION(D_00238F00) = {
#include "data_inc/D_00238F00.inc"
};

QuadEntry g_quad_entry_table[7] DATA_SECTION(D_00239B10) = {
#include "data_inc/D_00239B10.inc"
};

Words128 g_weapon_table[] DATA_SECTION(D_00239BA0) = {
#include "data_inc/D_00239BA0.inc"
};

MappingEntry g_vendor_items_by_level[18] DATA_SECTION(D_002403C0) = {
#include "data_inc/D_002403C0.inc"
};

char g_effect_record_table_2[84520] DATA_SECTION(D_00240450) = {
#include "data_inc/D_00240450.inc"
};

SubtitleStateRecord g_subtitle_state DATA_SECTION(D_00254E78) = {
#include "data_inc/D_00254E78.inc"
};

u32 D_00254E78_next[] DATA_SECTION(D_00254E78_next) = {
#include "data_inc/D_00254E78_next.inc"
};

s32 g_block_load_object_word DATA_SECTION(D_00254EA4) = 0;

u32 D_00254EA4_next[] DATA_SECTION(D_00254EA4_next) = {
#include "data_inc/D_00254EA4_next.inc"
};

s16 g_text_pair_table[170][2] DATA_SECTION(D_00254EC8) = {
#include "data_inc/D_00254EC8.inc"
};

WeaponMenuSlot g_weapon_menu_slots_2[16] DATA_SECTION(D_00255170) = {
#include "data_inc/D_00255170.inc"
};

HudSlot g_hud_elements[13] DATA_SECTION(D_00255330) = {
#include "data_inc/D_00255330.inc"
};

SkyShellHeights g_sky_shell_heights_2[10] DATA_SECTION(D_00255B40) = {
#include "data_inc/D_00255B40.inc"
};

SkyShellHeights g_sky_shell_scaled_heights[10] DATA_SECTION(D_00255BB8) = {
#include "data_inc/D_00255BB8.inc"
};

UiMapEndpoints g_map_endpoint_table[21] DATA_SECTION(D_00255C30) = {
#include "data_inc/D_00255C30.inc"
};

UiMapCoefficients g_map_coefficient_table_2[21] DATA_SECTION(D_00255ED0) = {
#include "data_inc/D_00255ED0.inc"
};

u32 D_00255ED0_next[] DATA_SECTION(D_00255ED0_next) = {
#include "data_inc/D_00255ED0_next.inc"
};

s32 g_map_overlay_pairs[21][2] DATA_SECTION(D_00256028) = {
#include "data_inc/D_00256028.inc"
};

void *g_map_state_handlers[26] DATA_SECTION(D_002560D0) = {
#include "data_inc/D_002560D0.inc"
};

s32 g_save_record_layout_main[140] DATA_SECTION(D_00256138) = {
#include "data_inc/D_00256138.inc"
};

s32 g_save_record_layout_slot[44] DATA_SECTION(D_00256368) = {
#include "data_inc/D_00256368.inc"
};

char g_ship_weapon_menu_items[4458] DATA_SECTION(D_00256418) = {
#include "data_inc/D_00256418.inc"
};

void *g_level_mission_lists[28] DATA_SECTION(D_00258BA0) = {
#include "data_inc/D_00258BA0.inc"
};

void *g_map_marker_lists[28] DATA_SECTION(D_00258C10) = {
#include "data_inc/D_00258C10.inc"
};

BlastEffect g_blast_effect_a DATA_SECTION(D_00258C80) = {
#include "data_inc/D_00258C80.inc"
};

f32 D_00258C80_next DATA_SECTION(D_00258C80_next) = {
#include "data_inc/D_00258C80_next.inc"
};

u32 D_00258C80_next2[] DATA_SECTION(D_00258C80_next2) = {
#include "data_inc/D_00258C80_next2.inc"
};

BlastEffect g_blast_effect_b DATA_SECTION(D_00258CD0) = {
#include "data_inc/D_00258CD0.inc"
};

f32 D_00258CD0_next DATA_SECTION(D_00258CD0_next) = {
#include "data_inc/D_00258CD0_next.inc"
};

u32 D_00258CD0_next2[] DATA_SECTION(D_00258CD0_next2) = {
#include "data_inc/D_00258CD0_next2.inc"
};

s32 g_menu_text_id_table[94] DATA_SECTION(D_00258D70) = {
#include "data_inc/D_00258D70.inc"
};

u32 D_00258D70_next[] DATA_SECTION(D_00258D70_next) = {
#include "data_inc/D_00258D70_next.inc"
};

MenuPage g_page_level_select_one DATA_SECTION(D_00258EE8) = {
#include "data_inc/D_00258EE8.inc"
};

s32 D_00258EE8_next DATA_SECTION(D_00258EE8_next) = {
#include "data_inc/D_00258EE8_next.inc"
};

u32 D_00258EE8_next2[] DATA_SECTION(D_00258EE8_next2) = {
#include "data_inc/D_00258EE8_next2.inc"
};

MenuPage g_page_level_select DATA_SECTION(D_00259018) = {
#include "data_inc/D_00259018.inc"
};

s32 D_00259018_next DATA_SECTION(D_00259018_next) = {
#include "data_inc/D_00259018_next.inc"
};

u32 D_00259018_next2[] DATA_SECTION(D_00259018_next2) = {
#include "data_inc/D_00259018_next2.inc"
};

MenuDescriptor g_menu_widget_a DATA_SECTION(D_00259148) = {
#include "data_inc/D_00259148.inc"
};

u32 D_00259148_next[] DATA_SECTION(D_00259148_next) = {
#include "data_inc/D_00259148_next.inc"
};

MenuDescriptor g_menu_widget_b DATA_SECTION(D_00259198) = {
#include "data_inc/D_00259198.inc"
};

u32 D_00259198_next[] DATA_SECTION(D_00259198_next) = {
#include "data_inc/D_00259198_next.inc"
};

MenuDescriptor g_menu_widget_c DATA_SECTION(D_002591E8) = {
#include "data_inc/D_002591E8.inc"
};

u32 D_002591E8_next[] DATA_SECTION(D_002591E8_next) = {
#include "data_inc/D_002591E8_next.inc"
};

MenuDescriptor g_menu_widget_d DATA_SECTION(D_00259238) = {
#include "data_inc/D_00259238.inc"
};

u32 D_00259238_next[] DATA_SECTION(D_00259238_next) = {
#include "data_inc/D_00259238_next.inc"
};

MenuDescriptor g_menu_widget_e DATA_SECTION(D_00259288) = {
#include "data_inc/D_00259288.inc"
};

u32 D_00259288_next[] DATA_SECTION(D_00259288_next) = {
#include "data_inc/D_00259288_next.inc"
};

MenuDescriptor g_menu_widget_f DATA_SECTION(D_002592D8) = {
#include "data_inc/D_002592D8.inc"
};

u32 D_002592D8_next[] DATA_SECTION(D_002592D8_next) = {
#include "data_inc/D_002592D8_next.inc"
};

s32 g_page_start[76] DATA_SECTION(D_00259328) = {
#include "data_inc/D_00259328.inc"
};

s32 g_page_title[304] DATA_SECTION(D_00259458) = {
#include "data_inc/D_00259458.inc"
};

char g_pause_link_first[400] DATA_SECTION(D_00259918) = {
#include "data_inc/D_00259918.inc"
};

char g_pause_link_second[80] DATA_SECTION(D_00259AA8) = {
#include "data_inc/D_00259AA8.inc"
};

char g_pause_link_third[80] DATA_SECTION(D_00259AF8) = {
#include "data_inc/D_00259AF8.inc"
};

char g_page_gadgets[252] DATA_SECTION(D_00259B48) = {
#include "data_inc/D_00259B48.inc"
};

void *g_menu_flag_target DATA_SECTION(D_00259C44) = {
#include "data_inc/D_00259C44.inc"
};

u32 D_00259C44_next[] DATA_SECTION(D_00259C44_next) = {
#include "data_inc/D_00259C44_next.inc"
};

MenuCursorObject g_menu_cursor_object DATA_SECTION(D_00259C78) = {
#include "data_inc/D_00259C78.inc"
};

SelectionEntry g_gadgets_page_items[37] DATA_SECTION(D_00259CE0) = {
#include "data_inc/D_00259CE0.inc"
};

s32 g_menu_flag_target_list DATA_SECTION(D_00259E54) = {
#include "data_inc/D_00259E54.inc"
};

u32 D_00259E54_next[] DATA_SECTION(D_00259E54_next) = {
#include "data_inc/D_00259E54_next.inc"
};

MenuFields g_menu_cursor_fields DATA_SECTION(D_00259E70) = {
#include "data_inc/D_00259E70.inc"
};

u32 D_00259E70_next[] DATA_SECTION(D_00259E70_next) = {
#include "data_inc/D_00259E70_next.inc"
};

u32 g_pause_panel[] DATA_SECTION(D_00259EE0) = {
#include "data_inc/D_00259EE0.inc"
};

u32 g_pause_panel_special[] DATA_SECTION(D_00269EE0) = {
#include "data_inc/D_00269EE0.inc"
};

MenuGridEntry g_weapons_page_items[25] DATA_SECTION(D_00259F58) = {
#include "data_inc/D_00259F58.inc"
};

char g_page_quick_select[312] DATA_SECTION(D_0025A058) = {
#include "data_inc/D_0025A058.inc"
};

s32 g_page_map[194] DATA_SECTION(D_0025A190) = {
#include "data_inc/D_0025A190.inc"
};

char g_page_map_missions[392] DATA_SECTION(D_0025A498) = {
#include "data_inc/D_0025A498.inc"
};

s32 g_level_page_entry_value[48] DATA_SECTION(D_0025A620) = {
#include "data_inc/D_0025A620.inc"
};

PagePreview g_page_preview DATA_SECTION(D_0025A6E0) = {
#include "data_inc/D_0025A6E0.inc"
};

u32 D_0025A6E0_next[] DATA_SECTION(D_0025A6E0_next) = {
#include "data_inc/D_0025A6E0_next.inc"
};

s32 g_page_empty[176] DATA_SECTION(D_0025A738) = {
#include "data_inc/D_0025A738.inc"
};

ListEntry g_stream_list_entries_2[38] DATA_SECTION(D_0025A9F8) = {
#include "data_inc/D_0025A9F8.inc"
};

MenuCounter g_menu_counter_2 DATA_SECTION(D_0025ABC0) = {
#include "data_inc/D_0025ABC0.inc"
};

u32 D_0025ABC0_next[] DATA_SECTION(D_0025ABC0_next) = {
#include "data_inc/D_0025ABC0_next.inc"
};

MenuSelection g_menu_selection DATA_SECTION(D_0025AC28) = {
#include "data_inc/D_0025AC28.inc"
};

u32 D_0025AC28_next[] DATA_SECTION(D_0025AC28_next) = {
#include "data_inc/D_0025AC28_next.inc"
};

MenuSlot g_menu_slot_list[176] DATA_SECTION(D_0025ADB0) = {
#include "data_inc/D_0025ADB0.inc"
};

u32 D_0025ADB0_next[] DATA_SECTION(D_0025ADB0_next) = {
#include "data_inc/D_0025ADB0_next.inc"
};

s32 g_pause_state_word DATA_SECTION(D_0025B5F8) = 0;

u32 D_0025B5F8_next[] DATA_SECTION(D_0025B5F8_next) = {
#include "data_inc/D_0025B5F8_next.inc"
};

s8 g_menu_choice_number_source[192] DATA_SECTION(D_0025B9C0) = {
#include "data_inc/D_0025B9C0.inc"
};

s32 g_menu_choice_counter DATA_SECTION(D_0025BA80) = 0;

char g_page_options[] DATA_SECTION(D_0025BA90) = {
#include "data_inc/D_0025BA90.inc"
};

s32 g_skill_menu_flag_targets DATA_SECTION(D_0025C024) = {
#include "data_inc/D_0025C024.inc"
};

u32 D_0025C024_next[] DATA_SECTION(D_0025C024_next) = {
#include "data_inc/D_0025C024_next.inc"
};

s32 g_skill_menu_text_slot DATA_SECTION(D_0025C094) = {
#include "data_inc/D_0025C094.inc"
};

u32 D_0025C094_next[] DATA_SECTION(D_0025C094_next) = {
#include "data_inc/D_0025C094_next.inc"
};

MenuFields g_skill_menu_fields DATA_SECTION(D_0025C0B8) = {
#include "data_inc/D_0025C0B8.inc"
};

u32 D_0025C0B8_next[] DATA_SECTION(D_0025C0B8_next) = {
#include "data_inc/D_0025C0B8_next.inc"
};

void *g_extras_page_flag_targets[16] DATA_SECTION(D_0025C210) = {
#include "data_inc/D_0025C210.inc"
};

MenuFields g_extras_page_fields DATA_SECTION(D_0025C250) = {
#include "data_inc/D_0025C250.inc"
};

u32 D_0025C250_next[] DATA_SECTION(D_0025C250_next) = {
#include "data_inc/D_0025C250_next.inc"
};

s32 g_page_cinematics[60] DATA_SECTION(D_0025C2B8) = {
#include "data_inc/D_0025C2B8.inc"
};

void *g_movie_menu_flag_targets[16] DATA_SECTION(D_0025C3A8) = {
#include "data_inc/D_0025C3A8.inc"
};

MenuFields g_movie_menu_fields DATA_SECTION(D_0025C3E8) = {
#include "data_inc/D_0025C3E8.inc"
};

char g_page_short_cuts[240] DATA_SECTION(D_0025C450) = {
#include "data_inc/D_0025C450.inc"
};

void *g_eight_entry_flag_targets[16] DATA_SECTION(D_0025C540) = {
#include "data_inc/D_0025C540.inc"
};

MenuFields g_eight_entry_menu_fields DATA_SECTION(D_0025C580) = {
#include "data_inc/D_0025C580.inc"
};

u32 D_0025C580_next[] DATA_SECTION(D_0025C580_next) = {
#include "data_inc/D_0025C580_next.inc"
};

char g_page_random_stuff[240] DATA_SECTION(D_0025C5E8) = {
#include "data_inc/D_0025C5E8.inc"
};

void *g_extras_list_flag_targets[16] DATA_SECTION(D_0025C6D8) = {
#include "data_inc/D_0025C6D8.inc"
};

MenuFields g_extras_list_fields DATA_SECTION(D_0025C718) = {
#include "data_inc/D_0025C718.inc"
};

s32 g_page_clanks_day[89] DATA_SECTION(D_0025C780) = {
#include "data_inc/D_0025C780.inc"
};

s32 g_page_viewer_long_item DATA_SECTION(D_0025C8E4) = {
#include "data_inc/D_0025C8E4.inc"
};

u32 D_0025C8E4_next[] DATA_SECTION(D_0025C8E4_next) = {
#include "data_inc/D_0025C8E4_next.inc"
};

s32 g_page_viewer_long_index[4] DATA_SECTION(D_0025C960) = {0};

s32 g_page_paintings[76] DATA_SECTION(D_0025C970) = {
#include "data_inc/D_0025C970.inc"
};

u32 g_page_viewer_panel[] DATA_SECTION(D_0025CAA0) = {
#include "data_inc/D_0025CAA0.inc"
};

s32 g_menu_scroll_timer DATA_SECTION(D_0025CADC) = 0;

u32 D_0025CADC_next[] DATA_SECTION(D_0025CADC_next) = {
#include "data_inc/D_0025CADC_next.inc"
};

s32 g_page_viewer_short_index[4] DATA_SECTION(D_0025CB50) = {0};

s32 g_page_endorsements[98] DATA_SECTION(D_0025CB60) = {
#include "data_inc/D_0025CB60.inc"
};

s32 g_scroll_list_index_copy[4] DATA_SECTION(D_0025CCE8) = {0};

char g_page_first_person[1000] DATA_SECTION(D_0025CCF8) = {
#include "data_inc/D_0025CCF8.inc"
};

char g_preview_extra_value_first[424] DATA_SECTION(D_0025D0E0) = {
#include "data_inc/D_0025D0E0.inc"
};

char g_preview_extra_value_second[496] DATA_SECTION(D_0025D288) = {
#include "data_inc/D_0025D288.inc"
};

PreviewDisplay g_preview_display DATA_SECTION(D_0025D478) = {
#include "data_inc/D_0025D478.inc"
};

u32 D_0025D478_next[] DATA_SECTION(D_0025D478_next) = {
#include "data_inc/D_0025D478_next.inc"
};

char g_page_save[304] DATA_SECTION(D_0025DA38) = {
#include "data_inc/D_0025DA38.inc"
};

char g_page_load[1352] DATA_SECTION(D_0025DB68) = {
#include "data_inc/D_0025DB68.inc"
};

s32 g_menu_selection_input_state DATA_SECTION(D_0025E0B0) = 0;

u32 D_0025E0B0_next[] DATA_SECTION(D_0025E0B0_next) = {
#include "data_inc/D_0025E0B0_next.inc"
};

char *g_menu_highlight_base DATA_SECTION(D_0025E284) = {
#include "data_inc/D_0025E284.inc"
};

u32 D_0025E284_next[] DATA_SECTION(D_0025E284_next) = {
#include "data_inc/D_0025E284_next.inc"
};

MenuHighlightState g_menu_highlight_state DATA_SECTION(D_0025E2B8) = {
#include "data_inc/D_0025E2B8.inc"
};

u32 D_0025E2B8_next[] DATA_SECTION(D_0025E2B8_next) = {
#include "data_inc/D_0025E2B8_next.inc"
};

char g_help_pending_entries[316] DATA_SECTION(D_0025E328) = {
#include "data_inc/D_0025E328.inc"
};

s32 g_menu_highlight_timer DATA_SECTION(D_0025E464) = 0;

u32 D_0025E464_next[] DATA_SECTION(D_0025E464_next) = {
#include "data_inc/D_0025E464_next.inc"
};

s32 g_page_planets[126] DATA_SECTION(D_0025E488) = {
#include "data_inc/D_0025E488.inc"
};

char g_page_planet_missions[496] DATA_SECTION(D_0025E680) = {
#include "data_inc/D_0025E680.inc"
};

SaveScreens g_page_save_question DATA_SECTION(D_0025E870) = {
#include "data_inc/D_0025E870.inc"
};

UnlockMenu g_unlock_entry_slots DATA_SECTION(D_0025EBD0) = {
#include "data_inc/D_0025EBD0.inc"
};

CheatListEntry g_cheat_list[115] DATA_SECTION(D_0025FC90) = {
#include "data_inc/D_0025FC90.inc"
};

s32 in_level_movie_lists[522] DATA_SECTION(D_00260590) = {
#include "data_inc/D_00260590.inc"
};

char g_page_title_load[304] DATA_SECTION(D_00260DB8) = {
#include "data_inc/D_00260DB8.inc"
};

char g_page_title_save[544] DATA_SECTION(D_00260EE8) = {
#include "data_inc/D_00260EE8.inc"
};

SaveScreen_2 g_page_title_save_question DATA_SECTION(D_00261108) = {
#include "data_inc/D_00261108.inc"
};

s32 g_page_save_at_end[96] DATA_SECTION(D_00261238) = {
#include "data_inc/D_00261238.inc"
};

SaveScreen_2 g_page_save_at_end_question DATA_SECTION(D_002613B8) = {
#include "data_inc/D_002613B8.inc"
};

s32 g_pause_widget_data[22] DATA_SECTION(D_002614E8) = {
#include "data_inc/D_002614E8.inc"
};

char g_title_rows[80] DATA_SECTION(D_00261540) = {
#include "data_inc/D_00261540.inc"
};

char g_title_options_rows[104] DATA_SECTION(D_00261590) = {
#include "data_inc/D_00261590.inc"
};

char g_help_rows[160] DATA_SECTION(D_002615F8) = {
#include "data_inc/D_002615F8.inc"
};

char g_options_rows[] DATA_SECTION(D_00261698) = {
#include "data_inc/D_00261698.inc"
};

Menu g_special_rows DATA_SECTION(D_00261750) = {
#include "data_inc/D_00261750.inc"
};

u32 D_00261750_next[] DATA_SECTION(D_00261750_next) = {
#include "data_inc/D_00261750_next.inc"
};

s16 g_movie_entries[33][3] DATA_SECTION(D_00261858) = {
#include "data_inc/D_00261858.inc"
};

s32 g_effect_slot_flags[30] DATA_SECTION(D_00261920) = {
#include "data_inc/D_00261920.inc"
};

s32 g_dialog_style_table[28] DATA_SECTION(D_00261998) = {
#include "data_inc/D_00261998.inc"
};

u8 g_dialog_menu_text_a[176] DATA_SECTION(D_00261A08) = {
#include "data_inc/D_00261A08.inc"
};

u8 g_dialog_menu_text_b[192] DATA_SECTION(D_00261AB8) = {
#include "data_inc/D_00261AB8.inc"
};

u8 g_dialog_menu_text_c[144] DATA_SECTION(D_00261B78) = {
#include "data_inc/D_00261B78.inc"
};

u8 g_unlock_code_table[] DATA_SECTION(D_00261C08) = {
#include "data_inc/D_00261C08.inc"
};

char g_shadow_packet_records[192] DATA_SECTION(D_00261D10) = {
#include "data_inc/D_00261D10.inc"
};

f32 g_overlay_scale_table[28] DATA_SECTION(D_00261EC0) = {
#include "data_inc/D_00261EC0.inc"
};

char g_transition_vec_table[80] DATA_SECTION(D_00261F30) = {
#include "data_inc/D_00261F30.inc"
};

char g_scene_skip_table[192] DATA_SECTION(D_00261FE0) = {
#include "data_inc/D_00261FE0.inc"
};

f32 g_env_object_points[43][4] DATA_SECTION(D_002620A0) = {
#include "data_inc/D_002620A0.inc"
};

s16 g_env_object_quads[38][8] DATA_SECTION(D_00262350) = {
#include "data_inc/D_00262350.inc"
};

f32 g_env_object_normals[43][4] DATA_SECTION(D_002625B0) = {
#include "data_inc/D_002625B0.inc"
};

char g_backdrop_quad_data[32] DATA_SECTION(D_002628D0) = {
#include "data_inc/D_002628D0.inc"
};

char g_backdrop_quad_base[80] DATA_SECTION(D_002628F0) = {
#include "data_inc/D_002628F0.inc"
};

u32 g_ship_items[] DATA_SECTION(D_00262940) = {
#include "data_inc/D_00262940.inc"
};

s8 g_ship_items_owned[] DATA_SECTION(D_00262958) = {
#include "data_inc/D_00262958.inc"
};

SourceEntry g_menu_source_entries[] DATA_SECTION(D_00262BE0) = {
#include "data_inc/D_00262BE0.inc"
};

s32 g_packet_buffer_ref_table[26] DATA_SECTION(D_00262D70) = {
#include "data_inc/D_00262D70.inc"
};

s32 g_packet_buffer_value_table[26] DATA_SECTION(D_00262DD8) = {
#include "data_inc/D_00262DD8.inc"
};

s32 g_vendor_price_table[72][5] DATA_SECTION(D_00262E40) = {
#include "data_inc/D_00262E40.inc"
};

Vec4 g_projection_view_vectors[3] DATA_SECTION(D_002633E0) = {0};

u32 D_002633E0_next[] DATA_SECTION(D_002633E0_next) = {
#include "data_inc/D_002633E0_next.inc"
};

FogPacket g_fog_packet DATA_SECTION(D_00263440) = {
#include "data_inc/D_00263440.inc"
};

u32 g_projection_matrix[] DATA_SECTION(D_002634F0) = {
#include "data_inc/D_002634F0.inc"
};

FogRegs2P g_fog_regs_a DATA_SECTION(D_00263640) = {
#include "data_inc/D_00263640.inc"
};

u32 D_00263640_next[] DATA_SECTION(D_00263640_next) = {
#include "data_inc/D_00263640_next.inc"
};

FogRegs2P g_fog_regs_b DATA_SECTION(D_00263690) = {
#include "data_inc/D_00263690.inc"
};

Vec4 g_projection_view_vectors_alt[2] DATA_SECTION(D_002636D0) = {0};

u32 D_002636D0_next[] DATA_SECTION(D_002636D0_next) = {
#include "data_inc/D_002636D0_next.inc"
};

u8 g_font_glyphs_small[928] DATA_SECTION(D_00263B50) = {
#include "data_inc/D_00263B50.inc"
};

u32 D_00263B50_next[] DATA_SECTION(D_00263B50_next) = {
#include "data_inc/D_00263B50_next.inc"
};

FontGlyph g_font_glyphs_medium[232] DATA_SECTION(D_00263EF0) = {
#include "data_inc/D_00263EF0.inc"
};

u8 g_font_glyphs_large[928] DATA_SECTION(D_00264290) = {
#include "data_inc/D_00264290.inc"
};

s16 g_monsterpedia_entries[64][12] DATA_SECTION(D_00264630) = {
#include "data_inc/D_00264630.inc"
};

u32 D_00264630_next[] DATA_SECTION(D_00264630_next) = {
#include "data_inc/D_00264630_next.inc"
};

f32 g_fog_multiplier_a DATA_SECTION(D_00264DB0) = 0;

f32 D_00264DB0_next DATA_SECTION(D_00264DB0_next) = {
#include "data_inc/D_00264DB0_next.inc"
};

u32 D_00264DB0_next2[] DATA_SECTION(D_00264DB0_next2) = {
#include "data_inc/D_00264DB0_next2.inc"
};

LookupTableEntry g_lookup_key_table[] DATA_SECTION(D_00264F70) = {
#include "data_inc/D_00264F70.inc"
};

f32 g_fog_multiplier_b DATA_SECTION(D_002650B0) = 0;

f32 D_002650B0_next DATA_SECTION(D_002650B0_next) = {
#include "data_inc/D_002650B0_next.inc"
};

u32 D_002650B0_next2[] DATA_SECTION(D_002650B0_next2) = {
#include "data_inc/D_002650B0_next2.inc"
};

MapSpot g_map_spot_table[21] DATA_SECTION(D_00265140) = {
#include "data_inc/D_00265140.inc"
};

s8 g_tab_screen_values[96] DATA_SECTION(D_00265290) = {
#include "data_inc/D_00265290.inc"
};

char g_tab_screen_records[] DATA_SECTION(D_002652F0) = {
#include "data_inc/D_002652F0.inc"
};

f32 g_beam_vectors[196][4] DATA_SECTION(D_00265360) = {
#include "data_inc/D_00265360.inc"
};

EffectUV g_beam_uvs[196] DATA_SECTION(D_00265FA0) = {
#include "data_inc/D_00265FA0.inc"
};

s32 g_beam_colors[196] DATA_SECTION(D_002665C0) = {
#include "data_inc/D_002665C0.inc"
};

char g_nanotech_ball_vertices[4640] DATA_SECTION(D_002668D0) = {
#include "data_inc/D_002668D0.inc"
};

char g_nanotech_ball_uvs[2336] DATA_SECTION(D_00267AF0) = {
#include "data_inc/D_00267AF0.inc"
};

char g_nanotech_ball_scales[1536] DATA_SECTION(D_00268410) = {
#include "data_inc/D_00268410.inc"
};

char g_nanotech_ball_indices[256] DATA_SECTION(D_00268A10) = {
#include "data_inc/D_00268A10.inc"
};

char g_nanotech_env_corners_a[256] DATA_SECTION(D_00268B10) = {
#include "data_inc/D_00268B10.inc"
};

char g_nanotech_env_corners_b[] DATA_SECTION(D_00268C10) = {
#include "data_inc/D_00268C10.inc"
};

char g_pause_page_options[252] DATA_SECTION(D_00269B48) = {
#include "data_inc/D_00269B48.inc"
};

char g_pause_page_third[312] DATA_SECTION(D_0026A058) = {
#include "data_inc/D_0026A058.inc"
};

f32 g_distortion_ring_vertices[96][4] DATA_SECTION(D_0026A0A0) = {
#include "data_inc/D_0026A0A0.inc"
};

s16 g_distortion_ring_faces[54][4][2] DATA_SECTION(D_0026A6A0) = {
#include "data_inc/D_0026A6A0.inc"
};

f32 g_distortion_quad_vertices[129][4] DATA_SECTION(D_0026AA00) = {
#include "data_inc/D_0026AA00.inc"
};

QuadFace g_distortion_quad_faces[129] DATA_SECTION(D_0026B210) = {
#include "data_inc/D_0026B210.inc"
};

f32 g_shockwave_ring_vertices[96][4] DATA_SECTION(D_0026BA20) = {
#include "data_inc/D_0026BA20.inc"
};

s16 g_shockwave_ring_faces[48][4][2] DATA_SECTION(D_0026C020) = {
#include "data_inc/D_0026C020.inc"
};

s16 **g_item_reward_tables[116] DATA_SECTION(D_0026C320) = {
#include "data_inc/D_0026C320.inc"
};

s8 g_cam_mode_table[32] DATA_SECTION(D_0026C550) = {
#include "data_inc/D_0026C550.inc"
};

void *g_progress_condition_jumps[] DATA_SECTION(D_0026CA90) = {
#include "data_inc/D_0026CA90.inc"
};

char D_0026CB30_prev[] DATA_SECTION(D_0026CB30_prev) = {
#include "data_inc/D_0026CB30_prev.inc"
};

u32 func_0028D1E8_rodata_next[] DATA_SECTION(func_0028D1E8_rodata_next) = {
#include "data_inc/func_0028D1E8_rodata_next.inc"
};

u32 func_00273B70_rodata_next[] DATA_SECTION(func_00273B70_rodata_next) = {
#include "data_inc/func_00273B70_rodata_next.inc"
};

SoundIndexTable g_snd_indexed_table DATA_SECTION(D_0026CB30) = {
#include "data_inc/D_0026CB30.inc"
};

void *g_mode_leave_jump_table[12] DATA_SECTION(D_0026CBB0) = {
#include "data_inc/D_0026CBB0.inc"
};

void *g_mode_enter_jump_table[12] DATA_SECTION(D_0026CBE0) = {
#include "data_inc/D_0026CBE0.inc"
};

void *g_menu_action_jump_table[8] DATA_SECTION(D_0026CCC0) = {
#include "data_inc/D_0026CCC0.inc"
};

void *g_menu_command_jump_table[8] DATA_SECTION(D_0026CCE0) = {
#include "data_inc/D_0026CCE0.inc"
};

s32 g_eight_entry_jump_table[8] DATA_SECTION(D_0026CD20) = {
#include "data_inc/D_0026CD20.inc"
};

void *g_menu_request_jump_table[16] DATA_SECTION(D_0026CD60) = {
#include "data_inc/D_0026CD60.inc"
};

u32 func_0029BCC8_rodata_next[] DATA_SECTION(func_0029BCC8_rodata_next) = {
#include "data_inc/func_0029BCC8_rodata_next.inc"
};

TextEntry g_skill_text_entries[30] DATA_SECTION(D_0026CF18) = {
#include "data_inc/D_0026CF18.inc"
};

PreviewChoice g_preview_choices[12] DATA_SECTION(D_0026CFD0) = {
#include "data_inc/D_0026CFD0.inc"
};

void *g_shop_message_state_labels[8] DATA_SECTION(D_0026DBE0) = {
#include "data_inc/D_0026DBE0.inc"
};

u32 func_002EDA10_rodata_next[] DATA_SECTION(func_002EDA10_rodata_next) = {
#include "data_inc/func_002EDA10_rodata_next.inc"
};

char func_002FB1A0_rodata_next[] DATA_SECTION(func_002FB1A0_rodata_next) = {
#include "data_inc/func_002FB1A0_rodata_next.inc"
};

u32 func_00306A40_rodata_next[] DATA_SECTION(func_00306A40_rodata_next) = {
#include "data_inc/func_00306A40_rodata_next.inc"
};

u32 func_00314FD0_rodata_next[] DATA_SECTION(func_00314FD0_rodata_next) = {
#include "data_inc/func_00314FD0_rodata_next.inc"
};

char g_str_reward_trigger_debug[80] DATA_SECTION(D_0026E6A0) = {
#include "data_inc/D_0026E6A0.inc"
};

void *g_cam_offset_mode_targets[7] DATA_SECTION(D_0026E810) = {
#include "data_inc/D_0026E810.inc"
};

u8 g_minirocket_rumble_waves[128] DATA_SECTION(D_00294880) = {
#include "data_inc/D_00294880.inc"
};

char g_museum_exhibit_models[112] DATA_SECTION(D_00295BF0) = {
#include "data_inc/D_00295BF0.inc"
};

s32 g_pickup_notice_ids[20] DATA_SECTION(D_0029CAE0) = {
#include "data_inc/D_0029CAE0.inc"
};

u8 g_megarocket_rumble_waves[] DATA_SECTION(D_0029FCC8) = {
#include "data_inc/D_0029FCC8.inc"
};

s32 g_bolt_amount_by_level[28] DATA_SECTION(D_002A0D50) = {
#include "data_inc/D_002A0D50.inc"
};

f32 g_water_texture_coords[96] DATA_SECTION(D_002A7A40) = {
#include "data_inc/D_002A7A40.inc"
};

f32 g_water_base_texture_coords[92] DATA_SECTION(D_002A7BC0) = {
#include "data_inc/D_002A7BC0.inc"
};

u32 D_002A7BC0_next[] DATA_SECTION(D_002A7BC0_next) = {
#include "data_inc/D_002A7BC0_next.inc"
};

s32 g_water_scroll_flags[68] DATA_SECTION(D_002A7D90) = {
#include "data_inc/D_002A7D90.inc"
};

char func_0032D758_rodata_next[] DATA_SECTION(func_0032D758_rodata_next) = {
#include "data_inc/func_0032D758_rodata_next.inc"
};
