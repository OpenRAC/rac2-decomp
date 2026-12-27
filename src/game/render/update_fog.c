#include "common.h"
#include "structs/camera.h"
#include "game/gameplay.h"
#include "globals/view_params.h"
#include "globals/fog_color.h"

extern CameraSystem g_camera;
extern FogColor g_display_config __attribute__((sda));
extern FogColor g_fog_color_red __attribute__((sda));
extern ViewParams g_view_params;
extern int g_particle_draw_distance __attribute__((sda));
extern int g_display_config_flag __attribute__((sda));

/* Loads one of two display settings into the live settings block and applies it. */
void UpdateFog(void)
{
    if (g_camera.in_water != 0) {
        g_view_params.fog_r = g_display_config.r;
        g_view_params.fog_g = g_display_config.g;
        g_view_params.fog_b = g_display_config.b;
        g_view_params.fog_near = g_display_config.near;
        g_view_params.fog_far = g_display_config.far;
        g_view_params.fog_near_value = g_display_config.near_value;
        g_view_params.fog_far_value = g_display_config.far_value;
        g_particle_draw_distance = 0x40000;
    } else {
        g_view_params.fog_r = g_fog_color_red.r;
        g_view_params.fog_g = g_fog_color_red.g;
        g_view_params.fog_b = g_fog_color_red.b;
        g_view_params.fog_near = g_fog_color_red.near;
        g_view_params.fog_far = g_fog_color_red.far;
        g_view_params.fog_near_value = g_fog_color_red.near_value;
        g_view_params.fog_far_value = g_fog_color_red.far_value;
        g_particle_draw_distance = 0x1F4000;
    }
    UpdateViewContext();
    g_display_config_flag = 0;
}
