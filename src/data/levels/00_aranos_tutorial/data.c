/* Level 00: objects of its data section, by address (tools/data_in_c.py). */
#include "data.h"

char g_hero_idle_choice_table[96] DATA_SECTION(D_L00_0025BC00) = {
#include "data_inc/D_L00_0025BC00.inc"
};

u8 g_hero_timer_records_l00[336] DATA_SECTION(D_L00_0025BC60) = {
#include "data_inc/D_L00_0025BC60.inc"
};

s32 g_hero_idle_block_flag DATA_SECTION(D_L00_0025BDB0) = 0;

u8 g_hero_item_pose_buffer[80] DATA_SECTION(D_L00_0025BDC0) = {
#include "data_inc/D_L00_0025BDC0.inc"
};

HeroItemAttach g_hero_joint_eases[40] DATA_SECTION(D_L00_0025BE10) = {
#include "data_inc/D_L00_0025BE10.inc"
};

Rec2C g_hero_state_params[9] DATA_SECTION(D_L00_0025D990) = {
#include "data_inc/D_L00_0025D990.inc"
};

f32 g_hero_action_curve_table[4][25] DATA_SECTION(D_L00_0025DB20) = {
#include "data_inc/D_L00_0025DB20.inc"
};

u32 D_L00_0025DB20_next[] DATA_SECTION(D_L00_0025DB20_next) = {
#include "data_inc/D_L00_0025DB20_next.inc"
};

u8 g_hero_action_data_2_l00[96] DATA_SECTION(D_L00_0025DCB0) = {
#include "data_inc/D_L00_0025DCB0.inc"
};

Words128 g_hero_blink_quaternions[7] DATA_SECTION(D_L00_0025DD90) = {
#include "data_inc/D_L00_0025DD90.inc"
};

Words128 g_hero_blink_scales[7] DATA_SECTION(D_L00_0025DE00) = {
#include "data_inc/D_L00_0025DE00.inc"
};

Words128 g_hero_blink_translations[7] DATA_SECTION(D_L00_0025DE70) = {
#include "data_inc/D_L00_0025DE70.inc"
};

f32 g_clank_blink_blend_by_frame[22] DATA_SECTION(D_L00_0025DEE0) = {
#include "data_inc/D_L00_0025DEE0.inc"
};

u32 D_L00_0025DEE0_next[] DATA_SECTION(D_L00_0025DEE0_next) = {
#include "data_inc/D_L00_0025DEE0_next.inc"
};

void *g_actuator_patterns[48] DATA_SECTION(D_L00_0025E120) = {
#include "data_inc/D_L00_0025E120.inc"
};

WeightTap g_weight_tap_table[21][16][10] DATA_SECTION(D_L00_0025EDE0) = {
#include "data_inc/D_L00_0025EDE0.inc"
};

s16 g_nanotech_steps[156] DATA_SECTION(D_L00_00262260) = {
#include "data_inc/D_L00_00262260.inc"
};

char g_item_record_table_l00[26480] DATA_SECTION(D_L00_00262620) = {
#include "data_inc/D_L00_00262620.inc"
};

s16 g_level_second_table[12] DATA_SECTION(D_L00_0027D880) = {0};

char g_tutorial_probe_out_a[32] DATA_SECTION(D_L00_0027E600) = {
#include "data_inc/D_L00_0027E600.inc"
};

char g_tutorial_probe_out_b[80] DATA_SECTION(D_L00_0027E620) = {
#include "data_inc/D_L00_0027E620.inc"
};

BurstFlashTemplate g_burst_flash_template[1] DATA_SECTION(D_L00_00281760) = {
#include "data_inc/D_L00_00281760.inc"
};

s32 g_map_band_offsets[28] DATA_SECTION(D_L00_0028D890) = {
#include "data_inc/D_L00_0028D890.inc"
};

u32 D_L00_0028D890_next[] DATA_SECTION(D_L00_0028D890_next) = {
#include "data_inc/D_L00_0028D890_next.inc"
};

