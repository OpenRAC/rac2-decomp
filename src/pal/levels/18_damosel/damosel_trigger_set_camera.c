#include "common.h"
#include "structs/level_chunks.h"
#include "game/camera.h"
/* damosel_trigger_set_camera_pal, the PAL copy of damosel_trigger_set_camera: the same C, where cam_alloc_override_slot
   becomes cam_alloc_override_slot_pal. */
#include "structs/moby.h"
#include "pvars/damosel_group_trigger.h"

extern LevelChunks g_level_chunks_l18 NOT_SDA;

extern const float g_damosel_cam_a_dist __attribute__((sda));
extern const float g_damosel_cam_a_height __attribute__((sda));
extern const float g_damosel_cam_a_z_ofs __attribute__((sda));
extern const float g_damosel_cam_b_dist __attribute__((sda));
extern const float g_damosel_cam_b_height __attribute__((sda));
extern const float g_damosel_cam_b_z_ofs __attribute__((sda));
extern const float g_damosel_cam_c_dist __attribute__((sda));
extern const float g_damosel_cam_c_height __attribute__((sda));
extern const float g_damosel_cam_c_z_ofs __attribute__((sda));
extern void *cam_alloc_override_slot_pal(s32);

/* Holds a camera override with one of three distances while the first chunk of the level is loaded,
   and gives it back after that. */
void damosel_trigger_set_camera_pal(Moby *a0, s32 mode)
{
    DamoselGroupTriggerVars *state = a0->pvars;

    if (g_level_chunks_l18.current == 0) {
        if ((float *)state->camera == 0) {
            state->camera = cam_alloc_override_slot_pal(5);
        } else {
            switch (mode) {
            case 1:
                state->camera->dist = g_damosel_cam_b_dist;
                state->camera->height = g_damosel_cam_b_height;
                state->camera->z_ofs = g_damosel_cam_b_z_ofs;
                break;
            case 2:
                state->camera->dist = g_damosel_cam_c_dist;
                state->camera->height = g_damosel_cam_c_height;
                state->camera->z_ofs = g_damosel_cam_c_z_ofs;
                break;
            default:
                state->camera->dist = g_damosel_cam_a_dist;
                state->camera->height = g_damosel_cam_a_height;
                state->camera->z_ofs = g_damosel_cam_a_z_ofs;
                break;
            }
        }
    } else {
        cam_end_override(state->camera);
        state->camera = 0;
    }
}
