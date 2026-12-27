#include "common.h"
#include "pal_frames.h"
#include "game/gameplay.h"
#include "globals/view_params.h"

extern ViewParams g_view_params;
extern float g_cam_zoom_scale __attribute__((sda));
extern int g_cam_zoom_effect_source __attribute__((sda));
extern int g_cam_zoom_effect_target __attribute__((sda));
extern float g_cam_zoom_effect_distance;

/* Starts the camera zoom effect, scaled by size (PAL: 50 Hz duration). */
void cam_set_zoom_effect_pal(float size)
{
    ViewParams *block;
    float zoom;

    g_cam_zoom_effect_target = PAL_FRAMES(g_cam_zoom_effect_source);
    zoom = size * (g_cam_zoom_scale * 1024.0f);
    block = &g_view_params;
    block->fog_far_value = 100.0f;
    block->fog_near = 0;
    block->fog_r = 0xFF;
    block->fog_g = 0xFF;
    block->fog_b = 0xFF;
    block->fog_far = zoom;
    g_cam_zoom_effect_distance = size;
    block->fog_near_value = 255.0f;
    UpdateViewContext();
}
