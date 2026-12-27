#include "common.h"
#include "structs/cam_override.h"
extern CamOverride g_cam_override_slots_l16[];

/* Finds a free camera override slot, fills it with starting values and returns it, or returns 0 if all are used. */
CamOverride *cam_alloc_override_slot_pal(int kind)
{
    CamOverride *slot = g_cam_override_slots_l16;
    int i;

    for (i = 0; i < 32; i++) {
        if (slot->active == 0) {
            slot->dist = -1.0f;
            slot->height = -1.0f;
            slot->z_ofs = -1.0f;
            slot->elv = -1.0f;
            slot->fov = -1.0f;
            slot->slide_fac = -1.0f;
            slot->priority = kind;
            slot->turn_speed = 6;
            slot->lock_timer_default = 100;
            slot->active = 1;
            slot->ticks_left = -1;
            slot->strafe = 0;
            slot->slide = 0;
            slot->disable_user_cam = 0;
            slot->look_dir_lock = 0;
            slot->look_dir_release = 0;
            slot->set_level_flag = 0;
            slot->lock_timer = 0;
            return slot;
        }
        slot++;
    }
    return 0;
}
