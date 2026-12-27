#include "common.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/audio.h"

#include "pvars/breakable_object.h"
#include "structs/moby.h"

extern s32 g_oozla_intro_timer SDATA(D_L01_001AEC38);
extern s32 D_L01_001AEC38_1 __asm__("D_L01_001AEC38");
extern s32 g_breakable_count SDATA(D_L01_001B3468);
extern s32 D_L01_001B3468_1 __asm__("D_L01_001B3468");
extern float g_draw_frame_time_ratio_l01 __attribute__((sda));
extern float g_frame_time_scale_l01 __attribute__((sda));
extern s32 g_breakable_active_limit __attribute__((sda));
extern Vec4 g_zero_vector_l01 NOT_SDA;
extern void part_spawn_masked_debris_pal(char *, s32, char *, float, float, float, float, s32);
extern void part_spawn_scaled_bolts_pal(char *, s32, float);

/* Basic breakable object: waits for a hit, scatters debris and bolts, then hides and deletes itself after a short count (PAL copy). */
void breakable_object_update_basic_pal(Moby *moby)
{
    BreakableObjectVars *vars = moby->pvars;

    switch (moby->state) {
    case 0:
        D_L01_001B3468_1 = 0;
        g_oozla_intro_timer = g_oozla_intro_timer + 1;
        moby_set_state(moby, 1, -1);
        return;
    case 1:
        if (moby_get_hit(moby, 0x04010000, 0) != 0 && vars->unbreakable == 0) {
            g_oozla_intro_timer = D_L01_001AEC38_1 - 1;
            moby_set_state(moby, 2, -1);
        }
        moby->hit_slot = MOBY_NO_HIT;
        return;
    case 2:
        if (moby->in_view != 0 && g_draw_frame_time_ratio_l01 < 0.9f && g_frame_time_scale_l01 < 0.9f && g_breakable_count < g_breakable_active_limit)
            part_spawn_masked_debris_pal(moby, 0x7F, &g_zero_vector_l01, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF);
        else
            part_spawn_masked_debris_pal(moby, 0xD, &g_zero_vector_l01, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF);
        part_spawn_scaled_bolts_pal(moby, 4, 0.0f);
        PlayMobySound(0, 0, moby);
        moby_set_state(moby, 3, -1);
        return;
    case 3:
        if (flag_set_first_pending(moby) != 0) {
            Moby *retiring = (Moby *)moby;
            unsigned int flags = retiring->flags;
            int count;
            retiring->in_view = 0;
            retiring->collision = 0;
            count = D_L01_001B3468_1;
            retiring->flags = flags | 1;
            vars->timer = 0x64;
            D_L01_001B3468_1 = count + 1;
        }
        if (fast_dec_word_timer(&vars->timer) != 0) {
            g_breakable_count = g_breakable_count - 1;
            DeleteMoby(moby);
        }
        return;
    }
}
