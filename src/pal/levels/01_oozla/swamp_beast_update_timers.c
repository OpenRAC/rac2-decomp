#include "common.h"
#include "structs/cuboid.h"
#include "pal_frames.h"
#include "game/math.h"
#include "vector_math.h"

#include "pvars/oozla_swamp_beast.h"
#include "structs/moby.h"
extern void value_set_and_smooth_pal(u8 *, u8 *, s32, s32, f32);

/* Clears the measured 0x350 word when it is set, then draws the new duration
   if the old one is still short. */
void swamp_beast_update_timers_pal(Moby *object) {
    OozlaSwampBeastVars *vars = object->pvars;
    u16 flags;

    if (vars->glow_effect != 0) {
        vars->glow_effect = 0;
        if (vars->timer < 167) {
            vars->timer = PAL_FRAMES(math_random_int_range(300, 360));
        }
    }
    if ((u32)vars->aim.found != 1)
        fast_dec_word_timer(&vars->timer);
    flags = object->state_time;
    if (flags < 65534)
        object->state_time = flags + 1;
    fast_dec_word_timer(&vars->handle);
    fast_dec_word_timer(&vars->timer_334);
    value_set_and_smooth_pal(object, &vars->joint6_turn, 6, 1, 4.0f);
}
