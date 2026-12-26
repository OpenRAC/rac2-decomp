#include "common.h"
#include "structs/moby.h"
#include "structs/voice.h"
#include "game/moby.h"
#include "game/camera.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "globals/camera_override_slot.h"
extern f32  g_fan_rotation_rate __attribute__((sda));
extern f32 g_fan_float_table[] __attribute__((sda));
extern f32 g_trail_projectile_scale __attribute__((sda));
extern CameraOverrideSlot *g_camera_override_slot __attribute__((sda));
extern u32 g_shared_record_pending;
extern u8  *g_moby_record_base;
extern s32  g_ant_bridge_divisor __attribute__((sda));
extern f32  g_ant_bridge_angle_limit __attribute__((sda));

/* case 0 spawns the object and points the actor at it; case 1 clears the
   object while the state word still reads zero, and clears the word otherwise */
void shared_record_reset_update_pal(char *moby)
{
    Moby *obj = moby;

    switch (obj->state) {
    case 0:
        g_camera_override_slot = cam_alloc_override_slot(4);
        moby_set_state(obj, 1, -1);
        obj->update_dist = 0xFF;
        break;
    case 1: {
        u32 pending = g_shared_record_pending;

        if (pending == 0) {
            g_camera_override_slot->unk_000 = -1.0f;
            g_camera_override_slot->unk_004 = -1.0f;
            g_camera_override_slot->unk_008 = -1.0f;
            g_camera_override_slot->f0_c = -1.0f;
            g_camera_override_slot->unk_010 = -1.0f;
            g_camera_override_slot->unk_014 = -1.0f;
            g_camera_override_slot->unk_018 = 0;
            g_camera_override_slot->unk_019 = 0;
            g_camera_override_slot->h1_a = 0;
            g_camera_override_slot->b1_e = 0;
            g_camera_override_slot->b1_f = 0;
            g_camera_override_slot->unk_030 = 0;
            g_camera_override_slot->unk_034 = 6;
            g_camera_override_slot->unk_032 = 100;
        } else {
            g_shared_record_pending = 0;
        }
        break;
    }
    }
}
