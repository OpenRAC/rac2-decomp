#include "include_asm.h"
#include "names.h"

typedef unsigned char u8;
typedef int Quadword __attribute__((mode(TI)));
extern u8 *g_moby_l02_pool;
extern int g_frame_l02_counter;
extern int moby_is_state_at_least_2(u8 *);
extern int math_fast_helper_a(float *, float);
extern void moby_start_idle_anim_variant_pal(u8 *);
extern int flag_set_first_pending(u8 *);
extern int math_random_int_below(int);
extern void anim_start_blended_pal(u8 *, int, int, int);
extern void moby_set_state(u8 *, int, int);
extern float mat_fast_helper_a(float, float);
extern float FastDiffRots(float, float);
extern float FastAddRotations(float, float);
extern float g_wandering_creature_state_2_score __attribute__((sda));
extern float g_wandering_creature_state_3_score __attribute__((sda));
extern float g_wandering_creature_state_1_score __attribute__((sda));
extern int g_wandering_creature_wave_period __attribute__((sda));
extern float g_wandering_creature_wave_angle_window __attribute__((sda));

/* Updates a wandering creature: wakes when near the hero, then idles, walks and turns to face its path. */
void wandering_l02_creature_update_pal(u8 *moby) {
    float bounds[4];
    float center[4];
    int *vars = *(int **)(moby + 0x68);
    u8 *target;
    float fullness, orbit_angle, heading, delta;
    int anim;
    if (!moby_is_state_at_least_2(g_moby_l02_pool + *vars * 0x100)) return;
    *(Quadword *)center = 0;
    center[0] = *(float *)(moby + 0x10);
    center[1] = *(float *)(moby + 0x14);
    center[2] = *(float *)(moby + 0x18);
    center[3] = 5.0f;
    *(Quadword *)bounds = *(Quadword *)center;
    if (math_fast_helper_a(bounds, 255.0f) <= 0) {
        *(unsigned short *)(moby + 0x32) = 0;
        return;
    }
    *(unsigned short *)(moby + 0x32) = 255;
    moby_start_idle_anim_variant_pal(moby);
    target = (u8 *)(*vars * 0x100 + (int)g_moby_l02_pool);
    fullness = *(float *)(*(u8 **)(target + 0x68) + 0x6C);
    switch (moby[0x20]) {
    case 1:
        if (flag_set_first_pending(moby) && moby[0x43] != math_random_int_below(2)) {
            anim = math_random_int_below(2);
            anim_start_blended_pal(moby, anim, 0, 8);
        }
        if (fullness > g_wandering_creature_state_2_score && !math_random_int_below(60)) {
            moby_set_state(moby, 2, -1);
        } else if (fullness < g_wandering_creature_state_3_score && !math_random_int_below(60)) {
            moby_set_state(moby, 3, -1);
        }
        break;
    case 2:
        if (flag_set_first_pending(moby)) {
            if (moby[0x43] != math_random_int_below(2) + 2) {
                anim = math_random_int_below(2);
                anim_start_blended_pal(moby, anim + 2, 0, 8);
            }
            return;
        }
        if (fullness < g_wandering_creature_state_1_score && !math_random_int_below(60)) moby_set_state(moby, 1, -1);
        break;
    case 3:
        orbit_angle = ((float)(g_frame_l02_counter % g_wandering_creature_wave_period) * -6.2831855f) / (float)g_wandering_creature_wave_period + 3.1415927f;
        {
            center[1] = 600.0f;
            center[0] = 500.0f;
            center[2] = 500.0f;
            center[3] = 1.0f;
            delta = *(float *)(moby + 0x10) - center[0];
            heading = mat_fast_helper_a(delta, *(float *)(moby + 0x14) - center[1]);
        }
        if (FastDiffRots(heading, orbit_angle) < g_wandering_creature_wave_angle_window ||
            FastDiffRots(heading, FastAddRotations(orbit_angle, 3.1415927f)) < g_wandering_creature_wave_angle_window) {
            if (moby[0x43] != 4) anim_start_blended_pal(moby, 4, 0, 8);
        } else if ((moby[0x60] & 2) && moby[0x43] != math_random_int_below(2)) {
            anim = math_random_int_below(2);
            anim_start_blended_pal(moby, anim, 0, 8);
        }
        if (fullness > g_wandering_creature_state_1_score && !math_random_int_below(60)) moby_set_state(moby, 1, -1);
        break;
    }
}
