#include "common.h"
#include "structs/hero.h"

#define MACRO_ADDR __attribute__((section(".sdata")))


typedef struct {
    u8 pad[0x1C];
    s32 *data;
} Entry;

typedef struct {
    u8 pad[0x10];
    s32 value;
    u8 pad2[0xC];
} Slot;

typedef struct {
    u8 pad[0x7E];
    s16 state;
    u8 pad2[4];
    s16 index;
    s16 owner;
} Object;

extern Entry *g_cam_settings_table MACRO_ADDR;
extern Slot *g_cam_route_table __attribute__((sda));

/* Switches the object to state 3 unless the player owns it and meets its condition. */
void moby_switch_state_unless_owned(Object *obj) {
    s32 k;
    s32 *data = g_cam_settings_table[obj->index].data;

    if (g_hero.camera_id == obj->owner) {
        k = data[0x24 / 4];
        if (k < 0) {
            return;
        }
        if ((s32)g_hero.rail_spline == g_cam_route_table[k].value) {
            if (g_hero.rail_off_frames == 0) {
                return;
            }
        }
    }
    obj->state = 3;
}
