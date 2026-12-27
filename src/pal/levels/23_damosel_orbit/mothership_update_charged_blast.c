#include "common.h"
#include "pal_frames.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/math.h"

typedef struct {
    char pad0[0x408];
    int handle;
    char pad40C[0x588 - 0x40C];
    float limit;
    char pad58C[0x5B8 - 0x58C];
    float dist;
    float range;
    float level;
} C0E8State;

extern Moby *g_mothership_boss_moby __attribute__((sda));
extern char *SpawnExplosion(char *, int, int, int, int, int, int, int, float, float, int, int, int, int);

extern int g_charged_blast_timer_l23 __attribute__((sda));
extern int g_charged_blast_timer_max __attribute__((sda));

/* The fields of the level state, the object and the hero this function reads. */

extern int g_charged_blast_saved_value __attribute__((sda));

extern float g_boss_blast_range __attribute__((sda));

extern float g_boss_blast_level_tolerance __attribute__((sda));

extern int g_charged_blast_timer_start __attribute__((sda));

extern int g_charged_blast_fired_flag __attribute__((sda));

extern int g_charged_blast_armed_flag __attribute__((sda));

extern int g_charged_blast_cooldown_frames __attribute__((sda));

extern float g_blast_impulse_length __attribute__((sda));

extern float g_boss_hit_point[4] __attribute__((sda));

extern int g_charged_blast_timer_2_l23;

extern char *SpawnExplosion_pal(char *, int, int, int, int, int, int, int, float, float, int, int, int, int);

extern void cam_play_effect_on_target_pal(void *, int, int, VecQuad *, float *, int);

extern void *slot_effect_create_pal(void *, void *, int, int, int, int, int, int, float, int, int, int, int, int);

/* mothership_update_charged_blast_pal, the PAL copy of mothership_update_charged_blast: the same C, with every timer limit scaled to 50 Hz.
   The two wait extensions scale their sum, and g_charged_blast_timer_l23 is stored before g_charged_blast_armed_flag is cleared. */
