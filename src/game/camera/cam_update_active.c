#include "common.h"
#include "game/camera.h"
#include "structs/camera.h"
#include "game/render.h"
extern CameraType g_camera_types[];
extern CameraSystem g_camera;
extern Camera g_camera_records[];
extern int g_camera_active_flags[];

/* Pick the best live object over the current one, then refresh and dispatch it. */
int cam_update_active(void)
{
    Camera *best = g_camera.current;
    int changed;
    int i;
    void (*update)(Camera *);
    cam_call_type_exit(best);
    changed = 0;
    for (i = 0; i < 48; i++) {
        if (g_camera_active_flags[i] != 0 && &g_camera_records[i] != best && Camera_ActivationCheckPriority(&g_camera_records[i], best)) {
            best = &g_camera_records[i];
            changed = 1;
        }
    }
    if (changed) cam_switch_active(best);
    update = g_camera_types[best->type].update;
    cam_update_hero_blocker(best);
    if (update != 0) update(best);
    {
        float *src = best->pos;
        float *dst = best->prev_pos;
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
    }
    script_run_delayed_call_list();
    return -1;
}
