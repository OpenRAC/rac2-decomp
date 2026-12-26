#include "common.h"
#include "game/gameplay.h"
#include "globals/view_params.h"
#include "globals/fog_color.h"

extern int g_underwater_flag;
extern FogColor g_display_config __attribute__((sda));
extern FogColor g_fog_color __attribute__((sda));
extern ViewParams g_view_params;
extern int g_display_buffer_size __attribute__((sda));
extern int g_display_config_flag __attribute__((sda));

/* Loads one of two display settings into the live settings block and applies it. */
void gfx_update_fog(void)
{
    if (g_underwater_flag != 0) {
        g_view_params.fog_r = g_display_config.unk_000;
        g_view_params.fog_g = g_display_config.unk_001;
        g_view_params.fog_b = g_display_config.unk_002;
        g_view_params.fog_near = g_display_config.unk_004;
        g_view_params.fog_far = g_display_config.unk_008;
        g_view_params.fog_near_value = g_display_config.unk_00C;
        g_view_params.fog_far_value = g_display_config.unk_010;
        g_display_buffer_size = 0x40000;
    } else {
        g_view_params.fog_r = g_fog_color.unk_000;
        g_view_params.fog_g = g_fog_color.unk_001;
        g_view_params.fog_b = g_fog_color.unk_002;
        g_view_params.fog_near = g_fog_color.unk_004;
        g_view_params.fog_far = g_fog_color.unk_008;
        g_view_params.fog_near_value = g_fog_color.unk_00C;
        g_view_params.fog_far_value = g_fog_color.unk_010;
        g_display_buffer_size = 0x1F4000;
    }
    UpdateViewContext();
    g_display_config_flag = 0;
}