PreviewPose g_preview_pose_table[64] DATA_SECTION(D_L00_0028D900) = {
#include "data_inc/D_L00_0028D900.inc"
};

MenuColor g_menu_color_table[18] DATA_SECTION(D_L00_0028E9F0) = {
#include "data_inc/D_L00_0028E9F0.inc"
};

TrailTemplate g_trail_template_table[4] DATA_SECTION(D_L00_00290C78) = {
#include "data_inc/D_L00_00290C78.inc"
};

QuadPoint g_joint_beam_ribbon_points[196] DATA_SECTION(D_L00_00290E00) = {
#include "data_inc/D_L00_00290E00.inc"
};

f32 g_joint_beam_scroll_uvs[196][2] DATA_SECTION(D_L00_00291A40) = {
#include "data_inc/D_L00_00291A40.inc"
};

u32 g_joint_beam_colors[196] DATA_SECTION(D_L00_00292060) = {
#include "data_inc/D_L00_00292060.inc"
};

f32 g_beam_network_attachment_points[5][4] DATA_SECTION(D_L00_002947B0) = {
#include "data_inc/D_L00_002947B0.inc"
};

TargetRecord g_scoped_weapon_rumble_waves[8] DATA_SECTION(D_L00_00294800) = {
#include "data_inc/D_L00_00294800.inc"
};

RumbleWave g_blitz_gun_rumble_waves[8] DATA_SECTION(D_L00_00294900) = {
#include "data_inc/D_L00_00294900.inc"
};

RumbleWave g_lancer_shot_rumble_waves[8] DATA_SECTION(D_L00_00294980) = {
#include "data_inc/D_L00_00294980.inc"
};

RumbleWave g_lancer_held_rumble_waves[8] DATA_SECTION(D_L00_00294A00) = {
#include "data_inc/D_L00_00294A00.inc"
};

f32 g_quad_beam_directions[9][4] DATA_SECTION(D_L00_00294A80) = {
#include "data_inc/D_L00_00294A80.inc"
};

f32 g_quad_beam_corner_uvs[10][2] DATA_SECTION(D_L00_00294B10) = {
#include "data_inc/D_L00_00294B10.inc"
};

f32 g_beam_ring_vertices[20][4] DATA_SECTION(D_L00_00294B60) = {
#include "data_inc/D_L00_00294B60.inc"
};

f32 g_effect_mesh_vertices_a[148][3] DATA_SECTION(D_L00_00294CA0) = {
#include "data_inc/D_L00_00294CA0.inc"
};

f32 g_effect_mesh_vertices_b[60][3] DATA_SECTION(D_L00_00295390) = {
#include "data_inc/D_L00_00295390.inc"
};

f32 g_effect_mesh_uvs_a[148][2] DATA_SECTION(D_L00_00295660) = {
#include "data_inc/D_L00_00295660.inc"
};

f32 g_effect_mesh_uvs_b[60][2] DATA_SECTION(D_L00_00295B00) = {
#include "data_inc/D_L00_00295B00.inc"
};

u32 g_effect_mesh_colors_a[148] DATA_SECTION(D_L00_00295CE0) = {
#include "data_inc/D_L00_00295CE0.inc"
};

u32 g_effect_mesh_colors_b[] DATA_SECTION(D_L00_00295F30) = {
#include "data_inc/D_L00_00295F30.inc"
};

RumbleWave g_mini_nuke_rumble_waves[8] DATA_SECTION(D_L00_00296020) = {
#include "data_inc/D_L00_00296020.inc"
};

u8 g_lock_on_weapon_rumble_waves[128] DATA_SECTION(D_L00_002960A0) = {
#include "data_inc/D_L00_002960A0.inc"
};

u8 g_spread_weapon_rumble_waves[] DATA_SECTION(D_L00_00296120) = {
#include "data_inc/D_L00_00296120.inc"
};

f32 g_wobbling_ball_vertices[96][4] DATA_SECTION(D_L00_002961A0) = {
#include "data_inc/D_L00_002961A0.inc"
};

