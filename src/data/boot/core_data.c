/* The boot executable: objects of its core_data section, by address (tools/data_in_c.py). */
#include "data.h"

s32 g_multibyte_max_len DATA_SECTION(D_00133B80) = {
#include "data_inc/D_00133B80.inc"
};

u32 D_00133B80_next[] DATA_SECTION(D_00133B80_next) = {
#include "data_inc/D_00133B80_next.inc"
};

void *g_libc_state_record DATA_SECTION(D_00133E74) = {
#include "data_inc/D_00133E74.inc"
};

s32 g_sbrk_errno DATA_SECTION(D_00133E78) = 0;

f32 D_00133E78_next DATA_SECTION(D_00133E78_next) = {
#include "data_inc/D_00133E78_next.inc"
};

u32 g_jis_state_table[] DATA_SECTION(D_00133E80) = {
#include "data_inc/D_00133E80.inc"
};

u32 g_jis_action_table[] DATA_SECTION(D_00134030) = {
#include "data_inc/D_00134030.inc"
};

s32 g_malloc_lock_owner DATA_SECTION(D_001341E0) = {
#include "data_inc/D_001341E0.inc"
};

s32 g_malloc_lock_depth DATA_SECTION(D_001341E4) = 0;

u32 g_malloc_arena[258] DATA_SECTION(D_001341E8) = {
#include "data_inc/D_001341E8.inc"
};

u64 g_malloc_trim_threshold DATA_SECTION(D_001345F0) = {
#include "data_inc/D_001345F0.inc"
};

u64 g_malloc_top_pad DATA_SECTION(D_001345F8) = 0;

u32 g_malloc_sbrk_base[2] DATA_SECTION(D_00134600) = {
#include "data_inc/D_00134600.inc"
};

u32 max_sbrked_mem[] DATA_SECTION(max_sbrked_mem) = {
#include "data_inc/max_sbrked_mem.inc"
};

u32 max_total_mem[] DATA_SECTION(max_total_mem) = {
#include "data_inc/max_total_mem.inc"
};

u32 g_malloc_sbrked_mem[10] DATA_SECTION(D_00134618) = {0};

char g_str_digit_chars[40] DATA_SECTION(D_00134640) = {
#include "data_inc/D_00134640.inc"
};

s32 g_stdout_buffer_len DATA_SECTION(D_00134668) = 0;

char *g_stdout_buffer_cursor DATA_SECTION(D_0013466C) = {
#include "data_inc/D_0013466C.inc"
};

s32 g_stderr_buffer_len DATA_SECTION(D_00134670) = 0;

char *g_stderr_buffer_cursor DATA_SECTION(D_00134674) = {
#include "data_inc/D_00134674.inc"
};

char D_00134674_next[] DATA_SECTION(D_00134674_next) = {
#include "data_inc/D_00134674_next.inc"
};

f32 g_iop_loadfile_reference DATA_SECTION(D_00134684) = {
#include "data_inc/D_00134684.inc"
};

s32 g_libc_flag DATA_SECTION(D_00134688) = 0;

s32 D_00134688_next DATA_SECTION(D_00134688_next) = {
#include "data_inc/D_00134688_next.inc"
};

s32 top_thread_id DATA_SECTION(D_00134690) = 0;

s32 deci2_buffered_byte_count DATA_SECTION(D_00134694) = 0;

void *g_printf_putc_callback DATA_SECTION(D_00134698) = {
#include "data_inc/D_00134698.inc"
};

s32 sif_cmd_init_done DATA_SECTION(D_0013469C) = 0;

s32 g_sif_cmd_state DATA_SECTION(D_001346A0) = 0;

f32 D_001346A0_next DATA_SECTION(D_001346A0_next) = {
#include "data_inc/D_001346A0_next.inc"
};

s32 fio_async_semas[32] DATA_SECTION(D_001346A8) = {
#include "data_inc/D_001346A8.inc"
};

u32 sif_file_completion_bank_index[1] DATA_SECTION(D_00134728) = {0};

s32 FsResetState DATA_SECTION(D_0013472C) = 0;

s32 fs_double_buffered[1] DATA_SECTION(D_00134730) = {0};

s32 fio_wait_sema DATA_SECTION(D_00134734) = {
#include "data_inc/D_00134734.inc"
};

s32 fio_iob_sema DATA_SECTION(D_00134738) = {
#include "data_inc/D_00134738.inc"
};

