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
    Hero *hero0;
    Hero *hero1;
    Hero *hero2;
    Moby *object;
    int alpha, green_base, red_wave, red, blue, green, green_offset, red_offset, blue_offset, period;
    float normalized, wave, amplitude;
    if (g_cheat_big_head_clank)
        ApproachValue(&g_hero_float_param_l00, 1.8f, 0.05f);
    else
        ApproachValue(&g_hero_float_param_l00, 1.0f, 0.05f);
    hero0 = &g_hero;
    if ((unsigned int)(hero0->vehicle_mode - 1) < 2)
        object = hero0->moby;
    else {
        if (hero0->pack_disabled) return;
        object = hero0->items[3].moby2;
    }
    if (object == 0) return;
    hero1 = &g_hero;
    object->flags |= MOBY_GLOWS;
    alpha = 128;
    green = 136;
    blue = 56;
    if (hero1->health.hp == 1) blue = green;
    period = 92;
    normalized = IntToFloat(period);
    normalized = (float)(g_level_frame_count_l00 % period) / normalized;
    normalized = normalized + normalized;
    normalized = normalized * PI;
    wave = FastSin(normalized + -PI);
    amplitude = wave * 24.0f;
    blue_offset = FloatToInt(amplitude) + 12;
    blue += blue_offset;
    green_base = FloatToInt(wave * 48.0f);
    green_offset = green_base + 24;
    red_wave = FloatToInt(amplitude);
    green = green_base + 160;
    red_offset = red_wave + 12;
    red = red_wave + 76;
    if (hero1->hurt_glow_timer != 0) {
        float blend = 1.0f;
        int max = 33;
        int age = hero1->hurt_glow_timer;
        if (max < age)
            blend = IntToFloat(37 - hero1->hurt_glow_timer) / IntToFloat(4);
        if (hero1->hurt_glow_timer < 17)
            blend = IntToFloat(hero1->hurt_glow_timer) / IntToFloat(17);
        blue -= FloatToInt((float)blue_offset * blend);
        green -= FloatToInt((float)green_offset * blend);
        red -= FloatToInt((float)red_offset * blend);
        blue += FloatToInt(blend * 112.0f);
        green -= FloatToInt(blend * 72.0f);
    }
    {
        int color = (alpha << 24) | (red << 16);
        color |= green << 8;
        color |= blue;
        object->glow_color = color;
    }
    hero2 = &g_hero;
    if (hero2->vehicle_mode != 0 || hero2->state.current == 124) return;
    if (FastDecTimer(&hero2->clank_blink_delay) && object->next_seq == 1) {
        hero2->clank_blink_delay = math_random_int_range(42, 167);
        hero2->clank_blink_phase = 1;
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
