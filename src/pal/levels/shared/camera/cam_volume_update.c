#include "common.h"
#include "structs/camera.h"

#include "enums/level.h"
#include "structs/hero.h"

extern CameraDef *g_camera_defs_l00[] __attribute__((sda));
extern void volume_camera_swing_pal(void *);
extern int g_current_map_index;

/* Checks whether a camera volume moby may trigger, from its type and the game state, then runs the shared handler. */
s32 cam_volume_update_pal(Camera *moby)
{
    ZoneCameraInfo *volume = g_camera_defs_l00[0][moby->def_index].info;
    u16 kind;

    if (volume->unk_48 == 1 && volume->unk_4A != 0)
        return 0;
    kind = volume->kind;
    if (volume->kind == 11 && g_hero.vehicle_mode != HERO_AS_GIANT_CLANK)
        return 0;

    switch ((s16)kind) {
    case 1:
    case 10:
        if (volume->anywhere != 0)
            break;
        if (g_hero.frames_off_ground != 0) {
            if (g_current_map_index != LEVEL_ARANOS_PRISON)
                return 0;
            if (g_hero.camera_id != HERO_CAMERA_LEDGE)
                return 0;
        }
    }
    if ((s16)kind == 2 && g_hero.state.control_mode != HERO_MODE_ZIPLINE) {
        volume->anywhere = 0;
        return 0;
    }
    volume_camera_swing_pal(moby);
    return 0;
}
