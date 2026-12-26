#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "structs/moby_blocks.h"
#include "structs/hero.h"

extern Hero g_hero;
extern unsigned char g_cheat_big_head_clank;
extern float g_big_head_clank_scale SDATA(D_L00_001A7CF8);
extern int g_frame_l00_counter;
extern VecQuad g_clank_blink_quaternions[4] SDATA(D_L00_001A7E60);
extern VecQuad g_clank_blink_scales[4] SDATA(D_L00_001A7EA0);
extern VecQuad g_clank_blink_translations[4] SDATA(D_L00_001A7EE0);
extern int g_clank_blink_joints[4] SDATA(D_L00_001A7F20);
extern float g_clank_blink_blend_by_frame[22];

/* Update the hero glow and initialize, fade or detach four extra manipulators.
 * Adapted from RAC1's update_hero_glow_and_extra_manipulators
 * (src/overlays/shared/hero_idle_and_animation.c, GPL-3.0).
 */
void UpdateHeroGlowAndExtraManipulators(void) {
    unsigned char *hero0, *hero1, *hero2;
    Moby *object;
    int alpha, green_base, red_wave, red, blue, green, green_offset, red_offset, blue_offset, period;
    float normalized, wave, amplitude;
    if (g_cheat_big_head_clank)
        ApproachValue(&g_big_head_clank_scale, 1.8f, 0.05f);
    else
        ApproachValue(&g_big_head_clank_scale, 1.0f, 0.05f);
    hero0 = (unsigned char *)&g_hero;
    if ((unsigned int)(hero0[0x22B4] - 1) < 2)
        object = *(unsigned char **)(hero0 + 0x2290);
    else {
        if (*(short *)(hero0 + 0x24FC)) return;
        object = *(unsigned char **)(hero0 + 0x1314);
    }
    if (object == 0) return;
    hero1 = (unsigned char *)&g_hero;
    object->flags |= MOBY_GLOWS;
    alpha = 128;
    green = 136;
    blue = 56;
    if (*(int *)(hero1 + 0x24CC) == 1) blue = green;
    period = 110;
    normalized = IntToFloat(period);
    normalized = (float)(g_frame_l00_counter % period) / normalized;
    normalized = normalized + normalized;
    normalized = normalized * 3.1415927f;
    wave = FastSin(normalized + -3.1415927f);
    amplitude = wave * 24.0f;
    blue_offset = FloatToInt(amplitude) + 12;
    blue += blue_offset;
    green_base = FloatToInt(wave * 48.0f);
    green_offset = green_base + 24;
    red_wave = FloatToInt(amplitude);
    green = green_base + 160;
    red_offset = red_wave + 12;
    red = red_wave + 76;
    if (*(short *)(hero1 + 0x20E) != 0) {
        float blend = 1.0f;
        int max = 40;
        int age = *(short *)(hero1 + 0x20E);
        if (max < age)
            blend = IntToFloat(45 - *(short *)(hero1 + 0x20E)) / IntToFloat(5);
        if (*(short *)(hero1 + 0x20E) < 20)
            blend = IntToFloat(*(short *)(hero1 + 0x20E)) / IntToFloat(20);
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
    hero2 = (unsigned char *)&g_hero;
    if (hero2[0x22B4] != 0 || *(int *)(hero2 + 0x2294) == 124) return;
    if (FastDecTimer((short *)(hero2 + 0x118C)) && object->next_seq == 1) {
        *(short *)(hero2 + 0x118C) = math_random_int_range(50, 200);
        *(short *)(hero2 + 0x118E) = 1;
    }
    if (g_hero.clank_blink_phase == 0) return;
    g_hero.clank_blink_phase++;
    if (g_hero.clank_blink_phase > 21) g_hero.clank_blink_phase = 0;
    if (g_hero.clank_blink_phase == 0) {
        int i;
        for (i = 0; i < 4; i++)
            if (g_hero.clank_manipulators[i].attached)
                moby_detach_manipulator((char *)object, (char *)&g_hero.clank_manipulators[i]);
    } else {
        int i, j;
        const VecQuad *scale = g_clank_blink_scales;
        for (i = 0; i < 4; scale++, i++) {
            if (!g_hero.clank_manipulators[i].attached) {
                AttachManipulator(object, g_clank_blink_joints[i], (unsigned char *)&g_hero.clank_manipulators[i]);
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
