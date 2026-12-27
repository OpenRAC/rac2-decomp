#include "common.h"
#include "globals/scene_playback_state.h"
#include "units.h"
#include "vector_math.h"
#include "game/moby.h"
#include "moby_classes.h"
#include "enums/level.h"
#include "globals/tutorial_probe_context.h"
#include "globals/pulsing_glow_record_alt.h"
#include "structs/moby.h"
/* update_moby_pulsing_glow_effects in its own unit (-O2 -G0 -ffunction-sections).
 * Counterpart of RAC1's update_moby_pulsing_glow_effects
 * (src/overlays/shared/hero_idle_and_animation.c, GPL-3.0). As there, the two
 * attachment arms read the same scale through two spellings of one address
 * (RAC1: sound_volume_10 and sound_volume + 0x28), which keeps their calls apart;
 * here the canonical sda name and its SDATA view, both $gp-relative. */
#include "enums/cheat.h"
#include "structs/hero.h"
#include "structs/vector.h"
extern int g_level_frame_count_l00[] __attribute__((sda));
extern int g_current_map_index MACRO_ADDR;
extern ScenePlaybackState g_scene_playback_state_l00;
extern PulsingGlowRecordAlt g_pulsing_glow_record_default_l00 MACRO_ADDR;
extern PulsingGlowRecordAlt g_pulsing_glow_record_alt_l00 MACRO_ADDR;
extern unsigned char g_cheats[] __attribute__((sda));
extern float g_hero_float_param_l00 __attribute__((sda));
extern float g_big_head_clank_scale_gp SDATA(D_L00_001A7CF8);
extern void hero_queue_glow_point(Vec4 *, unsigned int, float, float);

/* Animate the object's glow and bind the appropriate auxiliary joint record. */
void update_moby_pulsing_glow_effects(Moby *object) {
    Vec4 position;
    PulsingGlowRecordAlt *record;
    int red, green, blue, alpha;
    int color;
    int middle;
    int period = 100;
    int kind, emit;
    float wave, denominator, pulse;
    object->flags |= MOBY_GLOWS;
    denominator = IntToFloat(100);
    wave = FastSin((((float)(g_level_frame_count_l00[0] % period) / denominator) * 2.0f) * PI + -PI);
    red = FloatToInt(wave * 24.0f);
    green = FloatToInt(wave * 52.0f);
    blue = FloatToInt(wave * 24.0f);
    middle = (green + 0xA2) << 8;
    color = (blue + 0x4C) << 16;
    color |= 0x80000000;
    color |= middle;
    color |= red + 0x44;
    object->glow_color = color;
    if (object->oclass == 0x1159 /* moby class 4441 */) {
        moby_transform_joint_to_world(object, 6, (char *)&position);
        if (math_fabs(object->position[2] - position.f[2]) > 2.0f)
            hero_queue_glow_point(&position, 0x200000C0, 0.25f, 0.15f);
    } else if (object->oclass == MOBY_CLASS_CLANK) {
        emit = 1;
        if (g_current_map_index == LEVEL_ENDAKO && g_scene_playback_state_l00.selected == 7 && g_scene_playback_state_l00.frame > 0x470)
            emit = 0;
        else if (g_current_map_index == LEVEL_ENDAKO && g_scene_playback_state_l00.selected == 0)
            emit = 0;
        if (emit) {
            moby_transform_joint_to_world(object, 7, (char *)&position);
            g_hero.glow_phase = FastAddRotations(g_hero.glow_phase, DEG_PER_SEC(230));
            pulse = FastSin(g_hero.glow_phase);
            alpha = (unsigned int)FloatToInt((pulse * 0.5f + 0.5f) * 13.0f) + 23;
            alpha <<= 24;
            hero_queue_glow_point(&position, alpha | 0xC0, 0.04f, 0.07f);
        } else object->glow_color = 0x80505050;
    } else if (!(g_current_map_index == LEVEL_ENDAKO && g_scene_playback_state_l00.selected == 7 && g_scene_playback_state_l00.frame > 0x470)) {
        moby_transform_joint_to_world(object, 1, (char *)&position);
        g_hero.glow_phase = FastAddRotations(g_hero.glow_phase, DEG_PER_SEC(230));
        pulse = FastSin(g_hero.glow_phase);
        alpha = (unsigned int)FloatToInt((pulse * 0.5f + 0.5f) * 13.0f) + 23;
        alpha <<= 24;
        hero_queue_glow_point(&position, alpha | 0xC0, 0.04f, 0.07f);
    }
    kind = object->oclass;
    record = &g_pulsing_glow_record_default_l00;
    if (kind == 0x27D) record = &g_pulsing_glow_record_alt_l00;
    if (g_cheats[CHEAT_BIG_HEAD_CLANK] != 0) {
        if (record->initialized == 0) {
            float scale;
            if (kind == 0x27D) {
                AttachManipulator(object, 1, record);
                scale = g_hero_float_param_l00;
            } else {
                AttachManipulator(object, kind == MOBY_CLASS_CLANK ? 5 : 2, record);
                scale = g_big_head_clank_scale_gp;
            }
            record->scale[0] = scale;
            record->scale[1] = scale;
            record->scale[2] = scale;
        }
    }
}
