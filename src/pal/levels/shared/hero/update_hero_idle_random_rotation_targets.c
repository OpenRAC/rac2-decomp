#include "common.h"
#include "units.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/math.h"

extern HeroEase g_hero_joint_eases[];

/* Adapted from RAC1's hero_idle_and_animation.c (GPL-3.0).
 * Refreshes four idle rotation targets and copies them to their manipulators.
 */
void UpdateHeroIdleRandomRotationTargets_pal(void) {
    Hero *base = (char *)&g_hero;
    int *q;
    char *g;
    int i, j;
    char *tbl;

    if (base->state.current != HERO_STATE_IDLE) return;
    if (*(unsigned char *)(((int)base->moby) + 0x43) != 0) return;
    q = (int *)base->idle_joint_timers;
    g = base;
    tbl = g_hero_joint_eases;
    for (i = 0; i < 4; i++) {
        char *f;
        if (fast_dec_word_timer(&q[i])) {
            if (i == 0) {
                int *s;
                *(float *)(g + 0x11B8) = math_random_signed_float_range(0.17453295f, 0.52359885f);
                s = (int *)g_hero.idle_joint_timers;
                *s = math_random_int_range(0x3A, 0x7D);
            } else if (i == 1) {
                *(float *)((char *)q - 0x28) = math_random_signed_float_range(0.17453295f, 0.52359885f);
                q[1] = math_random_int_range(0x21, 0x4B);
            } else if (i == 2) {
                *(float *)((char *)q - 0x18) = math_random_signed_float_range(0.26179942f, 0.8726647f);
                q[2] = math_random_int_range(0x21, 0x4B);
            } else {
                float old, nw;
                *(float *)(g + i * 0x10 + 0x11B4) = math_random_float_range(-0.087266475f, 0.52359885f);
                old = *(float *)(g + i * 0x10 + 0x11B8);
                nw = math_random_signed_float_range(DEG(20), DEG(55));
                *(float *)(g + i * 0x10 + 0x11B8) = nw;
                if ((old <= 0 && nw <= 0) || (old >= 0 && nw >= 0))
                    *(float *)(g + i * 0x10 + 0x11B8) = -*(float *)(g + i * 0x10 + 0x11B8);
                q[i] = math_random_int_range(0x1D, 0x3A);
            }
        }
        f = g + i * 0x10;
        j = i + 13;
        base = (char *)(j * 0xB0);
        {
            char *r = tbl + (int)base;
            *(float *)(r + 0x68) = *(float *)(f + 0x11B8);
            *(float *)(r + 0x64) = *(float *)(f + 0x11B4);
        }
    }
}
