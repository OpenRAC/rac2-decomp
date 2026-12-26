/* The boot executable: objects of its core_data section, by address (tools/data_in_c.py). */
#include "data.h"

s32 g_multibyte_max_len DATA_SECTION(D_00133B80) = {
#include "data_inc/D_00133B80.inc"
};

void *g_libc_state_record DATA_SECTION(D_00133E74) = {
#include "data_inc/D_00133E74.inc"
};

s32 g_sbrk_errno DATA_SECTION(D_00133E78) = 0;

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

s32 g_libc_flag DATA_SECTION(D_00134688) = 0;

s32 g_sif_cmd_state DATA_SECTION(D_001346A0) = 0;

s32 g_iop_remote_cmd_state DATA_SECTION(D_00134744) = {
#include "data_inc/D_00134744.inc"
};

s32 g_iop_loadfile_state DATA_SECTION(D_00134748) = {
#include "data_inc/D_00134748.inc"
};

char *g_iop_loadfile_magic DATA_SECTION(D_0013474C) = {
#include "data_inc/D_0013474C.inc"
};

s32 g_malloc_lock_sema DATA_SECTION(D_00134DB8) = 0;

s32 g_cd_callback_saved DATA_SECTION(D_001363A4) = 0;

u8 g_gfx_data_block DATA_SECTION(D_00137E00) = {
#include "data_inc/D_00137E00.inc"
};

Words128 g_zero_quad DATA_SECTION(D_00137E10) = {
#include "data_inc/D_00137E10.inc"
};

s32 g_mc_result_code DATA_SECTION(D_00137E68) = 0;

s32 g_mc_sema DATA_SECTION(D_00137E6C) = {
#include "data_inc/D_00137E6C.inc"
};

u8 g_console_region DATA_SECTION(D_00138152) = 0;

PadStateRecord g_pad_state DATA_SECTION(D_00138180) = {0};

s32 g_pad_state_held DATA_SECTION(D_00138320) = 0;

s32 g_pad_state_pressed DATA_SECTION(D_00138324) = 0;

s32 g_pad_state_held_unmasked DATA_SECTION(D_00138340) = 0;

s32 g_pad_state_pressed_unmasked DATA_SECTION(D_00138344) = 0;

PlayerControl g_pad_device_state DATA_SECTION(D_00138500) = {0};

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

char g_gfx_clear_color_packet[304] DATA_SECTION(D_001391D0) = {
#include "data_inc/D_001391D0.inc"
};

char g_gfx_sky_gouraud_packet[16] DATA_SECTION(D_00139300) = {
#include "data_inc/D_00139300.inc"
};

u64 g_gs_zbuf_reg DATA_SECTION(D_00139310) = {
#include "data_inc/D_00139310.inc"
};

char g_gfx_sky_textured_packet[16] DATA_SECTION(D_00139370) = {
#include "data_inc/D_00139370.inc"
};

u64 g_gs_zbuf_reg_masked DATA_SECTION(D_00139380) = {
#include "data_inc/D_00139380.inc"
};

Words128 g_memcard_state DATA_SECTION(D_001393E0) = {0};

s32 g_save_card_result[8] DATA_SECTION(D_001393F0) = {
#include "data_inc/D_001393F0.inc"
};

LoaderSelection g_item_slot_to_record DATA_SECTION(D_00139568) = {
#include "data_inc/D_00139568.inc"
};

u8 g_throw_weapon_index DATA_SECTION(D_0013958A) = {
#include "data_inc/D_0013958A.inc"
};

u8 g_dynamo_weapon_index DATA_SECTION(D_0013958C) = {
#include "data_inc/D_0013958C.inc"
};

OwnerFlagView g_game_flag_table DATA_SECTION(D_001395B8) = {0};

u8 g_glow_marker_flag DATA_SECTION(D_001395E3) = 0;

u8 g_special_items_flag DATA_SECTION(D_001395E9) = 0;

u8 g_save_baseline_count DATA_SECTION(D_00139648) = 0;

s32 g_item_ammo_counts[56] DATA_SECTION(D_00139688) = {0};

u32 D_00139768[5] DATA_SECTION(D_00139768) = {0};

s32 g_progress_flags_a DATA_SECTION(D_0013977C) = 0;

