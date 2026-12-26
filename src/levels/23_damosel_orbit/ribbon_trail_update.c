#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct RibbonTrailVars {
    /* 0x00 */ u8 pad_00[0x24];
    /* 0x24 */ void *unk_24;
    /* 0x28 */ u8 pad_28[0x4];
    /* 0x2C */ s32 timer;
} RibbonTrailVars;

/* func_L23_00425848 is a unit of its own: it needs the opt-in quadword-copy profile and its
   scheduling barrier (-frac2-qcopy -frac2-qcopy-barrier, config/cflags.txt), which give retail's grouped `lq`/`sq`
   with register addresses and keep the instructions around the copy on their own side of it. */




typedef int TI128 __attribute__((mode(TI)));

extern void gravity_get_up_direction(void *, void *, s32);

extern s32 math_random_int_below(s32);

extern void trail_build_curve_points(u8 *);

extern void gfx_add_draw_callback_third(void *, void *);

extern void trail_draw_ribbon(u8 *);

extern void DeleteMoby(u8 *);

extern s32 fast_dec_word_timer(void *);

/* keeps the object's position vector in step with its owner's, runs the state it is in (0: arm
   the object, 1: refresh and re-register), and destroys it when it leaves the 2.0..1021.0 box or
   when its payload has no timer; otherwise it counts one more frame */
/* Per-frame update of a ribbon trail. It follows its start point, redraws the ribbon, and
   removes itself when it leaves the level or runs out of time. */
void ribbon_trail_update(Moby *obj) {
    TI128 loc[3];
    RibbonTrailVars *vars = obj->pvars;
    TI128 *pos = (TI128 *)obj->position;

    *pos = *((TI128 *)vars->unk_24);
    loc[0] = *pos;
    gravity_get_up_direction(pos, &loc[1], 1);
    loc[2] = *pos;
    switch (obj->state) {
    case 0:
        obj->state = 1;
        obj->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
        obj->state_time = math_random_int_below(0xFFFF);
        break;
    case 1:
        trail_build_curve_points(obj);
        gfx_add_draw_callback_third((void *)trail_draw_ribbon, obj);
        break;
    }
    if (obj->position[0] < 2.0f || obj->position[0] > 1021.0f
        || obj->position[1] < 2.0f || obj->position[1] > 1021.0f
        || obj->position[2] < 2.0f || obj->position[2] > 1021.0f
        || vars->timer == 0) {
        DeleteMoby(obj);
    } else {
        u16 *cp = (u16 *)&obj->state_time;
        *cp = *cp + 1;
        if (*cp > 0xFFFE) {
            *cp = 0;
        }
        if (vars->timer != -1) {
            fast_dec_word_timer(&vars->timer);
        }
    }
}