s32 fio_async_table_sema DATA_SECTION(D_0013473C) = {
#include "data_inc/D_0013473C.inc"
};

s32 server_version_record_address DATA_SECTION(D_00134740) = {
#include "data_inc/D_00134740.inc"
};

s32 g_iop_remote_cmd_state DATA_SECTION(D_00134744) = {
#include "data_inc/D_00134744.inc"
};

s32 g_iop_loadfile_state DATA_SECTION(D_00134748) = {
#include "data_inc/D_00134748.inc"
};

char *g_iop_loadfile_magic DATA_SECTION(D_0013474C) = {
#include "data_inc/D_0013474C.inc"
};

char tlb_init_syscall_payload[888] DATA_SECTION(D_00134750) = {
#include "data_inc/D_00134750.inc"
};

s32 saved_syscall_3_handler DATA_SECTION(D_00134AC8) = 0;

s32 tlb_syscall_registration_pairs[180] DATA_SECTION(D_00134AD0) = {
#include "data_inc/D_00134AD0.inc"
};

s32 initsys_kernel_scan_address DATA_SECTION(D_00134DA0) = 0;

s32 syscall_table_address_init_bindings[4] DATA_SECTION(D_00134DA8) = {
#include "data_inc/D_00134DA8.inc"
};

s32 g_malloc_lock_sema DATA_SECTION(D_00134DB8) = 0;

s32 SecondSemaphore DATA_SECTION(D_00134DBC) = 0;

char exec_ps2_patch_data[1960] DATA_SECTION(D_00134DC0) = {
#include "data_inc/D_00134DC0.inc"
};

s32 exec_ps2_syscall_patch_pairs[8] DATA_SECTION(D_00135568) = {
#include "data_inc/D_00135568.inc"
};

char alarm_kernel_patch_payload[1856] DATA_SECTION(D_00135588) = {
#include "data_inc/D_00135588.inc"
};

char alarm_call_trampoline_payload[40] DATA_SECTION(D_00135CC8) = {
#include "data_inc/D_00135CC8.inc"
};

s32 alarm_syscall_patch_pairs[17] DATA_SECTION(D_00135CF0) = {
#include "data_inc/D_00135CF0.inc"
};

s32 g_terminate_handler DATA_SECTION(D_00135D34) = {
#include "data_inc/D_00135D34.inc"
};

u32 g_eh_context_getter[] DATA_SECTION(D_00135D38) = {
#include "data_inc/D_00135D38.inc"
};

s32 cd_debug DATA_SECTION(D_00136390) = 0;

s32 cd_callback_thread_id DATA_SECTION(D_00136394) = 0;

s32 D_00136398 DATA_SECTION(D_00136398) = 0;

s32 cd_ncmd_keep_cmd DATA_SECTION(D_0013639C) = 0;

s32 cd_callback_sema DATA_SECTION(D_001363A0) = {
#include "data_inc/D_001363A0.inc"
};

s32 g_cd_callback_saved DATA_SECTION(D_001363A4) = 0;

s32 cd_ncmd_sema DATA_SECTION(D_001363A8) = {
#include "data_inc/D_001363A8.inc"
};

s32 cd_scmd_sema DATA_SECTION(D_001363AC) = {
#include "data_inc/D_001363AC.inc"
};

s32 cd_read_pending DATA_SECTION(D_001363B0) = 0;

s32 cd_read_mode_flags DATA_SECTION(D_001363B4) = 0;

s32 cd_ncmd_rpc_bound DATA_SECTION(D_001363B8) = {
#include "data_inc/D_001363B8.inc"
};

s32 cd_poweroff_installed DATA_SECTION(D_001363BC) = {
#include "data_inc/D_001363BC.inc"
};

s32 D_001363C0 DATA_SECTION(D_001363C0) = {
#include "data_inc/D_001363C0.inc"
};

s32 cd_disk_ready_rpc_bound DATA_SECTION(D_001363C4) = {
#include "data_inc/D_001363C4.inc"
};

s32 D_001363C8 DATA_SECTION(D_001363C8) = {
#include "data_inc/D_001363C8.inc"
};

s32 D_001363CC DATA_SECTION(D_001363CC) = {
#include "data_inc/D_001363CC.inc"
};

s32 D_001363D0 DATA_SECTION(D_001363D0) = 0;

s32 cd_callback_num DATA_SECTION(D_001363D4) = 0;

