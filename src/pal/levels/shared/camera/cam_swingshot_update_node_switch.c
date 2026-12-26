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
extern void cam_swingshot_init_pal(char *);
extern void ref_L00_00428F00_00(char *);
extern void ResolveCameraMovementCollisions(char *, float);

/* Restarts the swing shot camera when the hero moves on to a new swing node, then resolves collisions. */
void cam_swingshot_update_node_switch_pal(char *moby)
{
    int *tracking = (int *)(*(char **)(moby + 0x70) + 0xB8);
    int state = g_hero.state.current;
    char *pos;
    int cur_node, hero_node;

    if (state == 0x2B) {
        cur_node = tracking[2];
        pos = moby + 0x30;
        hero_node = (int)g_hero.swing_target_moby;
    } else {
        pos = moby + 0x30;
        if ((unsigned int)(state - 0x23) >= 3)
            goto done;
        cur_node = tracking[2];
        hero_node = (int)g_hero.grapple_target;
    }
    if (cur_node != hero_node) {
        char *dst = g_camera_l00_state.dst;
        *(Q128 *)(dst + 0x30) = *(Q128 *)pos;
        *(Q128 *)dst = *(Q128 *)moby;
        *(Q128 *)(dst + 0x10) = *(Q128 *)(moby + 0x10);
        *(Q128 *)(dst + 0x20) = *(Q128 *)(moby + 0x20);
        cam_swingshot_init_pal(moby);
        g_camera_l00_state.f314 = 0x25;
    }
done:
    ref_L00_00428F00_00(moby);
    ResolveCameraMovementCollisions(pos, 0.5f);
    *(int *)(*(char **)(moby + 0x70) + 0x80) = 0;
}
