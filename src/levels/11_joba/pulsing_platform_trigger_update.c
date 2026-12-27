#include "common.h"
#include "units.h"
#include "moby_classes.h"
#include "pvars/pulsing_platform_trigger.h"
#include "structs/moby.h"
#include "structs/voice.h"
#include "vector_math.h"
#include "game/audio.h"

extern Moby *g_moby_pool_start_l11;
extern void *g_moby_group_lists_l11[];
extern s32 g_pulsing_platform_trigger_counter __attribute__((sda));

/* Once the linked object is in state 2 and the shared step counter is in phase, moves the object
   through one cycle along its vector from its start position, keeping its sound playing; when its
   trigger value is set, flags the objects of the two listed groups (0xCF5, 0xCF6, 0xD07) and sets
   its own state to 4.
   The two sound lookups are separate values, and the early exits return without stepping the
   shared counter, as retail does. */
void pulsing_platform_trigger_update(u8 *moby_arg) {
    f32 offset[4];
    Moby *moby_table = g_moby_pool_start_l11;
    Moby *self = moby_arg;
    PulsingPlatformTriggerVars *vars = self->pvars;
    Moby *target = (unsigned char *)&moby_table->bsphere[vars->target_index * 64];
    s16 *victims;
    s16 *group_list;
    Moby *victim;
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
        s32 handle;
        *(f32 *)&vars->phase += 0.052359886f;
        vars->wave_phase = FastAddRotations(vars->wave_phase,PER_SEC(DEG(180)));
        handle = vars->handle;
        if (g_sound_state.voices[handle].moby != self || !g_sound_state.voices[handle].state)
            vars->handle = PlayMobySound(0,4,self);
        if (*(f32 *)&vars->phase >= 2 * PI) {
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
                victims = group_list;
                do {
                    victim = &g_moby_pool_start_l11[*victims & 0x7FFF];
                    if ((s8)victim->state >= 0) {
                        s32 kind = victim->oclass;
                        if (kind == MOBY_CLASS_JOBA_TRIBESMAN) victim->behavior = 1;
                        else if (kind == MOBY_CLASS_TRIBE_FIGHTER) victim->behavior = 1;
                        else if (kind == MOBY_CLASS_JOBIAN_SAUR_BEAST) victim->behavior = 1;
                    }
                } while (*victims++ >= 0);
                if (vars->second_group == 255 || (group_list = g_moby_group_lists_l11[vars->second_group]) == 0) {
                    self->state = 4;
                    return;
                }
                victims = group_list;
                do {
                    victim = &g_moby_pool_start_l11[*victims & 0x7FFF];
                    if ((s8)victim->state >= 0) {
                        s32 kind = victim->oclass;
                        if (kind == MOBY_CLASS_JOBIAN_SAUR_BEAST) victim->behavior = 1;
                        else if (kind == MOBY_CLASS_TRIBE_FIGHTER) victim->behavior = 1;
                        else if (kind == MOBY_CLASS_JOBA_TRIBESMAN) victim->behavior = 1;
                    }
                } while (*victims++ >= 0);
                self->state = 4;
            }
            if (++g_pulsing_platform_trigger_counter > 104) g_pulsing_platform_trigger_counter = 0;
        } else g_pulsing_platform_trigger_counter = 0;
    }
}
