#include "common.h"
#include "pvars/triggered_mover.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/math.h"

typedef struct { char data[256]; } L04MoverTrigger;
extern L04MoverTrigger *g_moby_pool_start_l04[] __attribute__((sda));
/* Moves the object to a target point when triggered, plays a sound while it moves, then moves it back to where it started. */
void triggered_l04_mover_update(Moby *moby)
{
    float delta[4], step[4];
    TriggeredMoverVars *vars = moby->pvars;
    switch ((unsigned char)(s8)moby->state) {
    case 0:
        vars->target = (char *)&g_moby_pool_start_l04[0][vars->first_target];
        moby->state = 1;
        qcopy(vars->start_position,moby->position);
        vars->last_goal=340.57f;
        vars->unk_24=219.92f;
        vars->base_z=moby->position[2];
        vars->sound=-1;
        break;
    case 1:
        if (flag_is_third_pending_set(vars->target) && fast_dec_word_timer((char *)vars+8)) {
            moby->state=3;
            vars->target=(char *)&g_moby_pool_start_l04[0][vars->second_target];
        }
        break;
    case 3: {
        FastVecSub(delta,&vars->last_goal,moby->position);
        vec_scale_to_length(step,delta,0.07f);
        FastVecAdd(moby->position,moby->position,step);
        if (vars->mode==1) {
            VoicePoolRow *sound = VOICE_ROW(vars->sound);
            if ((char *)sound->voice.moby!=moby || !sound->voice.state)
                vars->sound=PlayMobySound(0,4,moby);
        }
        if (vec_distance_xy(moby->position,&vars->last_goal)<0.4f) {
            moby->state=2;
            if (vars->mode==1) {
                PlayMobySound(1,0,moby);
                if (vars->sound!=-1) {
                    VoicePoolRow *sound = VOICE_ROW(vars->sound);
                    if ((char *)sound->voice.moby==moby && sound->voice.state) snd_stop_voice(vars->sound);
                }
                vars->sound=-1;
            }
        }
        break;
    }
    case 2:
        if (flag_is_third_pending_set(vars->target)) {
            moby->flags&=~(MOBY_HIDDEN | MOBY_NO_ANIM);
            moby->collision=moby->pclass->collision;
            moby->state=4;
        }
        break;
    case 4: {
        FastVecSub(delta,vars->start_position,moby->position);
        vec_scale_to_length(step,delta,0.07f);
        FastVecAdd(moby->position,moby->position,step);
        if (vars->mode==1) {
            VoicePoolRow *sound = VOICE_ROW(vars->sound);
            if ((char *)sound->voice.moby!=moby || !sound->voice.state)
                vars->sound=PlayMobySound(0,4,moby);
        }
        if (vec_distance_xy(moby->position,vars->start_position)<0.1f) {
            qcopy(moby->position,vars->start_position);
            moby->state=5;
            if (vars->mode==1) {
                PlayMobySound(1,0,moby);
                if (vars->sound!=-1) {
                    VoicePoolRow *sound = VOICE_ROW(vars->sound);
                    if ((char *)sound->voice.moby==moby && sound->voice.state) snd_stop_voice(vars->sound);
                }
                vars->sound=-1;
            }
        }
        break;
    }
    }
}
