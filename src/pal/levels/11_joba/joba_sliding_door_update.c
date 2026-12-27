#include "common.h"
#include "missions.h"
#include "game/audio.h"
#include "game/math.h"
#include "vector_math.h"

#include "moby_classes.h"
#include "pvars/joba_sliding_door.h"
#include "structs/moby.h"
#include "structs/voice.h"
extern Moby *g_moby_pool_start_l11[] __attribute__((sda));
extern s32 g_current_map_index[] __attribute__((sda));
extern u8 g_saved_mission_flags[];

/* Slides the object one way while its trigger object is active, then back the other way when it stops, playing a sound while it moves (PAL: 37 frame slide). */
void joba_sliding_door_update_pal(u8 *moby) {
    f32 step[4];
    f32 duration;
    Moby *self = moby;
    JobaSlidingDoorVars *vars = self->pvars;
    Moby *trigger_moby = &g_moby_pool_start_l11[0][vars->linked_moby];
    if (MISSION_IS_DONE_ON(g_current_map_index[0], self->mission)) return;
    if (self->state == 0) {
        if (self->oclass == MOBY_CLASS_JOBA_SLIDING_DOOR) vars->unk_5C |= 1;
        self->state = 1;
    }
    if (self->state == 1) {
        if (IsPointInCuboid(trigger_moby->position, vars->cuboid_index)) {
            self->state = 2;
            if (g_sound_state.voices[vars->sound].moby != self || g_sound_state.voices[vars->sound].state == 0)
                vars->sound = PlayMobySound(0, 4, self);
            vars->delay = 37;
        }
    }
    if (self->state == 2) {
        qcopy(step, self->rot_rows);
        duration = IntToFloat(37);
        duration = vars->distance / duration;
        vec_scale_to_length(step, step, duration);
        FastVecAdd(self->position, self->position, step);
        if (fast_dec_word_timer(&vars->delay)) {
            s32 sound = vars->sound;
            if (sound != -1) {
                if (g_sound_state.voices[sound].moby == self && g_sound_state.voices[sound].state) snd_stop_voice(sound);
            }
            vars->sound = -1;
            self->state = 3;
        }
    }
    if (self->state == 3) {
        if (!IsPointInCuboid(trigger_moby->position, vars->cuboid_index)) {
            if (g_sound_state.voices[vars->sound].moby != self || g_sound_state.voices[vars->sound].state == 0)
                vars->sound = PlayMobySound(0, 4, self);
            self->state = 4;
            vars->delay = 37;
        }
    }
    if (self->state == 4) {
        qcopy(step, self->rot_rows);
        duration = IntToFloat(37);
        duration = vars->distance / duration;
        vec_scale_to_length(step, step, duration);
        FastVecSub(self->position, self->position, step);
        if (fast_dec_word_timer(&vars->delay)) {
            s32 sound = vars->sound;
            if (sound != -1) {
                if (g_sound_state.voices[sound].moby == self && g_sound_state.voices[sound].state) snd_stop_voice(sound);
            }
            vars->sound = -1;
            self->state = 1;
        }
    }
}
