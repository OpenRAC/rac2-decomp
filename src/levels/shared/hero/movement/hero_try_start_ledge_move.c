#include "names.h"
/* func_L00_002C8CB0 (348 bytes, 22 places), in its own unit for the approved qcopy helper.
 * The two final transitions are an if/else that joins at one `return 1`: flow puts a
 * `(use (const_int 0))` after the else arm's call, which ends its block, so jump2 cross-jumps
 * only the 0x34 arm into the first transition's call and the 0x32 arm keeps its own call, as
 * retail does. Separate `return 1` statements, or a shared mode variable, merge all three. */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

typedef int Quad __attribute__((mode(TI)));
typedef union { Quad q; float v[4]; } Vector;
extern int g_pad_pressed_flags;
extern int g_hero_ledge_move_flag;
extern s32 hero_l00_set_move_state(int mode, int flag);
extern int CollLine(void *start, void *end, int flags, void *object, int mode);
/* Decides which ledge-grab or climb move the hero starts when close to a ledge, if any. */
int hero_try_start_ledge_move(void)
{
    Hero *pre = &g_hero;
    Hero *base;
    Moby *object;
    Vector start, end;
    if (pre->state.control_mode == HERO_MODE_SWIM) {
        if (pre->water_surface_z + 0.4f < pre->motion.pos[2]) {
            g_hero_ledge_move_flag = 0;
            hero_l00_set_move_state(HERO_STATE_FALL, 1);
            return 1;
        }
    } else if (pre->state.current != HERO_STATE_DROWN && pre->state.current != HERO_STATE_SWIM_HURT) {
        pre->underwater_air = 10000;
    }
    base = &g_hero;
    if (base->dive_lockout != 0)
        goto fail;
    object = base->moby;
    if (*(int *)((u8 *)object->pclass + 0x134) == 0)
        goto fail;
    if (base->state.control_mode != HERO_MODE_WATER_SURFACE)
        goto fail;
    qcopy(&start, base->motion.pos);
    start.v[2] = base->water_surface_z + 0.01f;
    qcopy(&end, &start);
    end.v[2] += 0.3f;
    if (CollLine(&start, &end, 2, object, 0) == 0)
        goto fail;
    if (base->pack_disabled == 0 && (g_pad_pressed_flags & 10) != 0)
        hero_l00_set_move_state(HERO_STATE_HYDRO_PACK_DASH, 1);
    else
        hero_l00_set_move_state(HERO_STATE_SWIM, 1);
    return 1;
fail:
    return 0;
}
