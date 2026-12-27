#include "common.h"
#include "structs/moby.h"
#include "enums/hero_state.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/camera.h"

extern CameraSystem g_camera_l00;
extern void cam_swingshot_init_pal(char *);
extern void cam_run_setup_steps_any(char *);
extern void ResolveCameraMovementCollisions(char *, float);

/* Restarts the swing shot camera when the hero moves on to a new swing node, then resolves collisions. */
void cam_swingshot_update_node_switch_pal(Camera *camera)
{
    int *tracking = (int *)((camera->state_buf) + 0xB8);
    int heroState = g_hero.state.current;
    char *pos;
    int trackedId;
    Moby *heroTargetId;

    if (heroState == HERO_STATE_GRAPPLE_SWING) {
        trackedId = tracking[2];
        pos = camera->pos;
        heroTargetId = g_hero.swing_target_moby;
    } else {
        pos = camera->pos;
        if ((unsigned int)(heroState - 0x23) >= 3)
            goto done;
        trackedId = tracking[2];
        heroTargetId = g_hero.grapple_target;
    }
    if (trackedId != (int)heroTargetId) {
        char *cameraDst = g_camera_l00.previous;
        vec_copy(cameraDst + 0x30, pos);
        vec_copy(cameraDst, camera);
        vec_copy(cameraDst + 0x10, camera->basis[1]);
        vec_copy(cameraDst + 0x20, camera->basis[2]);
        cam_swingshot_init_pal(camera);
        g_camera_l00.blend.orbit.frames = 0x25;
    }
done:
    cam_run_setup_steps_any(camera);
    ResolveCameraMovementCollisions(pos, 0.5f);
    *(int *)((camera->state_buf) + 0x80) = 0;
}