s32 g_progress_flags_b DATA_SECTION(D_00139780) = 0;

s32 g_progress_flags_c DATA_SECTION(D_00139788) = 0;

s32 g_subtitle_pending_word DATA_SECTION(D_001397C4) = 0;

s8 g_status_bit_words[48] DATA_SECTION(D_001397E0) = {0};

s32 g_progress_flags_d DATA_SECTION(D_00139810) = 0;

s32 g_pad_button_mask DATA_SECTION(D_00139814) = 0;

s32 g_help_entry_state[16] DATA_SECTION(D_00139868) = {0};

s32 g_help_unlock_word DATA_SECTION(D_001398A8) = 0;

s32 g_menu_entry_ids[28] DATA_SECTION(D_00139948) = {0};

s32 g_map_fill_max_counts[28] DATA_SECTION(D_001399B8) = {0};

f32 g_map_marker_table[3] DATA_SECTION(D_00139A28) = {0};

s32 r1_D_0012FCF8 DATA_SECTION(r1_D_0012FCF8) = 0;

s32 r1_D_0012FCFC DATA_SECTION(r1_D_0012FCFC) = 0;

void *r1_D_0012FD00 DATA_SECTION(r1_D_0012FD00) = {
#include "data_inc/r1_D_0012FD00.inc"
};

s32 r1_D_0012FD04 DATA_SECTION(r1_D_0012FD04) = 0;

s32 r1_D_0012FD10[32] DATA_SECTION(r1_D_0012FD10) = {
#include "data_inc/r1_D_0012FD10.inc"
};

u32 r1_D_0012FD90[1] DATA_SECTION(r1_D_0012FD90) = {0};

s32 r1_D_0012FD94 DATA_SECTION(r1_D_0012FD94) = 0;

s32 r1_D_0012FD98[1] DATA_SECTION(r1_D_0012FD98) = {0};

s32 r1_D_0012FD9C DATA_SECTION(r1_D_0012FD9C) = {
#include "data_inc/r1_D_0012FD9C.inc"
};

s32 r1_D_0012FDA0 DATA_SECTION(r1_D_0012FDA0) = {
#include "data_inc/r1_D_0012FDA0.inc"
};

s32 r1_D_0012FDA4 DATA_SECTION(r1_D_0012FDA4) = {
#include "data_inc/r1_D_0012FDA4.inc"
};

s32 r1_D_0012FDA8 DATA_SECTION(r1_D_0012FDA8) = {
#include "data_inc/r1_D_0012FDA8.inc"
};

char r1_D_0012FDB8[888] DATA_SECTION(r1_D_0012FDB8) = {
#include "data_inc/r1_D_0012FDB8.inc"
};

s32 r1_D_00130130 DATA_SECTION(r1_D_00130130) = 0;

s32 r1_D_00130138[180] DATA_SECTION(r1_D_00130138) = {
#include "data_inc/r1_D_00130138.inc"
};

s32 r1_D_00130408 DATA_SECTION(r1_D_00130408) = 0;

s32 r1_D_00130410[4] DATA_SECTION(r1_D_00130410) = {
#include "data_inc/r1_D_00130410.inc"
};

s32 r1_D_00130424 DATA_SECTION(r1_D_00130424) = 0;

char r1_D_00130428[1960] DATA_SECTION(r1_D_00130428) = {
#include "data_inc/r1_D_00130428.inc"
};

s32 r1_D_00130BD0[8] DATA_SECTION(r1_D_00130BD0) = {
#include "data_inc/r1_D_00130BD0.inc"
};

char r1_D_00130BF0[1856] DATA_SECTION(r1_D_00130BF0) = {
#include "data_inc/r1_D_00130BF0.inc"
};

char r1_D_00131330[40] DATA_SECTION(r1_D_00131330) = {
#include "data_inc/r1_D_00131330.inc"
};

s32 r1_D_00131358[17] DATA_SECTION(r1_D_00131358) = {
#include "data_inc/r1_D_00131358.inc"
};

s32 r1_D_001313D0 DATA_SECTION(r1_D_001313D0) = 0;

s32 r1_D_001313D4 DATA_SECTION(r1_D_001313D4) = 0;

s32 r1_D_001313DC DATA_SECTION(r1_D_001313DC) = 0;

