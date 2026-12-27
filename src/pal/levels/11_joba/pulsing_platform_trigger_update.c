#include "common.h"
#include "pal_units.h"
#include "game/audio.h"
#include "game/math.h"
#include "vector_math.h"

#include "moby_classes.h"
#include "pvars/pulsing_platform_trigger.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/voice.h"

/* The private data of the object, as far as this file uses it. */
typedef struct JobaSubtitleTriggersUpdateVars {
    /* 0x00 */ s32 cuboid_index;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 timer_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 timer_10;
} JobaSubtitleTriggersUpdateVars;

extern Moby *g_moby_pool_start_l11;
extern void *g_moby_group_lists_l11[];
extern s32 g_pulsing_platform_trigger_counter __attribute__((sda));

/* Once the linked object is in state 2 and the shared step counter is in phase, moves the object
   through one cycle along its vector from its start position, keeping its sound playing; when its
   trigger value is set, flags the objects of the two listed groups (0xCF5, 0xCF6, 0xD07) and sets
   its own state to 4.
   The two sound lookups are separate values, and the early exits return without stepping the
   shared counter, as retail does. */
void pulsing_platform_trigger_update_pal(u8 *moby) {
    f32 offset[4];
    Moby *base = g_moby_pool_start_l11;
    Moby *self = moby;
    PulsingPlatformTriggerVars *vars = self->pvars;
    Moby *target = (unsigned char *)&base->bsphere[vars->target_index * 64];
    s16 *member_id;
    s16 *group_list;
    Moby *member;
    switch (self->state) {
    case 0:
        self->state = 1;
        vars->wave_phase = PI;
        vars->phase = 0;
        g_pulsing_platform_trigger_counter = 0;
        qcopy(vars->home,self->position);
        vars->was_triggered = 0;
        /* fall through */
    case 1:
        if (vars->has_target && target->state == 2 &&
            g_pulsing_platform_trigger_counter == FloatToInt(vars->start_delay*15.0f)) {
            self->state = 2;
            vars->wave_phase = PI;
            vars->phase = 0;
        }
        break;
    case 2: {
        s32 sound_handle;
        *(f32 *)&vars->phase += 0.062831864f;
        vars->wave_phase = FastAddRotations(vars->wave_phase,PAL_SPEED(PER_SEC(DEG(180))));
        sound_handle = vars->handle;
        if (g_sound_state.voices[sound_handle].moby != self || !g_sound_state.voices[sound_handle].state)
            vars->handle = PlayMobySound(0,4,self);
        if (*(f32 *)&vars->phase >= (2 * PI)) {
            if (target->state != 2) {
                self->state = 1;
                if (vars->handle != -1) {
                    if (g_sound_state.voices[vars->handle].moby == self && g_sound_state.voices[vars->handle].state)
                        snd_stop_voice(vars->handle);
                }
                vars->handle = -1;
            }
            vars->phase = 0;
            vars->wave_phase = PI;
            qcopy(self->position,vars->home);
        } else {
            vec_scale_to_length(offset,self->rot_rows[1],-(FastCos(vars->wave_phase)+1.0f)*2.2f);
            FastVecAdd(self->position,offset,vars->home);
        }
        break;
    }
    }
    if (vars->start_delay == 1337.0f) {
        if (target->state == 2) {
            if (vars->was_triggered == 0) {
                vars->was_triggered = 1;
                if (vars->first_group == 255 || (group_list = g_moby_group_lists_l11[vars->first_group]) == 0) {
                    self->state = 4;
                    return;
                }
                member_id = group_list;
                do {
                    member = &g_moby_pool_start_l11[*member_id & 0x7FFF];
                    if ((s8)member->state >= 0) {
                        s32 member_class = member->oclass;
                        if (member_class == MOBY_CLASS_JOBA_TRIBESMAN) member->behavior = 1;
                        else if (member_class == MOBY_CLASS_TRIBE_FIGHTER) member->behavior = 1;
                        else if (member_class == MOBY_CLASS_JOBIAN_SAUR_BEAST) member->behavior = 1;
                    }
                } while (*member_id++ >= 0);
                if (vars->second_group == 255 || (group_list = g_moby_group_lists_l11[vars->second_group]) == 0) {
                    self->state = 4;
                    return;
                }
                member_id = group_list;
                do {
                    member = &g_moby_pool_start_l11[*member_id & 0x7FFF];
                    if ((s8)member->state >= 0) {
                        s32 member_class = member->oclass;
                        if (member_class == MOBY_CLASS_JOBIAN_SAUR_BEAST) member->behavior = 1;
                        else if (member_class == MOBY_CLASS_TRIBE_FIGHTER) member->behavior = 1;
                        else if (member_class == MOBY_CLASS_JOBA_TRIBESMAN) member->behavior = 1;
                    }
                } while (*member_id++ >= 0);
                self->state = 4;
            }
            if (++g_pulsing_platform_trigger_counter > 104) g_pulsing_platform_trigger_counter = 0;
        } else g_pulsing_platform_trigger_counter = 0;
    }
}

extern void trigger_subtitle_in_cuboid_pal(s32, s32, s32, s32, s32);
extern s32 subtitle_request_voice_line_pal(s32, s32);
extern u16 g_level_id_word NOT_SDA;
extern u16 g_level_flag_word NOT_SDA;
extern u16 g_arena_flag_word NOT_SDA;
extern s32 g_level_frame_count_l11 __attribute__((sda));
extern u8 g_inventory_have_flags[0x38] __attribute__((sda));
extern s32 g_arena_active_l11[] __attribute__((sda));

/* Queues Joba subtitles when inventory and cuboid gates permit, with retry timers. */
void joba_subtitle_triggers_update_pal(Moby *object) {
    JobaSubtitleTriggersUpdateVars *state = object->pvars;

    if (object->state == 0) {
        object->state = 1;
        object->update_dist = 0xFF;
        state->timer_08 = 0x15E;
        state->timer_10 = 0xFA;
    }
    if (object->state != 1) {
        return;
    }
    if (g_inventory_have_flags[0]) {
        trigger_subtitle_in_cuboid_pal(0x9FF, 0x56, 3, state->unk_04, -1);
    }
    if (g_arena_active_l11[0] != 0 && g_level_frame_count_l11 >= 3) {
        g_level_id_word = 0xFFFF;
    }
    if (IsPointInCuboid(g_hero.motion.pos, state->cuboid_index) != 0) {
        if (fast_dec_word_timer(&state->timer_08) != 0) {
            if (g_level_flag_word == 0) {
                subtitle_request_voice_line_pal(0xA00, 0x57);
                state->timer_08 = 0x15E;
            }
        }
    }
    if (g_inventory_have_flags[0x2E]) {
        trigger_subtitle_in_cuboid_pal(0xA03, 0x5A, 0, state->unk_0C, -1);
    }
    if (g_inventory_have_flags[0xB]) {
        if (g_arena_flag_word == 0) {
            if (fast_dec_word_timer(&state->timer_10) != 0) {
                subtitle_request_voice_line_pal(0xA3D, 0x94);
            }
        }
    }
}
