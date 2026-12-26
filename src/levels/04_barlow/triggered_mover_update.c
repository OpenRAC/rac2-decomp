#include "common.h"
#include "pvars/triggered_mover.h"
#include "structs/voice.h"
#include "structs/moby.h"

extern SoundVoices g_sound_state;
extern void func_00382AF8(int);
extern float func_0030EFA8(void *,void *);
typedef struct { char data[256]; } L04MoverTrigger;
extern L04MoverTrigger *g_moby_l04_pool[] __attribute__((sda));
extern int func_0034C4C8(void *);
extern int func_0030E9D8(void *);
extern void func_0030EDC8(void *, void *, void *);
extern void func_0030F090(void *, void *, float);
extern void func_0030ED98(void *, void *, void *);
extern int func_00382DF8(int, int, void *);
/* Moves the object to a target point when triggered, plays a sound while it moves, then moves it back to where it started. */
void triggered_l04_mover_update(Moby *moby)
{
    float delta[4], step[4];
    TriggeredMoverVars *vars = moby->pvars;
    switch ((unsigned char)(s8)moby->state) {
    case 0:
        vars->target = (char *)&g_moby_l04_pool[0][vars->first_target];
        moby->state = 1;
        qcopy(vars->start_position,moby->position);
        vars->last_goal=340.57f;
        vars->unk_24=219.92f;
        vars->base_z=moby->position[2];
        vars->sound=-1;
        break;
    case 1:
        if (func_0034C4C8(vars->target) && func_0030E9D8((char *)vars+8)) {
            moby->state=3;
            vars->target=(char *)&g_moby_l04_pool[0][vars->second_target];
        }
        break;
    case 3: {
        func_0030EDC8(delta,&vars->last_goal,moby->position);
        func_0030F090(step,delta,0.07f);
        func_0030ED98(moby->position,moby->position,step);
        if (vars->mode==1) {
            VoicePoolRow *sound = VOICE_ROW(vars->sound);
            if ((char *)sound->voice.moby!=moby || !sound->voice.state)
                vars->sound=func_00382DF8(0,4,moby);
        }
        if (func_0030EFA8(moby->position,&vars->last_goal)<0.4f) {
            moby->state=2;
            if (vars->mode==1) {
                func_00382DF8(1,0,moby);
                if (vars->sound!=-1) {
                    VoicePoolRow *sound = VOICE_ROW(vars->sound);
                    if ((char *)sound->voice.moby==moby && sound->voice.state) func_00382AF8(vars->sound);
                }
                vars->sound=-1;
            }
        }
        break;
    }
    case 2:
        if (func_0034C4C8(vars->target)) {
            moby->flags&=~(MOBY_HIDDEN | MOBY_NO_ANIM);
            moby->collision=moby->pclass->collision;
            moby->state=4;
        }
        break;
    case 4: {
        func_0030EDC8(delta,vars->start_position,moby->position);
        func_0030F090(step,delta,0.07f);
        func_0030ED98(moby->position,moby->position,step);
        if (vars->mode==1) {
            VoicePoolRow *sound = VOICE_ROW(vars->sound);
            if ((char *)sound->voice.moby!=moby || !sound->voice.state)
                vars->sound=func_00382DF8(0,4,moby);
        }
        if (func_0030EFA8(moby->position,vars->start_position)<0.1f) {
            qcopy(moby->position,vars->start_position);
            moby->state=5;
            if (vars->mode==1) {
                func_00382DF8(1,0,moby);
                if (vars->sound!=-1) {
                    VoicePoolRow *sound = VOICE_ROW(vars->sound);
                    if ((char *)sound->voice.moby==moby && sound->voice.state) func_00382AF8(vars->sound);
                }
                vars->sound=-1;
            }
        }
        break;
    }
    }
}