/* Charges, fires and cools down the boss blast, and pushes the hero when it lands. (PAL: 50 Hz timings) */
void mothership_update_charged_blast_pal(Moby *boss) {
    C0E8State *state = g_mothership_boss_moby->pvars;
    float impulse[4] __attribute__((aligned(16)));
    VecQuad spawnPos;

    fast_dec_word_timer(&g_charged_blast_timer_2_l23);
    if (boss->state == 0x10 && state->dist < g_boss_blast_range && state->level > state->limit &&
        math_fabs(state->level - state->limit) < g_boss_blast_level_tolerance) {

        if (g_hero.grounded_frames >= 11 && g_charged_blast_timer_l23 == 0) {
            g_charged_blast_fired_flag = 1;
            g_charged_blast_timer_l23 = PAL_FRAMES(g_charged_blast_timer_start);
            if (g_charged_blast_armed_flag != 0) {
                g_charged_blast_timer_l23 = PAL_FRAMES(g_charged_blast_timer_max);
                g_charged_blast_armed_flag = 0;
            }
        }
    }
    if (g_charged_blast_timer_l23 > 0) {
        if (g_charged_blast_timer_l23 == PAL_FRAMES(g_charged_blast_timer_max)) {
            if (g_charged_blast_fired_flag != 0)
                g_charged_blast_timer_2_l23 = 0;
            else
                g_charged_blast_timer_l23 = PAL_FRAMES(g_charged_blast_timer_max + 2);
        } else {

            if (g_hero.air_frames >= 11)
                g_charged_blast_armed_flag = 1;
        }
    }
    if (g_charged_blast_armed_flag != 0 && g_charged_blast_timer_l23 > PAL_FRAMES(g_charged_blast_timer_max)) {

        if (g_hero.grounded_frames >= 11)
            g_charged_blast_timer_l23 = PAL_FRAMES(g_charged_blast_timer_max);
    }

    if (g_hero.grounded_frames != 0 && (int)g_hero.ground_moby == 0)
        g_charged_blast_armed_flag = 0;

    if (g_hero.grounded_frames >= 11 && g_charged_blast_fired_flag == 0 && g_charged_blast_timer_l23 > 0 &&
        g_charged_blast_timer_l23 <= PAL_FRAMES(g_charged_blast_timer_max))
        g_charged_blast_timer_l23 = PAL_FRAMES(g_charged_blast_timer_max + 5);
    if (g_charged_blast_timer_l23 == PAL_FRAMES(g_charged_blast_timer_max)) {
        PlayMobySound(10, 0, boss);
        PlayMobySound(0x11, 0, boss);
    }
    if (g_charged_blast_timer_l23 < 0) {
        g_charged_blast_timer_l23++;
        if (g_charged_blast_timer_2_l23 == 0) {

            if (g_hero.grounded_frames != 0 && state->range < 10.0f && state->level > state->limit) {
                FastVecSub(impulse, (&g_hero.motion), (float *)boss->position);
                vec_scale_to_length(impulse, impulse, 3.0f);
                spawnPos = *(VecQuad *)boss->position;
                impulse[3] = HIT_PUSH_MARK;
                cam_play_effect_on_target_pal(state->handle, 0x10007, 0x46, &spawnPos, impulse, 0);
                g_charged_blast_timer_2_l23 = PAL_FRAMES(g_charged_blast_saved_value);
                SpawnExplosion_pal(g_boss_hit_point, 1, 5, 0x46, 3, 15, 20, 1, 3.0f, 20.0f, 0, 1, 0, 0);
            }
        }
    } else if (g_charged_blast_timer_l23 > 0) {
        fast_dec_word_timer(&g_charged_blast_timer_l23);
        if (g_charged_blast_timer_l23 == 0) {
            state->handle = slot_effect_create_pal(boss->position, boss, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 1.0f, 1, 1, 0, 0, 0x40);
            g_charged_blast_timer_l23 = -PAL_FRAMES(g_charged_blast_cooldown_frames);
            PlayMobySound(7, 0, boss);
            PlayMobySound(12, 0, boss);
            if (state->range < 15.0f && state->level > state->limit) {

                if (g_hero.invulnerable_frames == 0) {
                    FastVecSub(impulse, (&g_hero.motion), (float *)boss->position);
                    vec_scale_to_length(impulse, impulse, g_blast_impulse_length);
                    spawnPos = *(VecQuad *)boss->position;
                    impulse[3] = HIT_PUSH_MARK;
                    cam_play_effect_on_target_pal(boss, 0x10007, 0x46, &spawnPos, impulse, 0);
                    SpawnExplosion_pal(g_boss_hit_point, 1, 5, 0x46, 3, 15, 20, 1, 3.0f, 20.0f, 0, 1, 0, 0);
                }
            }
        }
    }
}

/* Builds the measured vector when the state's first word names the argument, and lays out the call. */
void part_spawn_hit_sparks_l23_pal(Moby *hitMoby) {
    union {
        VecQuad q;
        float f[4];
    } hitOffset;

    if (g_hero.moby == hitMoby) {
        hitOffset.q = 0;
        hitOffset.f[0] = 1.3f;
        hitOffset.f[2] = 4.5f;
        hitOffset.f[3] = 1.0f;
        matrix_mul_vec3(&hitOffset, &hitOffset, hitMoby->rot_rows[0]);
        FastVecAdd(&hitOffset, &hitOffset, g_hero.motion.pos);
        SpawnExplosion(&hitOffset, 0, 10, 10, 10, 25, 30, 0, 3.0f, 20.0f, 0, 1, 0, 0);
    } else {
        SpawnExplosion(hitMoby->position, 0, 25, 20, 20, 15, 25, 1, 1.5f, 20.0f, 0, 0, 0, 0);
    }
    if (hitMoby->oclass != MOBY_CLASS_HOMING_SHOT_4)
        PlayMobySound(3, 0, g_mothership_boss_moby);
}
