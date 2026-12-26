#include "names.h"
/* func_PAL_00331948, the PAL copy of func_0032FDD0: the same C, where the first
 * read is negated only while the byte at D_PAL_001A7ACC is clear. */
#include "common.h"
#include "pvars/timed_ground_actor.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern void vec_clear_128(f32 *v);
extern f32 FastVecLength(f32 *v);
extern f32 g_stick_length;
extern u8 g_pal_enable_flag;

/* Reads the left stick into the vehicle state, clamped to -1..1, and stores its length. */
void pad_read_clamped_stick_pal(Moby *object) {
    Hero *hero;
    Hero *hero2;
    TimedGroundActorVars *vars;
    f32 vec[2];

    vars = object->pvars;
    if (g_pal_enable_flag != 0) {
        hero = &g_hero;
        (vars->stick_x) = (*(f32 *)((char *)hero + (0x1FB0)));
    } else {
        hero = &g_hero;
        (vars->stick_x) = -(*(f32 *)((char *)hero + (0x1FB0)));
    }
    hero2 = &g_hero;
    (vars->stick_y) = -(*(f32 *)((char *)hero2 + (0x1FB4)));
    if ((vars->stick_x) > 1.0f) {
        (vars->stick_x) = 1.0f;
    } else if ((vars->stick_x) < -1.0f) {
        (vars->stick_x) = -1.0f;
    }
    if ((vars->stick_y) > 1.0f) {
        (vars->stick_y) = 1.0f;
    } else if ((vars->stick_y) < -1.0f) {
        (vars->stick_y) = -1.0f;
    }
    vec_clear_128(vec);
    vec[0] = (vars->stick_y);
    vec[1] = (vars->stick_x);
    g_stick_length = FastVecLength(vec);
}
