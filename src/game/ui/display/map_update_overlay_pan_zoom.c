#include "common.h"
#include "structs/pad.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "globals/map_overlay_state.h"

/* The map screen's pan/zoom update. Its unit is -G8 -g: the two screen-size words
   are $gp reads and the divisions carry the statement-boundary padding. */

extern int map_refresh_ready_flag(void);
extern MapOverlayState g_map_overlay_state;
extern int g_map_pan_origin_x __attribute__((sda));
extern int g_map_pan_origin_y __attribute__((sda));

/* Map screen pan/zoom update: returns 1 (after snd_play_from_global_bank(0x13)) while the pad
   word +0x1C4 has 0x510 set, 0 when the map has nothing open (+0x24) or no slot
   (+0x234 < 0). Otherwise scales the slot's zoom (+0xB4) by 1 - speed * 0.02,
   clamps it to [0.65, 4], pans x/y (+0x108 / +0x15C) by the pad velocities times
   3000000 / zoom and clamps them to [lo, 0x10000000 - lo]. */
int map_update_overlay_pan_zoom(void)
{
    PadState *padState;
    MapOverlayState *mapState;
    float *zoom;
    int *panX;
    int *panY;

    map_empty_stub();
    map_refresh_ready_flag();
    padState = &g_pad_state;
    if (padState->pressed_unmasked & (PAD_TRIANGLE | PAD_SELECT | PAD_R3)) {
        snd_play_from_global_bank(0x13, 0, 0);
        return 1;
    }
    mapState = &g_map_overlay_state;
    if (*(int *)((u8 *)mapState + 0x24) == 0)
        return 0;
    if (mapState->loaded < 0)
        return 0;
    zoom = (float *)((u8 *)mapState + 0xB4);
    zoom[mapState->loaded] *= 1.0f - padState->analog_unmasked[1] * 0.02f;
    if (zoom[mapState->loaded] > 4.0f)
        zoom[mapState->loaded] = 4.0f;
    if (zoom[mapState->loaded] < 0.65f)
        zoom[mapState->loaded] = 0.65f;
    panX = mapState->cached_x;
    panY = mapState->cached_y;
    {
        float scale = 3000000.0f / zoom[mapState->loaded];
        panX[mapState->loaded] += (int)(padState->analog_unmasked[2] * scale);
        panY[mapState->loaded] += (int)(padState->analog_unmasked[3] * scale);
    }
    {
        float curZoom = zoom[mapState->loaded];
        int minX = (int)((float)(0x1000 - g_map_pan_origin_x * 16) / curZoom) << 15;
        int minY = (int)((float)(0xD00 - g_map_pan_origin_y * 16) / curZoom) << 15;
        int maxX = 0x10000000 - minX;
        int maxY = 0x10000000 - minY;

        if (panX[mapState->loaded] < minX)
            panX[mapState->loaded] = minX;
        if (panX[mapState->loaded] > maxX)
            panX[mapState->loaded] = maxX;
        if (panY[mapState->loaded] < minY)
            panY[mapState->loaded] = minY;
        if (panY[mapState->loaded] > maxY)
            panY[mapState->loaded] = maxY;
    }
    return 0;
}
