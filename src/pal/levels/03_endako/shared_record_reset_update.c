#include "common.h"
#include "structs/moby.h"
#include "structs/voice.h"
#include "game/moby.h"
#include "game/camera.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "structs/cam_override.h"
extern CamOverride *g_camera_override_slot __attribute__((sda));
extern u32 g_shared_record_pending;

/* case 0 spawns the object and points the actor at it; case 1 clears the
   object while the state word still reads zero, and clears the word otherwise */
void shared_record_reset_update_pal(char *moby)
{
    Moby *self = moby;

    switch (self->state) {
    case 0:
        g_camera_override_slot = cam_alloc_override_slot(4);
        moby_set_state(self, 1, -1);
        self->update_dist = 0xFF;
        break;
    case 1: {
        u32 pending = g_shared_record_pending;

        if (pending == 0) {
            g_camera_override_slot->dist = -1.0f;
            g_camera_override_slot->height = -1.0f;
            g_camera_override_slot->z_ofs = -1.0f;
            g_camera_override_slot->elv = -1.0f;
            g_camera_override_slot->fov = -1.0f;
            g_camera_override_slot->slide_fac = -1.0f;
            g_camera_override_slot->strafe = 0;
            g_camera_override_slot->slide = 0;
            g_camera_override_slot->disable_user_cam = 0;
            g_camera_override_slot->look_dir_lock = 0;
            g_camera_override_slot->look_dir_release = 0;
            g_camera_override_slot->lock_timer = 0;
            g_camera_override_slot->turn_speed = 6;
            g_camera_override_slot->lock_timer_default = 100;
        } else {
            g_shared_record_pending = 0;
        }
        break;
    }
    }
}
