#include "common.h"
#include "units.h"
#include "game/moby.h"
#include "game/math.h"
#include "vector_math.h"
#include "structs/moby_blocks.h"
#include "structs/hero.h"

#include "structs/moby.h"
#include "structs/vector.h"
extern unsigned char g_cheat_big_head_clank;
extern float g_hero_float_param_l00 SDATA(D_L00_001A7CF8);
extern int g_level_frame_count_l00;
extern VecQuad g_clank_blink_quaternions[4] SDATA(D_L00_001A7E60);
extern VecQuad g_clank_blink_scales[4] SDATA(D_L00_001A7EA0);
extern VecQuad g_clank_blink_translations[4] SDATA(D_L00_001A7EE0);
extern int g_clank_blink_joints[4] SDATA(D_L00_001A7F20);
extern float g_clank_blink_blend_by_frame[22];

/* Update the hero glow and initialize, fade or detach four extra manipulators.
 * Adapted from RAC1's update_hero_glow_and_extra_manipulators
 * (src/overlays/shared/hero_idle_and_animation.c, GPL-3.0).
 */
void UpdateHeroGlowAndExtraManipulators_pal(void) {
    Hero *hero;
    Hero *g;
    Hero *g2;
    Moby *object;
    int alpha, k, amp_int, red, blue, green, g_wave, r_wave, b_wave, period;
    float normalized, wave, amplitude;
    if (g_cheat_big_head_clank)
        ApproachValue(&g_hero_float_param_l00, 1.8f, 0.05f);
    else
        ApproachValue(&g_hero_float_param_l00, 1.0f, 0.05f);
    hero = &g_hero;
    if ((unsigned int)(hero->vehicle_mode - 1) < 2)
        object = hero->moby;
    else {
        if (hero->pack_disabled) return;
        object = hero->items[3].moby2;
    }
    if (object == 0) return;
    g = &g_hero;
    object->flags |= MOBY_GLOWS;
    alpha = 128;
    green = 136;
    blue = 56;
    if (g->health.hp == 1) blue = green;
    period = 92;
    normalized = IntToFloat(period);
    normalized = (float)(g_level_frame_count_l00 % period) / normalized;
    normalized = normalized + normalized;
    normalized = normalized * PI;
    wave = FastSin(normalized + -PI);
    amplitude = wave * 24.0f;
    b_wave = FloatToInt(amplitude) + 12;
    blue += b_wave;
    k = FloatToInt(wave * 48.0f);
    g_wave = k + 24;
    amp_int = FloatToInt(amplitude);
    green = k + 160;
    r_wave = amp_int + 12;
    red = amp_int + 76;
    if (g->hurt_glow_timer != 0) {
        float blend = 1.0f;
        int max = 33;
        int age = g->hurt_glow_timer;
        if (max < age)
            blend = IntToFloat(37 - g->hurt_glow_timer) / IntToFloat(4);
        if (g->hurt_glow_timer < 17)
            blend = IntToFloat(g->hurt_glow_timer) / IntToFloat(17);
        blue -= FloatToInt((float)b_wave * blend);
        green -= FloatToInt((float)g_wave * blend);
        red -= FloatToInt((float)r_wave * blend);
        blue += FloatToInt(blend * 112.0f);
        green -= FloatToInt(blend * 72.0f);
    }
    {
        int color = (alpha << 24) | (red << 16);
        color |= green << 8;
        color |= blue;
        object->glow_color = color;
    }
    g2 = &g_hero;
    if (g2->vehicle_mode != 0 || g2->state.current == 124) return;
    if (FastDecTimer(&g2->clank_blink_delay) && object->next_seq == 1) {
        g2->clank_blink_delay = math_random_int_range(42, 167);
        g2->clank_blink_phase = 1;
    }
    if (g_hero.clank_blink_phase == 0) return;
    g_hero.clank_blink_phase++;
    if (g_hero.clank_blink_phase > 21) g_hero.clank_blink_phase = 0;
    if (g_hero.clank_blink_phase == 0) {
        int i;
        for (i = 0; i < 4; i++)
            if (g_hero.clank_manipulators[i].attached)
                moby_detach_manipulator(object, &g_hero.clank_manipulators[i]);
    } else {
        int i, j;
        const VecQuad *scale = g_clank_blink_scales;
        for (i = 0; i < 4; scale++, i++) {
            if (!g_hero.clank_manipulators[i].attached) {
                AttachManipulator(object, g_clank_blink_joints[i], &g_hero.clank_manipulators[i]);
                g_hero.clank_manipulators[i].absolute = 1;
                qcopy(&g_hero.clank_manipulators[i].quat.q, &g_clank_blink_quaternions[i]);
                qcopy(&g_hero.clank_manipulators[i].scale.q, scale);
                qcopy(&g_hero.clank_manipulators[i].offset.q, &g_clank_blink_translations[i]);
                FastVecScale(&g_hero.clank_manipulators[i].offset.q, &g_hero.clank_manipulators[i].offset.q, object->scale);
            }
        }
        for (j = 0; j < 4; j++)
            g_hero.clank_manipulators[j].blend = g_clank_blink_blend_by_frame[g_hero.clank_blink_phase];
    }
}
