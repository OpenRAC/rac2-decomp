#include "names.h"

typedef unsigned char u8;
typedef int Quadword __attribute__((mode(TI)));
extern u8 *g_moby_l02_pool;
extern int g_frame_l02_counter;
extern int g_level_l02_int_param __attribute__((sda));
extern float g_level_float_param_a __attribute__((sda));
extern float g_level_float_param_b __attribute__((sda));
extern float g_level_float_param_c __attribute__((sda));
extern float g_level_float_param_d __attribute__((sda));
extern int moby_is_state_at_least_2(u8 *);
extern int math_fast_helper_a(float *, float);
extern void moby_start_idle_anim_variant(u8 *);
extern int flag_set_first_pending(u8 *);
extern int math_random_int_below(int);
extern void anim_start_blended(u8 *, int, int, int);
extern void moby_set_state(u8 *, int, int);
extern float mat_fast_helper_a(float, float);
extern float FastDiffRots(float, float);
extern float FastAddRotations(float, float);

/* Hand-adapted from func_L11_00474920. */
extern float g_wandering_creature_state_2_score __attribute__((sda));
extern float g_wandering_creature_state_3_score __attribute__((sda));
extern float g_wandering_creature_state_1_score __attribute__((sda));
extern int g_wandering_creature_wave_period __attribute__((sda));
extern float g_wandering_creature_wave_angle_window __attribute__((sda));
/* Picks a moby's animation and state (1, 2 or 3) from the score at +0x6C of the arena controller
   its pvars name, probably how excited a spectator is. In state 3 it plays animation 4 while its
   direction from the point (500, 600) lines up with an angle that turns with the frame counter,
   probably a crowd wave. */
void wandering_l02_creature_update(u8 *moby) {
    float sphere[4];
    float point[4];
    int *state = *(int **)(moby + 0x68);
    u8 *controller;
    float excitement, wave_angle, moby_angle, dx;
    int animation;
    if (!moby_is_state_at_least_2(g_moby_l02_pool + *state * 0x100)) return;
    *(Quadword *)point = 0;
    point[0] = *(float *)(moby + 0x10);
    point[1] = *(float *)(moby + 0x14);
    point[2] = *(float *)(moby + 0x18);
    point[3] = 5.0f;
    *(Quadword *)sphere = *(Quadword *)point;
    if (math_fast_helper_a(sphere, 255.0f) <= 0) {
        *(unsigned short *)(moby + 0x32) = 0;
        return;
    }
    *(unsigned short *)(moby + 0x32) = 255;
    moby_start_idle_anim_variant(moby);
    controller = (u8 *)(*state * 0x100 + (int)g_moby_l02_pool);
    excitement = *(float *)(*(u8 **)(controller + 0x68) + 0x6C);
    switch (moby[0x20]) {
    case 1:
        if (flag_set_first_pending(moby) && moby[0x43] != math_random_int_below(2)) {
            animation = math_random_int_below(2);
            anim_start_blended(moby, animation, 0, 10);
        }
        if (excitement > g_wandering_creature_state_2_score && !math_random_int_below(60)) {
            moby_set_state(moby, 2, -1);
        } else if (excitement < g_wandering_creature_state_3_score && !math_random_int_below(60)) {
            moby_set_state(moby, 3, -1);
        }
        break;
    case 2:
        if (flag_set_first_pending(moby)) {
            if (moby[0x43] != math_random_int_below(2) + 2) {
                animation = math_random_int_below(2);
                anim_start_blended(moby, animation + 2, 0, 10);
            }
            return;
        }
        if (excitement < g_wandering_creature_state_1_score && !math_random_int_below(60)) moby_set_state(moby, 1, -1);
        break;
    case 3:
        wave_angle = ((float)(g_frame_l02_counter % g_wandering_creature_wave_period) * -6.2831855f) / (float)g_wandering_creature_wave_period + 3.1415927f;
        {
            point[1] = 600.0f;
            point[0] = 500.0f;
            point[2] = 500.0f;
            point[3] = 1.0f;
            dx = *(float *)(moby + 0x10) - point[0];
            moby_angle = mat_fast_helper_a(dx, *(float *)(moby + 0x14) - point[1]);
        }
        if (FastDiffRots(moby_angle, wave_angle) < g_wandering_creature_wave_angle_window ||
            FastDiffRots(moby_angle, FastAddRotations(wave_angle, 3.1415927f)) < g_wandering_creature_wave_angle_window) {
            if (moby[0x43] != 4) anim_start_blended(moby, 4, 0, 10);
        } else if ((moby[0x60] & 2) && moby[0x43] != math_random_int_below(2)) {
            animation = math_random_int_below(2);
            anim_start_blended(moby, animation, 0, 10);
        }
        if (excitement > g_wandering_creature_state_1_score && !math_random_int_below(60)) moby_set_state(moby, 1, -1);
        break;
    }
}