s16 g_wobbling_ball_face_indices[48][4][2] DATA_SECTION(D_L00_002967A0) = {
#include "data_inc/D_L00_002967A0.inc"
};

char g_vaporizer_rumble_waves[128] DATA_SECTION(D_L00_00296AA0) = {
#include "data_inc/D_L00_00296AA0.inc"
};

f32 g_blast_ring_vertices[80][4] DATA_SECTION(D_L00_00296B20) = {
#include "data_inc/D_L00_00296B20.inc"
};

s16 g_blast_ring_quad_indices[64][4][2] DATA_SECTION(D_L00_00297020) = {
#include "data_inc/D_L00_00297020.inc"
};

f32 g_blast_ring_uvs[86][2] DATA_SECTION(D_L00_00297420) = {
#include "data_inc/D_L00_00297420.inc"
};

RenderVec5BD8 g_blast_shell_vertices[206] DATA_SECTION(D_L00_002976D0) = {
#include "data_inc/D_L00_002976D0.inc"
};

s16 g_blast_shell_quad_indices[216][4][2] DATA_SECTION(D_L00_002983B0) = {
#include "data_inc/D_L00_002983B0.inc"
};

f32 g_blast_shell_uvs[224][2] DATA_SECTION(D_L00_00299130) = {
#include "data_inc/D_L00_00299130.inc"
};

f32 g_blast_ripple_vertices[134][4] DATA_SECTION(D_L00_00299830) = {
#include "data_inc/D_L00_00299830.inc"
};

s16 g_blast_ripple_quad_indices[144][4][2] DATA_SECTION(D_L00_0029A090) = {
#include "data_inc/D_L00_0029A090.inc"
};

f32 g_blast_ripple_uvs[146][2] DATA_SECTION(D_L00_0029A990) = {
#include "data_inc/D_L00_0029A990.inc"
};

f32 g_plasma_coil_beam_points[5][4] DATA_SECTION(D_L00_0029AE20) = {
#include "data_inc/D_L00_0029AE20.inc"
};

RumbleWave g_gravity_bomb_rumble_waves[8] DATA_SECTION(D_L00_0029AE70) = {
#include "data_inc/D_L00_0029AE70.inc"
};

BurstLight g_blast_burst_light DATA_SECTION(D_L00_0029AEF0) = {
#include "data_inc/D_L00_0029AEF0.inc"
};

f32 D_L00_0029AEF0_next DATA_SECTION(D_L00_0029AEF0_next) = {
#include "data_inc/D_L00_0029AEF0_next.inc"
};

u32 D_L00_0029AEF0_next2[] DATA_SECTION(D_L00_0029AEF0_next2) = {
#include "data_inc/D_L00_0029AEF0_next2.inc"
};

Vector_3 g_quad_sphere_vertices[80] DATA_SECTION(D_L00_0029AF40) = {
#include "data_inc/D_L00_0029AF40.inc"
};

s16 g_quad_sphere_quad_indices[64][4][2] DATA_SECTION(D_L00_0029B440) = {
#include "data_inc/D_L00_0029B440.inc"
};

f32 g_quad_sphere_uvs[90][2] DATA_SECTION(D_L00_0029B840) = {
#include "data_inc/D_L00_0029B840.inc"
};

Vector_3 g_shape_a_vertices[100] DATA_SECTION(D_L00_0029CB30) = {
#include "data_inc/D_L00_0029CB30.inc"
};

s16 g_shape_a_quad_indices[50][4][2] DATA_SECTION(D_L00_0029D170) = {
#include "data_inc/D_L00_0029D170.inc"
};

f32 g_shape_a_uvs[102][2] DATA_SECTION(D_L00_0029D490) = {
#include "data_inc/D_L00_0029D490.inc"
};

Vector_3 g_shape_a_face_normals[50] DATA_SECTION(D_L00_0029D7C0) = {
#include "data_inc/D_L00_0029D7C0.inc"
};

Vector_3 g_shape_a_face_vectors[50] DATA_SECTION(D_L00_0029DAE0) = {
#include "data_inc/D_L00_0029DAE0.inc"
};

