#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
extern int g_oozla_intro_timer SDATA(D_L01_001AEC38);
extern int counter_abs __asm__("D_L01_001AEC38");
extern int active_abs __asm__("D_L01_001B3468");
extern float g_breakable_alpha_check_b __attribute__((sda));
extern float g_breakable_alpha_check_a __attribute__((sda));
extern int g_breakable_active_limit __attribute__((nosda));
extern int g_breakable_count SDATA(D_L01_001B3468);
extern void moby_set_state(char *, int, int);
extern void *moby_get_hit(char *, int, int);
extern void FastVecScale(char *, char *, float);
extern void part_spawn_masked_debris_pal(char *, int, void *, float, float, float, float, int);
extern void part_spawn_scaled_bolts_pal(char *, float, int);
extern int PlayMobySound(int, int, char *);
extern int flag_set_first_pending(char *);
extern void DeleteMoby(char *);
typedef struct { char pad0[0x31]; u8 active; u16 pad32; u16 flags; char pad36[0x62]; int target; } RetiringObject;

/* Breakable object with a timed wind-down: waits for a hit, scatters debris and bolts, then hides and deletes itself after a short count (PAL copy). */
void breakable_object_update_timed_pal(char *arg)
{
    Moby *moby = arg;
    char *vars = *(char **)(arg + 0x68);
    float velocity[4];
    int active_count;

    switch (moby->state) {
    case 0:
        g_oozla_intro_timer = g_oozla_intro_timer + 1;
        moby_set_state(moby, 1, -1);
        return;
    case 1:
        if (moby_get_hit(moby, 0x4010000, 0) != 0 && *(int *)vars == 0) {
            g_oozla_intro_timer = counter_abs - 1;
            moby_set_state(moby, 2, -1);
        }
        moby->hit_slot = MOBY_NO_HIT;
        return;
    case 2:
        FastVecScale((char *)velocity, moby->rot_rows[1], -0.120000005f);
        if (moby->in_view != 0 && g_breakable_alpha_check_a < 0.9f &&
            g_breakable_alpha_check_b < 0.9f && (active_count = g_breakable_count, active_count < g_breakable_active_limit)) {
            part_spawn_masked_debris_pal(moby, 0x3FF, velocity, 1.0f, 3.0f, 2.0f, 4.0f, 0xFF);
        } else {
            part_spawn_masked_debris_pal(moby, 0xF, velocity, 1.0f, 3.0f, 2.0f, 4.0f, 0xFF);
        }
        part_spawn_scaled_bolts_pal(moby, 0.0f, 4);
        PlayMobySound(0, 0, moby);
        moby_set_state(moby, 3, -1);
        return;
    case 3:
        if (flag_set_first_pending(moby) != 0) {
            RetiringObject *retiring = (RetiringObject *)moby;
            unsigned int flags = retiring->flags;
            int count;
            retiring->active = 0;
            retiring->target = 0;
            count = active_abs;
            retiring->flags = flags | 1;
            *(int *)(vars + 4) = 0x64;
            active_abs = count + 1;
        }
        if (fast_dec_word_timer(vars + 4) != 0) {
            g_breakable_count = g_breakable_count - 1;
            DeleteMoby(moby);
        }
        return;
    }
}
