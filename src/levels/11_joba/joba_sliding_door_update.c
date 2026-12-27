#include "common.h"
#include "missions.h"
#include "moby_classes.h"
#include "pvars/joba_sliding_door.h"
#include "structs/moby.h"
#include "structs/voice.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/math.h"
extern Moby *g_moby_pool_start_l11[] __attribute__((sda));
extern s32 g_current_map_index[] __attribute__((sda));
extern u8 g_saved_mission_flags[];
/* Slides the object one way while its trigger object is active, then back the other way when it stops, playing a sound while it moves. */
void joba_sliding_door_update(u8 *moby_arg) {
    f32 step[4];
    f32 duration;
    Moby *moby = moby_arg;
    JobaSlidingDoorVars *vars = moby->pvars;
    Moby *trigger_moby = &g_moby_pool_start_l11[0][vars->linked_moby];
    if (MISSION_IS_DONE_ON(g_current_map_index[0], moby->mission)) return;
    if (moby->state == 0) {
        if (moby->oclass == MOBY_CLASS_JOBA_SLIDING_DOOR) vars->unk_5C |= 1;
        moby->state = 1;
    }
    if (moby->state == 1) {
        if (IsPointInCuboid(trigger_moby->position, vars->cuboid_index)) {
            moby->state = 2;
            if (g_sound_state.voices[vars->sound].moby != moby || g_sound_state.voices[vars->sound].state == 0)
                vars->sound = PlayMobySound(0, 4, moby);
            vars->delay = 45;
        }
    }
    if (moby->state == 2) {
        qcopy(step, moby->rot_rows);
        duration = IntToFloat(45);
        duration = vars->distance / duration;
        vec_scale_to_length(step, step, duration);
        FastVecAdd(moby->position, moby->position, step);
        if (fast_dec_word_timer(&vars->delay)) {
            s32 sound = vars->sound;
            if (sound != -1) {
                if (g_sound_state.voices[sound].moby == moby && g_sound_state.voices[sound].state) snd_stop_voice(sound);
            }
            vars->sound = -1;
            moby->state = 3;
        }
    }
    if (moby->state == 3) {
        if (!IsPointInCuboid(trigger_moby->position, vars->cuboid_index)) {
            if (g_sound_state.voices[vars->sound].moby != moby || g_sound_state.voices[vars->sound].state == 0)
                vars->sound = PlayMobySound(0, 4, moby);
            moby->state = 4;
            vars->delay = 45;
        }
    }
    if (moby->state == 4) {
        qcopy(step, moby->rot_rows);
        duration = IntToFloat(45);
        duration = vars->distance / duration;
        vec_scale_to_length(step, step, duration);
        FastVecSub(moby->position, moby->position, step);
        if (fast_dec_word_timer(&vars->delay)) {
            s32 sound = vars->sound;
            if (sound != -1) {
                if (g_sound_state.voices[sound].moby == moby && g_sound_state.voices[sound].state) snd_stop_voice(sound);
            }
            vars->sound = -1;
            moby->state = 1;
        }
    }
}
