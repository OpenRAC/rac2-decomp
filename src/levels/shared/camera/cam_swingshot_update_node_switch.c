#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/camera.h"
#include "structs/vector.h"

extern CameraSystem g_camera_l00;
extern void cam_swingshot_init(char *);
extern void ref_L00_00428F00_00(char *); /* cam_run_setup_steps in most levels */
extern void ResolveCameraMovementCollisions(char *, float);

/* Updates the swingshot camera. If the hero grabs a different node, it saves the old view and restarts the camera setup. */
void cam_swingshot_update_node_switch(Camera *camera)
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
        cam_swingshot_init(camera);
        g_camera_l00.blend.orbit.frames = 0x2D;
    }
done:
    ref_L00_00428F00_00(camera);
    ResolveCameraMovementCollisions(pos, 0.5f);
    *(int *)((camera->state_buf) + 0x80) = 0;
}