Vector_3 g_shape_b_vertices[100] DATA_SECTION(D_L00_0029DE00) = {
#include "data_inc/D_L00_0029DE00.inc"
};

s16 g_shape_b_quad_indices[50][4][2] DATA_SECTION(D_L00_0029E440) = {
#include "data_inc/D_L00_0029E440.inc"
};

f32 g_shape_b_uvs[102][2] DATA_SECTION(D_L00_0029E760) = {
#include "data_inc/D_L00_0029E760.inc"
};

Vector_3 g_shape_b_face_normals[50] DATA_SECTION(D_L00_0029EA90) = {
#include "data_inc/D_L00_0029EA90.inc"
};

Vector_3 g_shape_b_face_vectors[50] DATA_SECTION(D_L00_0029EDB0) = {
#include "data_inc/D_L00_0029EDB0.inc"
};

f32 g_vaporizer_beam_ring_vertices[20][4] DATA_SECTION(D_L00_0029F0D0) = {
#include "data_inc/D_L00_0029F0D0.inc"
};

f32 g_ring_effect_vertices[96][4] DATA_SECTION(D_L00_0029F2E0) = {
#include "data_inc/D_L00_0029F2E0.inc"
};

s16 g_ring_effect_face_indices[48][4][2] DATA_SECTION(D_L00_0029F8E0) = {
#include "data_inc/D_L00_0029F8E0.inc"
};

char g_charging_weapon_rumble_waves[128] DATA_SECTION(D_L00_0029FBE0) = {
#include "data_inc/D_L00_0029FBE0.inc"
};

s16 **D_L00_0029FC60[26] DATA_SECTION(D_L00_0029FC60) = {
#include "data_inc/D_L00_0029FC60.inc"
};

void *D_L00_0029FF70[76] DATA_SECTION(D_L00_0029FF70) = {
#include "data_inc/D_L00_0029FF70.inc"
};

void *D_L00_002A00A0[31] DATA_SECTION(D_L00_002A00A0) = {
#include "data_inc/D_L00_002A00A0.inc"
};

u32 func_L00_002BA7D8_rodata_next[] DATA_SECTION(func_L00_002BA7D8_rodata_next) = {
#include "data_inc/func_L00_002BA7D8_rodata_next.inc"
};

StartupTable g_startup_table DATA_SECTION(D_L00_002A0E60) = {
#include "data_inc/D_L00_002A0E60.inc"
};

f32 D_L00_002A0E60_next[] DATA_SECTION(D_L00_002A0E60_next) = {
#include "data_inc/D_L00_002A0E60_next.inc"
};

char g_str_startup_message[80] DATA_SECTION(D_L00_002A0ED0) = {
#include "data_inc/D_L00_002A0ED0.inc"
};

V1306Packet g_particle_packet_template DATA_SECTION(D_L00_002A26A0) = {
#include "data_inc/D_L00_002A26A0.inc"
};

s32 D_L00_002A27F0[8] DATA_SECTION(D_L00_002A27F0) = {
#include "data_inc/D_L00_002A27F0.inc"
};

EffectTemplate g_small_effect_template DATA_SECTION(D_L00_002A2870) = {
#include "data_inc/D_L00_002A2870.inc"
};

EffectTemplate g_big_effect_template DATA_SECTION(D_L00_002A28C0) = {
#include "data_inc/D_L00_002A28C0.inc"
};

char D_L00_002A2CC0[80] DATA_SECTION(D_L00_002A2CC0) = {
#include "data_inc/D_L00_002A2CC0.inc"
};

void *D_L00_002A2E30[7] DATA_SECTION(D_L00_002A2E30) = {
#include "data_inc/D_L00_002A2E30.inc"
};

u32 g_explosion_flash_template[] DATA_SECTION(ref_L00_002AC728_02) = {
#include "data_inc/ref_L00_002AC728_02.inc"
};

