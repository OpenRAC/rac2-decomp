#include "common.h"
#include "structs/camera.h"

#include "enums/level.h"
#include "structs/hero.h"
extern s32 *g_camera_defs_l00[] __attribute__((sda));
extern void volume_camera_swing_pal(s32);
extern int g_current_map_index;

/* Checks whether a camera volume moby may trigger, from its type and the game state, then runs the shared handler. */
s32 cam_volume_update_pal(Camera *moby)
{
    s32 *row;
    s32 *entry;
    char *state;
    u16 tag;

    row = (s32 *)((moby->def_index << 5) + (s32)g_camera_defs_l00[0]);
    entry = row + 7;
    state = (char *)*entry;

    if (*(s16 *)(state + 0x48) == 1 && *(s16 *)(state + 0x4A) != 0)
        return 0;
    tag = *(u16 *)(state + 0x2C);
    if (*(s16 *)(state + 0x2C) == 11 && g_hero.vehicle_mode != HERO_AS_GIANT_CLANK)
        return 0;

    switch ((s16)tag) {
    case 1:
    case 10:
        if (*(s16 *)(state + 0x2E) != 0)
            break;
        if (g_hero.frames_off_ground != 0) {
            if (g_current_map_index != LEVEL_ARANOS_PRISON)
                return 0;
            if (g_hero.camera_id != HERO_CAMERA_LEDGE)
                return 0;
        }
    }
    if ((s16)tag == 2 && g_hero.state.control_mode != HERO_MODE_ZIPLINE) {
        *(u16 *)(state + 0x2E) = 0;
        return 0;
    }
    volume_camera_swing_pal((s32)moby);
    return 0;
}
