#include "common.h"
#include "units.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/math.h"
extern HeroEase g_hero_joint_eases[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x64];
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ f32 unk_68;
} UpdateHeroIdleRandomJointEntry;

typedef struct {
    /* 0x000 */ u8 pad_000[0x11B4];
    /* 0x11B4 */ f32 unk_11B4;
    /* 0x11B8 */ f32 unk_11B8;
} UpdateHeroIdleRandomTargetBase;

/* Adapted from RAC1's hero_idle_and_animation.c (GPL-3.0).
 * Refreshes four idle rotation targets and copies them to their manipulators.
 */
/* Picks new random turn targets for four idle body parts when their timers run out, then applies them. */
void UpdateHeroIdleRandomRotationTargets(void) {
    Hero *base = (char *)&g_hero;
    int *timers;
    char *heroBase;
    int i, jointIndex;
    char *jointTable;

    if (base->state.current != HERO_STATE_IDLE) return;
    if (base->moby->next_seq != 0) return;
    timers = (int *)base->idle_joint_timers;
    heroBase = base;
    jointTable = g_hero_joint_eases;
    for (i = 0; i < 4; i++) {
        UpdateHeroIdleRandomTargetBase *targetBase;
        if (fast_dec_word_timer(&timers[i])) {
            if (i == 0) {
                int *firstTimer;
                *(float *)(heroBase + 0x11B8) = math_random_signed_float_range(0.17453295f, 0.52359885f);
                firstTimer = (int *)g_hero.idle_joint_timers;
                *firstTimer = math_random_int_range(0x46, 0x96);
            } else if (i == 1) {
                *(float *)((char *)timers - 0x28) = math_random_signed_float_range(0.17453295f, 0.52359885f);
                timers[1] = math_random_int_range(0x28, 0x5A);
            } else if (i == 2) {
                *(float *)((char *)timers - 0x18) = math_random_signed_float_range(0.26179942f, 0.8726647f);
                timers[2] = math_random_int_range(0x28, 0x5A);
            } else {
                float oldValue, newValue;
                *(float *)(heroBase + i * 0x10 + 0x11B4) = math_random_float_range(-0.087266475f, 0.52359885f);
                oldValue = *(float *)(heroBase + i * 0x10 + 0x11B8);
                newValue = math_random_signed_float_range(DEG(20), DEG(55));
                *(float *)(heroBase + i * 0x10 + 0x11B8) = newValue;
                if ((oldValue <= 0 && newValue <= 0) || (oldValue >= 0 && newValue >= 0))
                    *(float *)(heroBase + i * 0x10 + 0x11B8) = -*(float *)(heroBase + i * 0x10 + 0x11B8);
                timers[i] = math_random_int_range(0x23, 0x46);
            }
        }
        targetBase = heroBase + i * 0x10;
        jointIndex = i + 13;
        base = (char *)(jointIndex * 0xB0);
        {
            UpdateHeroIdleRandomJointEntry *jointEntry = jointTable + (int)base;
            jointEntry->unk_68 = targetBase->unk_11B8;
            jointEntry->unk_64 = targetBase->unk_11B4;
        }
    }
}