u32 native_cd_last_command_state[] DATA_SECTION(D_001363D8) = {
#include "data_inc/D_001363D8.inc"
};

s32 cd_ncmd_recv_buffer DATA_SECTION(D_00136400) = 0;

u32 D_00136400_next[] DATA_SECTION(D_00136400_next) = {
#include "data_inc/D_00136400_next.inc"
};

char native_cd_read_request[4096] DATA_SECTION(D_00136480) = {0};

char native_cd_read_completion_buffer[192] DATA_SECTION(D_00137480) = {0};

s32 native_cd_read_response DATA_SECTION(D_00137540) = 0;

char cd_ncmd_client[48] DATA_SECTION(D_00137550) = {0};

s32 cd_scmd_result DATA_SECTION(D_00137580) = 0;

u32 D_00137580_next[] DATA_SECTION(D_00137580_next) = {
#include "data_inc/D_00137580_next.inc"
};

s32 cd_media_mode_request DATA_SECTION(D_001379C0) = 0;

u32 D_001379C0_next[] DATA_SECTION(D_001379C0_next) = {
#include "data_inc/D_001379C0_next.inc"
};

char cd_scmd_client[56] DATA_SECTION(D_00137DC8) = {
#include "data_inc/D_00137DC8.inc"
};

u8 g_gfx_data_block DATA_SECTION(D_00137E00) = {
#include "data_inc/D_00137E00.inc"
};

u8 D_00137E00_next DATA_SECTION(D_00137E00_next) = {
#include "data_inc/D_00137E00_next.inc"
};

s16 D_00137E00_next2 DATA_SECTION(D_00137E00_next2) = {
#include "data_inc/D_00137E00_next2.inc"
};

s32 D_00137E00_next3 DATA_SECTION(D_00137E00_next3) = {
#include "data_inc/D_00137E00_next3.inc"
};

Words128 g_zero_quad DATA_SECTION(D_00137E10) = {
#include "data_inc/D_00137E10.inc"
};

char D_00137E10_next[] DATA_SECTION(D_00137E10_next) = {
#include "data_inc/D_00137E10_next.inc"
};

s32 DmaChannels[14] DATA_SECTION(D_00137E30) = {
#include "data_inc/D_00137E30.inc"
};

s32 g_mc_result_code DATA_SECTION(D_00137E68) = 0;

s32 g_mc_sema DATA_SECTION(D_00137E6C) = {
#include "data_inc/D_00137E6C.inc"
};

char D_00137E6C_next[] DATA_SECTION(D_00137E6C_next) = {
#include "data_inc/D_00137E6C_next.inc"
};

s32 pad2_initialized DATA_SECTION(D_00137E80) = 0;

s32 pad2_last_dma_counters[18] DATA_SECTION(D_00137E88) = {
#include "data_inc/D_00137E88.inc"
};

u32 g_mpeg_mc_y_func_table[] DATA_SECTION(D_00137ED0) = {
#include "data_inc/D_00137ED0.inc"
};

u32 g_mpeg_mc_c_func_table[] DATA_SECTION(D_00137EF0) = {
#include "data_inc/D_00137EF0.inc"
};

s32 IpuCommandTable[10] DATA_SECTION(D_00137F10) = {
#include "data_inc/D_00137F10.inc"
};

u32 display_values_by_picture_flags[16] DATA_SECTION(D_00137F38) = {
#include "data_inc/D_00137F38.inc"
};

u32 mpeg_stream_type_keys[] DATA_SECTION(D_00137F78) = {
#include "data_inc/D_00137F78.inc"
};

char default_intra_quantiser_matrix[64] DATA_SECTION(D_00138040) = {
#include "data_inc/D_00138040.inc"
};

char default_non_intra_quantiser_matrix[80] DATA_SECTION(D_00138080) = {
#include "data_inc/D_00138080.inc"
};

Words128 ipu_default_quantization_matrices[5] DATA_SECTION(D_001380D0) = {
#include "data_inc/D_001380D0.inc"
};

Words128 ipu_default_vq_table[3] DATA_SECTION(D_00138120) = {
#include "data_inc/D_00138120.inc"
};

s16 t10k_time_zone DATA_SECTION(D_00138150) = {
#include "data_inc/D_00138150.inc"
};

u8 g_console_region DATA_SECTION(D_00138152) = 0;

s16 D_00138152_next DATA_SECTION(D_00138152_next) = {
#include "data_inc/D_00138152_next.inc"
};

