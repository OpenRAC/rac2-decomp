#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/camera.h"
#include "structs/vector.h"


typedef struct {
    char pad0[0x194];
    char *dst;
    char pad198[0x314 - 0x198];
    int f314;
} Ctl;

extern Ctl g_camera_l00_state;
extern void cam_swingshot_init(char *);
extern void ref_L00_00428F00_00(char *); /* cam_run_setup_steps in most levels */
extern void ResolveCameraMovementCollisions(char *, float);

/* Updates the swingshot camera. If the hero grabs a different node, it saves the old view and restarts the camera setup. */
void cam_swingshot_update_node_switch(Camera *camera)
{
    int *tracking = (int *)(((char *)camera->state_buf) + 0xB8);
    int heroState = g_hero.state.current;
    char *pos;
    int trackedId, heroTargetId;

    if (heroState == HERO_STATE_GRAPPLE_SWING) {
        trackedId = tracking[2];
        pos = camera->pos;
        heroTargetId = (int)g_hero.swing_target_moby;
    } else {
        pos = camera->pos;
        if ((unsigned int)(heroState - 0x23) >= 3)
            goto done;
        trackedId = tracking[2];
        heroTargetId = (int)g_hero.grapple_target;
    }
    if (trackedId != heroTargetId) {
        char *cameraDst = g_camera_l00_state.dst;
        *(VecQuad *)(cameraDst + 0x30) = *(VecQuad *)pos;
        *(VecQuad *)cameraDst = *(VecQuad *)camera;
        *(VecQuad *)(cameraDst + 0x10) = *(VecQuad *)camera->basis[1];
        *(VecQuad *)(cameraDst + 0x20) = *(VecQuad *)camera->basis[2];
        cam_swingshot_init(camera);
        g_camera_l00_state.f314 = 0x2D;
    }
done:
    ref_L00_00428F00_00(camera);
    ResolveCameraMovementCollisions(pos, 0.5f);
    *(int *)(((char *)camera->state_buf) + 0x80) = 0;
}
