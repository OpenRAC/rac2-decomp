#include "common.h"
#include "pal_frames.h"
#include "game/gameplay.h"
#include "globals/ref_l000032e4f000.h"

extern RefL000032e4f000 ref_L00_0032E4F0_00;
extern float g_cam_zoom_scale __attribute__((sda));
extern int g_cam_zoom_effect_source __attribute__((sda));
extern int g_cam_zoom_effect_target __attribute__((sda));
extern float g_cam_zoom_effect_distance;

/* Starts the camera zoom effect, scaled by size (PAL: 50 Hz duration). */
void cam_set_zoom_effect_pal(float size)
{
    RefL000032e4f000 *block;
    float zoom;

    g_cam_zoom_effect_target = PAL_FRAMES(g_cam_zoom_effect_source);
    zoom = size * (g_cam_zoom_scale * 1024.0f);
    block = &ref_L00_0032E4F0_00;
    block->field_22_c = 100.0f;
    block->unk_218 = 0;
    block->unk_230 = 0xFF;
    block->unk_234 = 0xFF;
    block->unk_238 = 0xFF;
    block->field_21_c = zoom;
    g_cam_zoom_effect_distance = size;
    block->unk_228 = 255.0f;
    UpdateViewContext();
}