s16 t10k_summer_time_setting DATA_SECTION(D_00138156) = {
#include "data_inc/D_00138156.inc"
};

s8 RomNameStateData[40] DATA_SECTION(D_00138158) = {
#include "data_inc/D_00138158.inc"
};

PadStateRecord g_pad_state DATA_SECTION(D_00138180) = {0};

u32 D_00138180_next[] DATA_SECTION(D_00138180_next) = {
#include "data_inc/D_00138180_next.inc"
};

s32 g_pad_state_held DATA_SECTION(D_00138320) = 0;

s32 g_pad_state_pressed DATA_SECTION(D_00138324) = 0;

s32 g_pad_state_held_unmasked DATA_SECTION(D_00138340) = 0;

s32 g_pad_state_pressed_unmasked DATA_SECTION(D_00138344) = 0;

u32 g_debug_overlay_pad_buttons[] DATA_SECTION(ref_0027BD70_02) = {
#include "data_inc/ref_0027BD70_02.inc"
};

PlayerControl g_pad_device_state DATA_SECTION(D_00138500) = {0};

u32 D_00138500_next[] DATA_SECTION(D_00138500_next) = {
#include "data_inc/D_00138500_next.inc"
};

char g_gfx_clear_packet_a[320] DATA_SECTION(D_00138850) = {
#include "data_inc/D_00138850.inc"
};

char g_gfx_clear_packet_b[320] DATA_SECTION(D_00138990) = {
#include "data_inc/D_00138990.inc"
};

char g_gfx_clear_packet_c[752] DATA_SECTION(D_00138AD0) = {
#include "data_inc/D_00138AD0.inc"
};

char g_gfx_clear_packet_d[752] DATA_SECTION(D_00138DC0) = {
#include "data_inc/D_00138DC0.inc"
};

char g_gfx_shadow_packet[112] DATA_SECTION(D_001390B0) = {
#include "data_inc/D_001390B0.inc"
};

GsDrawEnvRegs g_gs_draw_env_regs DATA_SECTION(D_00139120) = {
#include "data_inc/D_00139120.inc"
};

u32 D_00139120_next[] DATA_SECTION(D_00139120_next) = {
#include "data_inc/D_00139120_next.inc"
};

char g_gfx_clear_color_packet[304] DATA_SECTION(D_001391D0) = {
#include "data_inc/D_001391D0.inc"
};

char g_gfx_sky_gouraud_packet[16] DATA_SECTION(D_00139300) = {
#include "data_inc/D_00139300.inc"
};

u64 g_gs_zbuf_reg DATA_SECTION(D_00139310) = {
#include "data_inc/D_00139310.inc"
};

u32 D_00139310_next[] DATA_SECTION(D_00139310_next) = {
#include "data_inc/D_00139310_next.inc"
};

char g_gfx_sky_textured_packet[16] DATA_SECTION(D_00139370) = {
#include "data_inc/D_00139370.inc"
};

u64 g_gs_zbuf_reg_masked DATA_SECTION(D_00139380) = {
#include "data_inc/D_00139380.inc"
};

u32 D_00139380_next[] DATA_SECTION(D_00139380_next) = {
#include "data_inc/D_00139380_next.inc"
};

Words128 g_memcard_state DATA_SECTION(D_001393E0) = {0};

u32 D_001393E0_next[] DATA_SECTION(D_001393E0_next) = {
#include "data_inc/D_001393E0_next.inc"
};

s32 g_save_card_result[8] DATA_SECTION(D_001393F0) = {
#include "data_inc/D_001393F0.inc"
};

LoaderSelection g_item_slot_to_record DATA_SECTION(D_00139568) = {
#include "data_inc/D_00139568.inc"
};

u8 D_00139568_next DATA_SECTION(D_00139568_next) = {
#include "data_inc/D_00139568_next.inc"
};

s32 D_00139568_next2 DATA_SECTION(D_00139568_next2) = {
#include "data_inc/D_00139568_next2.inc"
};

u16 D_00139568_next3[] DATA_SECTION(D_00139568_next3) = {
#include "data_inc/D_00139568_next3.inc"
};

s16 g_tesla_claw_weapon_index DATA_SECTION(D_0013957A) = {
#include "data_inc/D_0013957A.inc"
};

s32 D_0013957A_next DATA_SECTION(D_0013957A_next) = {
#include "data_inc/D_0013957A_next.inc"
};

