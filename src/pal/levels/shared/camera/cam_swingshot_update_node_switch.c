#include "common.h"
#include "structs/moby.h"
#include "enums/hero_state.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/camera.h"

extern CameraSystem g_camera_l00;
extern void cam_swingshot_init_pal(char *);
extern void ref_L00_00428F00_00(char *);
extern void ResolveCameraMovementCollisions(char *, float);

/* Restarts the swing shot camera when the hero moves on to a new swing node, then resolves collisions. */
void cam_swingshot_update_node_switch_pal(char *moby)
{
    int *tracking = (int *)(*(char **)(moby + 0x70) + 0xB8);
    int state = g_hero.state.current;
    char *pos;
    int cur_node;
    Moby *hero_node;

    if (state == HERO_STATE_GRAPPLE_SWING) {
        cur_node = tracking[2];
        pos = moby + 0x30;
        hero_node = g_hero.swing_target_moby;
    } else {
        pos = moby + 0x30;
        if ((unsigned int)(state - 0x23) >= 3)
            goto done;
        cur_node = tracking[2];
        hero_node = g_hero.grapple_target;
    }
    if (cur_node != (int)hero_node) {
        char *dst = g_camera_l00.previous;
        vec_copy(dst + 0x30, pos);
        vec_copy(dst, moby);
        vec_copy(dst + 0x10, moby + 0x10);
        vec_copy(dst + 0x20, moby + 0x20);
        cam_swingshot_init_pal(moby);
        g_camera_l00.blend.orbit.frames = 0x25;
    }
done:
    ref_L00_00428F00_00(moby);
    ResolveCameraMovementCollisions(pos, 0.5f);
    *(int *)(*(char **)(moby + 0x70) + 0x80) = 0;
}