s32 r1_D_001313E0 DATA_SECTION(r1_D_001313E0) = {
#include "data_inc/r1_D_001313E0.inc"
};

s32 r1_D_001313E8 DATA_SECTION(r1_D_001313E8) = {
#include "data_inc/r1_D_001313E8.inc"
};

s32 r1_D_001313EC DATA_SECTION(r1_D_001313EC) = {
#include "data_inc/r1_D_001313EC.inc"
};

s32 r1_D_001313F0 DATA_SECTION(r1_D_001313F0) = 0;

s32 r1_D_001313F4 DATA_SECTION(r1_D_001313F4) = 0;

s32 r1_D_001313F8 DATA_SECTION(r1_D_001313F8) = {
#include "data_inc/r1_D_001313F8.inc"
};

s32 r1_D_001313FC DATA_SECTION(r1_D_001313FC) = {
#include "data_inc/r1_D_001313FC.inc"
};

s32 r1_D_00131414 DATA_SECTION(r1_D_00131414) = 0;

s32 r1_D_00131440 DATA_SECTION(r1_D_00131440) = 0;

char r1_D_001314C0[4096] DATA_SECTION(r1_D_001314C0) = {0};

char r1_D_001324C0[192] DATA_SECTION(r1_D_001324C0) = {0};

s32 r1_D_00132580 DATA_SECTION(r1_D_00132580) = 0;

char r1_D_00132590[48] DATA_SECTION(r1_D_00132590) = {0};

s32 r1_D_001325C0 DATA_SECTION(r1_D_001325C0) = 0;

s32 r1_D_00132A00 DATA_SECTION(r1_D_00132A00) = 0;

char r1_D_00132E08[56] DATA_SECTION(r1_D_00132E08) = {
#include "data_inc/r1_D_00132E08.inc"
};

s32 r1_D_00132E70[14] DATA_SECTION(r1_D_00132E70) = {
#include "data_inc/r1_D_00132E70.inc"
};

s32 r1_D_00132ED0 DATA_SECTION(r1_D_00132ED0) = 0;

s32 r1_D_00132ED8[18] DATA_SECTION(r1_D_00132ED8) = {
#include "data_inc/r1_D_00132ED8.inc"
};

s32 r1_D_00132F70[10] DATA_SECTION(r1_D_00132F70) = {
#include "data_inc/r1_D_00132F70.inc"
};

u32 r1_D_00132F98[16] DATA_SECTION(r1_D_00132F98) = {
#include "data_inc/r1_D_00132F98.inc"
};

char r1_D_001330C0[64] DATA_SECTION(r1_D_001330C0) = {
#include "data_inc/r1_D_001330C0.inc"
};

char r1_D_00133100[80] DATA_SECTION(r1_D_00133100) = {
#include "data_inc/r1_D_00133100.inc"
};

Words128 r1_D_00133150[5] DATA_SECTION(r1_D_00133150) = {
#include "data_inc/r1_D_00133150.inc"
};

Words128 r1_D_001331A0[3] DATA_SECTION(r1_D_001331A0) = {
#include "data_inc/r1_D_001331A0.inc"
};

s16 r1_D_001331D0 DATA_SECTION(r1_D_001331D0) = {
#include "data_inc/r1_D_001331D0.inc"
};

s8 r1_D_001331D8[40] DATA_SECTION(r1_D_001331D8) = {
#include "data_inc/r1_D_001331D8.inc"
};

s32 r1_D_00136398 DATA_SECTION(r1_D_00136398) = 0;

s32 r1_D_001363C0 DATA_SECTION(r1_D_001363C0) = {
#include "data_inc/r1_D_001363C0.inc"
};

s32 r1_D_001363C4 DATA_SECTION(r1_D_001363C4) = {
#include "data_inc/r1_D_001363C4.inc"
};

s32 r1_D_001363C8 DATA_SECTION(r1_D_001363C8) = {
#include "data_inc/r1_D_001363C8.inc"
};

s32 r1_D_001363CC DATA_SECTION(r1_D_001363CC) = {
#include "data_inc/r1_D_001363CC.inc"
};

s32 r1_D_001363D0 DATA_SECTION(r1_D_001363D0) = 0;