u16 D_0013957A_next2[] DATA_SECTION(D_0013957A_next2) = {
#include "data_inc/D_0013957A_next2.inc"
};

u8 g_throw_weapon_index DATA_SECTION(D_0013958A) = {
#include "data_inc/D_0013958A.inc"
};

u8 D_0013958A_next DATA_SECTION(D_0013958A_next) = {
#include "data_inc/D_0013958A_next.inc"
};

u8 g_dynamo_weapon_index DATA_SECTION(D_0013958C) = {
#include "data_inc/D_0013958C.inc"
};

u8 D_0013958C_next DATA_SECTION(D_0013958C_next) = {
#include "data_inc/D_0013958C_next.inc"
};

s16 D_0013958C_next2 DATA_SECTION(D_0013958C_next2) = {
#include "data_inc/D_0013958C_next2.inc"
};

char D_0013958C_next3[] DATA_SECTION(D_0013958C_next3) = {
#include "data_inc/D_0013958C_next3.inc"
};

OwnerFlagView g_game_flag_table DATA_SECTION(D_001395B8) = {0};

u8 D_001395B8_next[] DATA_SECTION(D_001395B8_next) = {
#include "data_inc/D_001395B8_next.inc"
};

u8 g_menu_status_bytes DATA_SECTION(D_001395C1) = {
#include "data_inc/D_001395C1.inc"
};

u8 D_001395C1_next[] DATA_SECTION(D_001395C1_next) = {
#include "data_inc/D_001395C1_next.inc"
};

u8 g_menu_status_flag DATA_SECTION(D_001395D5) = {
#include "data_inc/D_001395D5.inc"
};

u8 D_001395D5_next[] DATA_SECTION(D_001395D5_next) = {
#include "data_inc/D_001395D5_next.inc"
};

u8 g_glow_marker_flag DATA_SECTION(D_001395E3) = 0;

u8 D_001395E3_next[] DATA_SECTION(D_001395E3_next) = {
#include "data_inc/D_001395E3_next.inc"
};

u8 g_special_items_flag DATA_SECTION(D_001395E9) = 0;

u32 D_001395E9_next[] DATA_SECTION(D_001395E9_next) = {
#include "data_inc/D_001395E9_next.inc"
};

u8 g_spent_platinum_bolts DATA_SECTION(D_00139648) = 0;

u32 D_00139648_next[] DATA_SECTION(D_00139648_next) = {
#include "data_inc/D_00139648_next.inc"
};

s32 g_item_ammo_counts[56] DATA_SECTION(D_00139688) = {0};

u32 g_scene_played_bits[5] DATA_SECTION(D_00139768) = {0};

s32 g_progress_flags_a DATA_SECTION(D_0013977C) = 0;

s32 g_progress_flags_b DATA_SECTION(D_00139780) = 0;

s32 g_progress_flags_c DATA_SECTION(D_00139788) = 0;

u32 D_00139788_next[] DATA_SECTION(D_00139788_next) = {
#include "data_inc/D_00139788_next.inc"
};

s32 g_subtitle_pending_word DATA_SECTION(D_001397C4) = 0;

u32 D_001397C4_next[] DATA_SECTION(D_001397C4_next) = {
#include "data_inc/D_001397C4_next.inc"
};

s8 g_status_bit_words[48] DATA_SECTION(D_001397E0) = {0};

s32 g_progress_flags_d DATA_SECTION(D_00139810) = 0;

s32 g_pad_button_mask DATA_SECTION(D_00139814) = 0;

u32 D_00139814_next[] DATA_SECTION(D_00139814_next) = {
#include "data_inc/D_00139814_next.inc"
};

s32 g_weapon_experience[16] DATA_SECTION(D_00139868) = {0};

s32 g_sheepinator_experience DATA_SECTION(D_001398A8) = 0;

u32 D_001398A8_next[] DATA_SECTION(D_001398A8_next) = {
#include "data_inc/D_001398A8_next.inc"
};

s32 g_visited_level_order[28] DATA_SECTION(D_00139948) = {0};

s32 g_map_fill_max_counts[28] DATA_SECTION(D_001399B8) = {0};

f32 g_map_marker_table[3] DATA_SECTION(D_00139A28) = {0};

s32 g_map_id_flags DATA_SECTION(D_00139A34) = {
#include "data_inc/D_00139A34.inc"
};

u32 D_00139A34_next[] DATA_SECTION(D_00139A34_next) = {
#include "data_inc/D_00139A34_next.inc"
};
