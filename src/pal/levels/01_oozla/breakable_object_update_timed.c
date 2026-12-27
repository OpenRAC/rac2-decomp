#include "common.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/gameplay.h"

#include "pvars/breakable_object_timed.h"
#include "structs/moby.h"
extern int g_oozla_intro_timer SDATA(D_L01_001AEC38);
extern int counter_abs __asm__("D_L01_001AEC38");
extern int g_breakable_count;
extern float g_frame_time_scale_l01 __attribute__((sda));
extern float g_draw_frame_time_ratio_l01 __attribute__((sda));
extern int g_breakable_active_limit __attribute__((nosda));
extern int g_breakable_count SDATA(D_L01_001B3468);
extern void part_spawn_masked_debris_pal(char *, int, void *, float, float, float, float, int);
extern void part_spawn_scaled_bolts_pal(char *, float, int);

/* Breakable object with a timed wind-down: waits for a hit, scatters debris and bolts, then hides and deletes itself after a short count (PAL copy). */
void breakable_object_update_timed_pal(Moby *moby_arg)
{
    Moby *moby = moby_arg;
    BreakableObjectTimedVars *vars = moby_arg->pvars;
    float offset[4];
    int active_count;

    switch (moby->state) {
    case 0:
        g_oozla_intro_timer = g_oozla_intro_timer + 1;
        moby_set_state(moby, 1, -1);
        return;
    case 1:
        if (moby_get_hit(moby, 0x4010000, 0) != 0 && vars->unbreakable == 0) {
            g_oozla_intro_timer = counter_abs - 1;
            moby_set_state(moby, 2, -1);
        }
        moby->hit_slot = MOBY_NO_HIT;
        return;
    case 2:
        FastVecScale(offset, moby->rot_rows[1], -0.120000005f);
        if (moby->in_view != 0 && g_draw_frame_time_ratio_l01 < 0.9f &&
            g_frame_time_scale_l01 < 0.9f && (active_count = g_breakable_count, active_count < g_breakable_active_limit)) {
            part_spawn_masked_debris_pal(moby, 0x3FF, offset, 1.0f, 3.0f, 2.0f, 4.0f, 0xFF);
        } else {
            part_spawn_masked_debris_pal(moby, 0xF, offset, 1.0f, 3.0f, 2.0f, 4.0f, 0xFF);
        }
        part_spawn_scaled_bolts_pal(moby, 0.0f, 4);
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
            count = g_breakable_count;
            retiring->flags = flags | 1;
            vars->unk_04 = 0x64;
            g_breakable_count = count + 1;
        }
        if (fast_dec_word_timer(&vars->unk_04) != 0) {
            g_breakable_count = g_breakable_count - 1;
            DeleteMoby(moby);
        }
        return;
    }
}
