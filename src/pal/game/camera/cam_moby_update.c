#include "common.h"
#include "game/math.h"

#include "structs/moby.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "structs/camera/cam_moby_init_tracking.h"

extern s32 target_seeker_update_pal(void *);
extern s32 cam_moby_update_colliding_pal(void *);
extern s32 stub_return_one_a(void *);
extern s32 stub_return_one_b(void *);
extern s32 g_level_frame_count;

s32 cam_moby_update_pal(Moby *moby) {
    s8 buffer[0x210];
    s8 *vars;
    s32 result;
    u32 cam_mode;
    f32 coord;

    vars = moby->pvars;
    result = 0;
    cam_mode = (*(u8 *)((s8 *)vars + 0x5D));
    switch (cam_mode) {
    case 0:
    case 2:
        if ((*(u8 *)((s8 *)vars + 0x5D)) == 0) {
            (*(s8 *)((s8 *)vars + 0x58)) = coll_convert_packed_points_to_vectors(moby, buffer, 0x20);
        } else {
            moby_get_joint_matrix(moby, buffer + 0x200, buffer, (((CamMobyVars *)(s8 *)vars)->joint));
        }
        (*(s8 **)((s8 *)vars + 0x30)) = buffer;
        result = target_seeker_update_pal(moby);
        if (!((*(u8 *)((s8 *)vars + 0x5C)) == 0 && (g_level_frame_count & 3) != 0)) {
            result = (FastDecTimer(vars + 0x34) != 0) ? 1 : result;
        }
        (*(s8 **)((s8 *)vars + 0x30)) = 0;
        break;

    case 4:
        result = stub_return_one_a(moby);
        break;

    case 5:
        result = stub_return_one_b(moby);
        break;

    case 1:
    case 3:
        result = cam_moby_update_colliding_pal(moby);
        result = (FastDecTimer(vars + 0x34) != 0) ? 1 : result;
        break;
    }
    coord = moby->position[0];
    if (coord < 2.0f || coord > 1021.0f) {
        return 1;
    }
    coord = moby->position[1];
    if (coord < 2.0f || coord > 1021.0f) {
        return 1;
    }
    coord = moby->position[2];
    if (coord < 2.0f || coord > 1021.0f) {
        return 1;
    }
    return result;
}
