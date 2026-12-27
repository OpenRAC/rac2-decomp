#include "common.h"
#include "structs/camera.h"

extern CameraSystem g_camera_l00;
extern char *g_camera_defs_l00 __attribute__((sda));
extern float g_black_fade_l00 MACRO_ADDR;

/* Tells whether the camera trigger at this index is ready. Returns 1 when it is, otherwise it checks a camera state value. */
int cam_is_trigger_ready(int index)
{
    char *cam_state;

    if (*(short *)((char *)g_camera_l00.current + 0x86) != 0x13)
        return 1;
    cam_state = (char *)(*(int *)(*(int *)(*(char **)(g_camera_defs_l00 + index * 32 + 0x1C) + 4) + 0x70) + 0x40);
    if (*(short *)(cam_state + 0x14) == 1 && g_black_fade_l00 != 0.0f)
        return 1;
    return *(short *)(cam_state + 0x14) == 3;
}
