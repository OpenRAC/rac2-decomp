#include "common.h"
#include "vector_math.h"
/* effect_spawner_update_l17_pal, the PAL copy of effect_spawner_update_l17: the same C, where the measured
   60.0f frame count becomes the 50 Hz (x * 300.0f + 2.0f) * 0.16666667f. */
#include "pvars/effect_spawner.h"
#include "structs/moby.h"

/* This unit is built with -G8: every body here reaches a global through $gp. */


extern u8 *part_spawn_fading_l17(f32, s32, s32, s32);

extern f32 g_effect_spawner_seconds __attribute__((sda));

/* Counts the record's own timer down once, then hands the sub-object's four packed
   colour bytes and the measured scale to the level's own setter. */
void effect_spawner_update_l17_pal(s32 moby)
{
    Moby *moby_addr = moby;
    EffectSpawnerVars *vars = moby_addr->pvars;
    u32 packed;
    s32 frames;
    f32 scale;

    if (moby_addr->state == 0) {

        moby_addr->update_dist = 0xFF;
        moby_addr->state_time = 1;
        moby_addr->state = 1;
    }
    {
        s32 remaining = (s32)moby_addr->state_time - 1;

        moby_addr->state_time = remaining;
        if ((u16)remaining != 0)
            return;
    }
    packed = vars->alpha << 24;
    packed |= vars->blue << 16;
    packed |= vars->green << 8;
    packed |= vars->red;
    scale = vars->scale * 210000.0f;
    frames = FloatToInt((g_effect_spawner_seconds * 300.0f + 2.0f) * 0.16666667f);
    if (part_spawn_fading_l17(scale, moby_addr, packed, frames) != 0)
        moby_addr->state_time = FloatToInt((g_effect_spawner_seconds * 300.0f + 2.0f) * 0.16666667f);
    else
        moby_addr->state_time = 1;
}
