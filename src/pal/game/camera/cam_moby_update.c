#include "common.h"
#include "game/math.h"

#include "structs/moby.h"
extern s8 coll_convert_packed_points_to_vectors(void *, s8 *, s32);
extern int moby_get_joint_matrix(void *, s8 *, s8 *, s16);
extern s32 target_seeker_update_pal(void *);
extern s32 cam_moby_update_colliding_pal(void *);
extern s32 stub_return_one_a(void *);
extern s32 stub_return_one_b(void *);
extern s32 g_game_time;

s32 cam_moby_update_pal(Moby *moby) {
    s8 loc[0x210];
    s8 *vars;
    s32 result;
    u32 sel;
    f32 coord;

    vars = (moby->pvars);
    result = 0;
    sel = (*(u8 *)((s8 *)(vars) + (0x5D)));
    switch (sel) {
    case 0:
    case 2:
        if ((*(u8 *)((s8 *)(vars) + (0x5D))) == 0) {
            (*(s8 *)((s8 *)(vars) + (0x58))) = coll_convert_packed_points_to_vectors(moby, loc, 0x20);
        } else {
            moby_get_joint_matrix(moby, loc + 0x200, loc, (*(s16 *)((s8 *)(vars) + (0x36))));
        }
        (*(s8 **)((s8 *)(vars) + (0x30))) = loc;
        result = target_seeker_update_pal(moby);
        if (!((*(u8 *)((s8 *)(vars) + (0x5C))) == 0 && (g_game_time & 3) != 0)) {
            result = (FastDecTimer(vars + 0x34) != 0) ? 1 : result;
        }
        (*(s8 **)((s8 *)(vars) + (0x30))) = 0;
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
    coord = (moby->position[0]);
    if (coord < 2.0f || coord > 1021.0f) {
        return 1;
    }
    coord = (moby->position[1]);
    if (coord < 2.0f || coord > 1021.0f) {
        return 1;
    }
    coord = (moby->position[2]);
    if (coord < 2.0f || coord > 1021.0f) {
        return 1;
    }
    return result;
}
