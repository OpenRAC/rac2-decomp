#include "common.h"
#include "structs/camera.h"
#include "game/hero.h"
#include "game/collision.h"
/* hero_try_start_ledge_move (348 bytes, 22 places), in its own unit for the approved qcopy helper.
 * The two final transitions are an if/else that joins at one `return 1`: flow puts a
 * `(use (const_int 0))` after the else arm's call, which ends its block, so jump2 cross-jumps
 * only the 0x34 arm into the first transition's call and the 0x32 arm keeps its own call, as
 * retail does. Separate `return 1` statements, or a shared mode variable, merge all three. */
#include "structs/pad.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

extern CameraSystem g_camera_l00;
/* Decides which ledge-grab or climb move the hero starts when close to a ledge, if any. */
int hero_try_start_ledge_move(void)
{
    Moby *object;
    Vec4 start, end;
    if (g_hero.state.control_mode == HERO_MODE_SWIM) {
        if (g_hero.water_surface_z + 0.4f < g_hero.motion.pos[2]) {
            g_camera_l00.in_water = 0;
            hero_l00_set_move_state(HERO_STATE_FALL, 1);
            return 1;
        }
    } else if (g_hero.state.current != HERO_STATE_DROWN && g_hero.state.current != HERO_STATE_SWIM_HURT) {
        g_hero.underwater_air = 10000;
    }
    if (g_hero.dive_lockout != 0)
        return 0;
    object = g_hero.moby;
    if (*(int *)((u8 *)object->pclass + 0x134) == 0)
        return 0;
    if (g_hero.state.control_mode != HERO_MODE_WATER_SURFACE)
        return 0;
    qcopy(&start, g_hero.motion.pos);
    start.f[2] = g_hero.water_surface_z + 0.01f;
    qcopy(&end, &start);
    end.f[2] += 0.3f;
    if (CollLine(&start, &end, 2, object, 0) != 0) {
        if (g_hero.pack_disabled == 0 && (g_pad_state.held & (PAD_R2 | PAD_R1)) != 0)
            hero_l00_set_move_state(HERO_STATE_HYDRO_PACK_DASH, 1);
        else
            hero_l00_set_move_state(HERO_STATE_SWIM, 1);
        return 1;
    }
    return 0;
}
