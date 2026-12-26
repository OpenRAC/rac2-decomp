#include "structs/hero.h"
#include "include_asm.h"
#include "names.h"
typedef int Q128 __attribute__((mode(TI)));


typedef struct {
    char pad0[0x194];
    char *dst;
    char pad198[0x314 - 0x198];
    int f314;
} Ctl;

extern Ctl g_camera_l00_state;
extern void cam_swingshot_init(char *);
extern void ref_L00_00428F00_00(char *); /* func_L00_00428EB0 in most levels */
extern void ResolveCameraMovementCollisions(char *, float);

/* Updates the swingshot camera. If the hero grabs a different node, it saves the old view and restarts the camera setup. */
void cam_swingshot_update_node_switch(char *camera)
{
    int *tracking = (int *)(*(char **)(camera + 0x70) + 0xB8);
    int heroState = g_hero.state.current;
    char *pos;
    int trackedId, heroTargetId;

    if (heroState == HERO_STATE_GRAPPLE_SWING) {
        trackedId = tracking[2];
        pos = camera + 0x30;
        heroTargetId = (int)g_hero.swing_target_moby;
    } else {
        pos = camera + 0x30;
        if ((unsigned int)(heroState - 0x23) >= 3)
            goto done;
        trackedId = tracking[2];
        heroTargetId = (int)g_hero.grapple_target;
    }
    if (trackedId != heroTargetId) {
        char *cameraDst = g_camera_l00_state.dst;
        *(Q128 *)(cameraDst + 0x30) = *(Q128 *)pos;
        *(Q128 *)cameraDst = *(Q128 *)camera;
        *(Q128 *)(cameraDst + 0x10) = *(Q128 *)(camera + 0x10);
        *(Q128 *)(cameraDst + 0x20) = *(Q128 *)(camera + 0x20);
        cam_swingshot_init(camera);
        g_camera_l00_state.f314 = 0x2D;
    }
done:
    ref_L00_00428F00_00(camera);
    ResolveCameraMovementCollisions(pos, 0.5f);
    *(int *)(*(char **)(camera + 0x70) + 0x80) = 0;
}