u32 g_resident_list_page_records[] DATA_SECTION(ref_L00_002D33C0_00) = {
#include "data_inc/ref_L00_002D33C0_00.inc"
};

f32 ref_L00_00261DD0_00[60] DATA_SECTION(ref_L00_00261DD0_00) = {
#include "data_inc/ref_L00_00261DD0_00.inc"
};

f32 ref_L00_002E3BA0_00[27][3] DATA_SECTION(ref_L00_002E3BA0_00) = {
#include "data_inc/ref_L00_002E3BA0_00.inc"
};

f32 ref_L00_002E8F80_00[6][4] DATA_SECTION(ref_L00_002E8F80_00) = {
#include "data_inc/ref_L00_002E8F80_00.inc"
};

f32 ref_L00_002F6FB8_00[24] DATA_SECTION(ref_L00_002F6FB8_00) = {
#include "data_inc/ref_L00_002F6FB8_00.inc"
};

f32 ref_L00_002F6FB8_01[24] DATA_SECTION(ref_L00_002F6FB8_01) = {
#include "data_inc/ref_L00_002F6FB8_01.inc"
};

Func_002F7320Row ref_L00_002F7320_00[15] DATA_SECTION(ref_L00_002F7320_00) = {
#include "data_inc/ref_L00_002F7320_00.inc"
};

Table36_7738 ref_L00_002F7738_00 DATA_SECTION(ref_L00_002F7738_00) = {
#include "data_inc/ref_L00_002F7738_00.inc"
};

Table36_7738 ref_L00_002F7738_01 DATA_SECTION(ref_L00_002F7738_01) = {
#include "data_inc/ref_L00_002F7738_01.inc"
};

Table36_7738 ref_L00_002F7738_02 DATA_SECTION(ref_L00_002F7738_02) = {
#include "data_inc/ref_L00_002F7738_02.inc"
};

Table36_7738 ref_L00_002F7738_03 DATA_SECTION(ref_L00_002F7738_03) = {
#include "data_inc/ref_L00_002F7738_03.inc"
};

Table36_7738 ref_L00_002F7738_04 DATA_SECTION(ref_L00_002F7738_04) = {
#include "data_inc/ref_L00_002F7738_04.inc"
};

Table38_7738 ref_L00_002F7738_05 DATA_SECTION(ref_L00_002F7738_05) = {
#include "data_inc/ref_L00_002F7738_05.inc"
};

Table36_7738 ref_L00_002F7738_07 DATA_SECTION(ref_L00_002F7738_07) = {
#include "data_inc/ref_L00_002F7738_07.inc"
};

u16 ref_L00_0030EDB0_00 DATA_SECTION(ref_L00_0030EDB0_00) = {
#include "data_inc/ref_L00_0030EDB0_00.inc"
};

s32 ref_L00_0030EDB0_00_next DATA_SECTION(ref_L00_0030EDB0_00_next) = {
#include "data_inc/ref_L00_0030EDB0_00_next.inc"
};

u16 ref_L00_0030EDB0_00_next2[] DATA_SECTION(ref_L00_0030EDB0_00_next2) = {
#include "data_inc/ref_L00_0030EDB0_00_next2.inc"
};

u16 ref_L00_0030EE40_00 DATA_SECTION(ref_L00_0030EE40_00) = {
#include "data_inc/ref_L00_0030EE40_00.inc"
};

s32 ref_L00_0030EE40_00_next DATA_SECTION(ref_L00_0030EE40_00_next) = {
#include "data_inc/ref_L00_0030EE40_00_next.inc"
};

u32 ref_L00_0030EE40_00_next2[] DATA_SECTION(ref_L00_0030EE40_00_next2) = {
#include "data_inc/ref_L00_0030EE40_00_next2.inc"
};

u32 g_bouncer_rumble_waves[] DATA_SECTION(D_L00_0029F210) = {
#include "data_inc/D_L00_0029F210.inc"
};

char ref_L00_003FE310_00[80] DATA_SECTION(ref_L00_003FE310_00) = {
#include "data_inc/ref_L00_003FE310_00.inc"
};
