#include "common.h"
#include "structs/moby.h"
#include "structs/camera.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/camera.h"
#include "game/moby.h"
#include "game/system.h"

extern CameraSystem g_camera_l00;
extern Camera g_camera_records_l00[];
extern int g_camera_active_flags_l00[];
extern float g_follow_cam_lerp_factor __attribute__((sda));
extern int g_camera_def_cursor MACRO_ADDR, g_camera_def_count MACRO_ADDR;
extern CameraDef *g_camera_defs_l00 MACRO_ADDR;

/* SetupLevelCameras: the layout and initialization sequence correspond to RAC1's
   setup_level_cameras (rac1-decomp src/overlays/shared/level_camera_setup.c, GPL-3.0),
   with RAC2 offsets measured from the retail body. As in RAC1 the second block takes a
   fresh state pointer (g1). The descriptor address is summed as an integer, offset
   first, which is the operand order retail's addu has without RAC1's -fno-force-mem. */
/* Resets all level cameras when a level starts. */
void SetupLevelCameras(void) {
    CameraFollow *follow;
    f32 *up;
    int i, slot_index;

    g_camera_l00.in_water = 0;
    g_camera_l00.water_frames = 0;
    g_follow_cam_lerp_factor = 0.85f;
    g_camera_def_cursor = 0;
    for (slot_index = 0; slot_index < 48; slot_index++) {
        g_camera_records_l00[slot_index].hard_cut = 0;
        g_camera_active_flags_l00[slot_index] = 0;
    }
    cam_clear_override_slots();
    cam_init_blend_values_l00();
    g_camera_l00.previous = 0;
    g_camera_l00.blend.phase = CAM_BLEND_NONE;
    qzero_nc(g_camera_l00.unk_3C0);
    follow = &g_camera_l00.follow;
    up = follow->up;
    vec_scale_to_length(up, g_hero.moby->rot_rows[2], 1.0f);
    qcopy(follow->up_target, up);
    qcopy(follow->up_target_prev, up);
    vec_clear_128(follow->up_vel);
    qcopy(follow->hero_prev, g_hero.motion.pos);
    {
        float yaw = g_hero.motion.rot[2];

        follow->hero_coll_moby = 0;
        follow->look_moby = 0;
        follow->coll_bits = 0;
        *(s32 *)&follow->black_fade_goal = 0;
        follow->look_frames = 0;
        follow->yaw_hist[4] = yaw;
        follow->yaw_hist[3] = yaw;
        follow->yaw_hist[2] = yaw;
        follow->yaw_hist[1] = yaw;
        follow->yaw_hist[0] = yaw;
    }
    i = 0;
    if (g_camera_def_count > 0) {
        do {
            int offset = i * 32; /* sizeof(CameraDef) */
            CameraDef *def = (CameraDef *)(offset + (int)g_camera_defs_l00);
            CameraInfo *info = def->info;
            Camera *slot = &g_camera_records_l00[i];
            int id;

            slot->def_index = i;
            info->slot = slot;
            slot->hard_cut = 0;
            slot->hit_wall = 0;
            slot->snap = 0;
            slot->unk_82 = -1;
            slot->unk_80 = -1;
            slot->handoff_state = CAMERA_NOT_HANDED_OFF;
            slot->transition_state = 0;
            slot->blend_time = -1.0f; /* the switch uses its default */
            slot->priority = info->priority;
            slot->activation = info->activation;
            id = def->id;
            g_camera_active_flags_l00[i] = 1;
            slot->id = id;
            slot->type = cam_find_entry_index((short)id);
            i++;
        } while (i < g_camera_def_count);
    }
    cam_reset_default();
    {
        CamBlend *blend = &g_camera_l00.blend;
        TargetLook *look = &g_camera_l00.target_look;

        blend->phase = CAM_BLEND_NONE;
        look->camera = 0;
        *(s32 *)&look->strength = 0;
        look->target = 0;
        look->apply = 0;
    }
}
