/* Level 05: objects of its data section, by address (tools/data_in_c.py). */
#include "data.h"

char g_scene_spawn_entries[96] DATA_SECTION(D_L05_00294A90) = {
#include "data_inc/D_L05_00294A90.inc"
};

s32 D_L05_002A1800[1] DATA_SECTION(D_L05_002A1800) = {
#include "data_inc/D_L05_002A1800.inc"
};

s32 g_ship_combo_enabled DATA_SECTION(D_L05_002A18E0) = 0;

s32 g_chain_slot_next_links DATA_SECTION(ref_L05_0037AA88_00) = {
#include "data_inc/ref_L05_0037AA88_00.inc"
};

u32 ref_L05_0037AA88_00_next[] DATA_SECTION(ref_L05_0037AA88_00_next) = {
#include "data_inc/ref_L05_0037AA88_00_next.inc"
};

s32 D_L05_002A1940[10] DATA_SECTION(D_L05_002A1940) = {
#include "data_inc/D_L05_002A1940.inc"
};

u32 D_L05_002A1940_next[] DATA_SECTION(D_L05_002A1940_next) = {
#include "data_inc/D_L05_002A1940_next.inc"
};

s32 g_lock_on_reticle_enabled[] DATA_SECTION(D_L05_002A1968) = {
#include "data_inc/D_L05_002A1968.inc"
};

f32 g_glow_quad_vertices[137][4] DATA_SECTION(D_L05_002AC4A0) = {
#include "data_inc/D_L05_002AC4A0.inc"
};

s16 g_glow_quad_corner_indices[128][4][3] DATA_SECTION(D_L05_002ACD30) = {
#include "data_inc/D_L05_002ACD30.inc"
};

f32 g_glow_quad_uvs_l05[152][2] DATA_SECTION(D_L05_002AD930) = {
#include "data_inc/D_L05_002AD930.inc"
};

f32 g_glow_quad_offsets[137][4] DATA_SECTION(D_L05_002ADDF0) = {
#include "data_inc/D_L05_002ADDF0.inc"
};

s16 **g_trigger_link_tables[28] DATA_SECTION(D_L05_002B82C0) = {
#include "data_inc/D_L05_002B82C0.inc"
};

f32 g_energy_blast_points[34][4] DATA_SECTION(D_L05_002B8330) = {
#include "data_inc/D_L05_002B8330.inc"
};

char g_energy_blast_glint_params[288] DATA_SECTION(D_L05_002B8550) = {
#include "data_inc/D_L05_002B8550.inc"
};

f32 g_energy_blast_outer_points[8][4] DATA_SECTION(D_L05_002B8670) = {
#include "data_inc/D_L05_002B8670.inc"
};

char g_ship_rumble_waves_l05[128] DATA_SECTION(D_L05_002B8770) = {
#include "data_inc/D_L05_002B8770.inc"
};

TargetRule g_lock_target_rules[8] DATA_SECTION(D_L05_002B87F0) = {
#include "data_inc/D_L05_002B87F0.inc"
};

f32 g_aim_crosshair_vertices[9][4] DATA_SECTION(D_L05_002B8850) = {
#include "data_inc/D_L05_002B8850.inc"
};

f32 g_aim_crosshair_uvs[16][2] DATA_SECTION(D_L05_002B88E0) = {
#include "data_inc/D_L05_002B88E0.inc"
};

u32 D_L05_002B88E0_next[] DATA_SECTION(D_L05_002B88E0_next) = {
#include "data_inc/D_L05_002B88E0_next.inc"
};

s8 g_group_grid_layout[200] DATA_SECTION(D_L05_002BA2B8) = {
#include "data_inc/D_L05_002BA2B8.inc"
};

char g_str_trigger_debug_l05[80] DATA_SECTION(D_L05_002BB6B0) = {
#include "data_inc/D_L05_002BB6B0.inc"
};
