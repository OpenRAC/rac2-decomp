#include "common.h"
#include "globals/rail_entry.h"
#include "structs/camera.h"
#include "structs/hero.h"
#include "globals/cam_route_entry.h"

#define MACRO_ADDR __attribute__((section(".sdata")))


typedef struct {
    u8 pad[0x7E];
    s16 state;
    u8 pad2[4];
    s16 index;
    s16 owner;
} MobySwitchStateObject;

extern CameraDef *g_camera_defs_l13 MACRO_ADDR;
extern RailEntry *g_rails_l13 __attribute__((sda));

/* Switches the object to state 3 unless the player owns it and meets its condition. */
void moby_switch_state_unless_owned(MobySwitchStateObject *obj) {
    s32 k;
    CameraInfo *data = g_camera_defs_l13[obj->index].info;

    if (g_hero.camera_id == obj->owner) {
        k = data->rule7_index;
        if (k < 0) {
            return;
        }
        if ((s32)g_hero.rail_spline == g_rails_l13[k].path) {
            if (g_hero.rail_off_frames == 0) {
                return;
            }
        }
    }
    obj->state = 3;
}
