#include "common.h"
#include "game/camera.h"
#include "structs/camera.h"
typedef void (*ObjectDispatch)(void *);
typedef struct { ObjectDispatch entries[5]; } ObjectDispatchRecord;
extern ObjectDispatchRecord g_object_dispatch_table[];
extern CameraSystem g_camera;
extern char g_camera_records[];
extern void moby_call_handler_fourth(char *);
extern int g_camera_active_flags[];
extern int Camera_ActivationCheckPriority(void *, void *);
extern void moby_toggle_effect(char *);
extern void script_run_delayed_call_list(void);

/* Pick the best live object over the current one, then refresh and dispatch it. */
int cam_update_active(void)
{
    Camera *best = (Camera *)(char *)g_camera.current;
    int changed;
    int i;
    ObjectDispatch callback;
    moby_call_handler_fourth((char *)best);
    changed = 0;
    for (i = 0; i < 48; i++) {
        if (g_camera_active_flags[i] != 0 && &((Camera *)g_camera_records)[i] != best && Camera_ActivationCheckPriority(&((Camera *)g_camera_records)[i], best)) {
            best = &((Camera *)g_camera_records)[i];
            changed = 1;
        }
    }
    if (changed) cam_switch_active(best);
    callback = g_object_dispatch_table[best->type].entries[3];
    moby_toggle_effect((char *)best);
    if (callback != 0) callback(best);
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
