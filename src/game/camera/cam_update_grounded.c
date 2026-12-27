#include "common.h"
#include "structs/collision.h"
#include "structs/camera.h"
#include "enums/game_mode.h"
#include "game/gameplay.h"
#include "game/collision.h"

typedef struct { u8 pad00[0x86]; s16 state; } MobyView;

extern CameraSystem g_camera;
extern s32 g_current_game_mode __attribute__((sda));
extern CollisionHit g_collision_hit;

/* Probe down from the camera target for up to six hits; grounded when a floor is within reach. */
void cam_update_grounded(void)
{
    f32 top[4] __attribute__((aligned(16)));
    f32 bottom[4] __attribute__((aligned(16)));
    int i;

    if (((MobyView *)g_camera.current)->state == 6 || g_current_game_mode != GAME_MODE_PLAY) {
        g_camera.in_water = 0;
        return;
    }
    qcopy(top, g_camera.pos);
    qcopy(bottom, g_camera.pos);
    top[2] += 0.75f;
    bottom[2] -= 0.75f;
    for (i = 0; i < 6 && CollLine(top, bottom, 0x12, 0, 0); i++) {
        if (GetCollHitMaterial() == 0) {
            f32 floor_height = coll_get_ground_height_at_position(g_collision_hit.point.f, 0) + 0.04f;
            if (g_camera.pos[2] < floor_height) {
                g_camera.in_water = 1;
            } else {
                g_camera.in_water = 0;
            }
            return;
        }
        qcopy(top, g_collision_hit.point.f);
        top[2] -= 0.01f;
    }
}
