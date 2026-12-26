#include "names.h"
/* func_PAL_L17_003D0990, the PAL copy of func_L17_003CC6A8: the same C, where the measured
   60.0f frame count becomes the 50 Hz (x * 300.0f + 2.0f) * 0.16666667f. */
#include "common.h"
#include "pvars/effect_spawner.h"
#include "structs/moby.h"

/* This unit is built with -G8: every body here reaches a global through $gp. */

extern int FloatToInt(f32);

extern u8 *part_l17_spawn_fading(f32, s32, s32, s32);

extern f32 g_effect_spawner_seconds __attribute__((sda));

/* Counts the record's own timer down once, then hands the sub-object's four packed
   colour bytes and the measured scale to the level's own setter. */
void effect_l17_spawner_update_pal(s32 moby_ref)
{
    Moby *obj = moby_ref;
    EffectSpawnerVars *p = obj->pvars;
    u32 packed;
    s32 r;
    f32 scale;

    if (obj->state == 0) {
        u8 one = 1;

        obj->update_dist = 0xFF;
        obj->state_time = one;
        obj->state = one;
    }
    {
        s32 v = (s32)obj->state_time - 1;

        obj->state_time = v;
        if ((u16)v != 0)
            return;
    }
    packed = p->unk_0C << 24;
    packed |= p->unk_08 << 16;
    packed |= p->unk_04 << 8;
    packed |= p->unk_00;
    scale = p->unk_10 * 210000.0f;
    r = FloatToInt((g_effect_spawner_seconds * 300.0f + 2.0f) * 0.16666667f);
    if (part_l17_spawn_fading(scale, obj, packed, r) != 0)
        obj->state_time = FloatToInt((g_effect_spawner_seconds * 300.0f + 2.0f) * 0.16666667f);
    else
        obj->state_time = 1;
}
