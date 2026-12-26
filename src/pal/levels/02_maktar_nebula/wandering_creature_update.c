#include "common.h"
#include "pvars/wandering_creature.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern u8 *g_moby_l02_pool;
extern int g_frame_l02_counter;
extern int moby_is_state_at_least_2(u8 *);
extern int fast_bsphere_check(float *, float);
extern void moby_start_idle_anim_variant_pal(u8 *);
extern int flag_set_first_pending(u8 *);
extern int math_random_int_below(int);
extern void anim_start_blended_pal(u8 *, int, int, int);
extern void moby_set_state(u8 *, int, int);
extern float fast_arc_tan(float, float);
extern float FastDiffRots(float, float);
extern float FastAddRotations(float, float);
extern float g_wandering_creature_state_2_score __attribute__((sda));
extern float g_wandering_creature_state_3_score __attribute__((sda));
extern float g_wandering_creature_state_1_score __attribute__((sda));
extern int g_wandering_creature_wave_period __attribute__((sda));
extern float g_wandering_creature_wave_angle_window __attribute__((sda));

/* Updates a wandering creature: wakes when near the hero, then idles, walks and turns to face its path. */
void wandering_l02_creature_update_pal(Moby *moby) {
    float bounds[4];
    float center[4];
    WanderingCreatureVars *vars = moby->pvars;
    Moby *target;
    float fullness, orbit_angle, heading, delta;
    int anim;
    if (!moby_is_state_at_least_2(g_moby_l02_pool + vars->linked_moby * 0x100)) return;
    *(VecQuad *)center = 0;
    center[0] = moby->position[0];
    center[1] = moby->position[1];
    center[2] = moby->position[2];
    center[3] = 5.0f;
    *(VecQuad *)bounds = *(VecQuad *)center;
    if (fast_bsphere_check(bounds, 255.0f) <= 0) {
        moby->draw_dist = 0;
        return;
    }
    moby->draw_dist = 255;
    moby_start_idle_anim_variant_pal(moby);
    target = (u8 *)(vars->linked_moby * 0x100 + (int)g_moby_l02_pool);
    fullness = *(float *)(target->pvars + 0x6C);
    switch (moby->state) {
    case 1:
        if (flag_set_first_pending(moby) && moby->next_seq != math_random_int_below(2)) {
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
            if (moby->next_seq != math_random_int_below(2) + 2) {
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
            delta = moby->position[0] - center[0];
            heading = fast_arc_tan(delta, moby->position[1] - center[1]);
        }
        if (FastDiffRots(heading, orbit_angle) < g_wandering_creature_wave_angle_window ||
            FastDiffRots(heading, FastAddRotations(orbit_angle, 3.1415927f)) < g_wandering_creature_wave_angle_window) {
            if (moby->next_seq != 4) anim_start_blended_pal(moby, 4, 0, 8);
        } else if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != math_random_int_below(2)) {
            anim = math_random_int_below(2);
            anim_start_blended_pal(moby, anim, 0, 8);
        }
        if (fullness > g_wandering_creature_state_1_score && !math_random_int_below(60)) moby_set_state(moby, 1, -1);
        break;
    }
}
