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
        vars->unk_0C = (char *)&g_moby_l04_pool[0][vars->unk_00];
        moby->state = 1;
        qcopy(vars->unk_10,moby->position);
        vars->unk_20=340.57f;
        vars->unk_24=219.92f;
        vars->unk_28=moby->position[2];
        vars->unk_34=-1;
        break;
    case 1:
        if (func_0034C4C8(vars->unk_0C) && func_0030E9D8((char *)vars+8)) {
            moby->state=3;
            vars->unk_0C=(char *)&g_moby_l04_pool[0][vars->unk_04];
        }
        break;
    case 3: {
        func_0030EDC8(delta,&vars->unk_20,moby->position);
        func_0030F090(step,delta,0.07f);
        func_0030ED98(moby->position,moby->position,step);
        if (vars->unk_38==1) {
            VoicePoolRow *sound = VOICE_ROW(vars->unk_34);
            if ((char *)sound->voice.moby!=moby || !sound->voice.state)
                vars->unk_34=func_00382DF8(0,4,moby);
        }
        if (func_0030EFA8(moby->position,&vars->unk_20)<0.4f) {
            moby->state=2;
            if (vars->unk_38==1) {
                func_00382DF8(1,0,moby);
                if (vars->unk_34!=-1) {
                    VoicePoolRow *sound = VOICE_ROW(vars->unk_34);
                    if ((char *)sound->voice.moby==moby && sound->voice.state) func_00382AF8(vars->unk_34);
                }
                vars->unk_34=-1;
            }
        }
        break;
    }
    case 2:
        if (func_0034C4C8(vars->unk_0C)) {
            moby->flags&=~(MOBY_HIDDEN | MOBY_NO_ANIM);
            moby->collision=moby->pclass->collision;
            moby->state=4;
        }
        break;
    case 4: {
        func_0030EDC8(delta,vars->unk_10,moby->position);
        func_0030F090(step,delta,0.07f);
        func_0030ED98(moby->position,moby->position,step);
        if (vars->unk_38==1) {
            VoicePoolRow *sound = VOICE_ROW(vars->unk_34);
            if ((char *)sound->voice.moby!=moby || !sound->voice.state)
                vars->unk_34=func_00382DF8(0,4,moby);
        }
        if (func_0030EFA8(moby->position,vars->unk_10)<0.1f) {
            qcopy(moby->position,vars->unk_10);
            moby->state=5;
            if (vars->unk_38==1) {
                func_00382DF8(1,0,moby);
                if (vars->unk_34!=-1) {
                    VoicePoolRow *sound = VOICE_ROW(vars->unk_34);
                    if ((char *)sound->voice.moby==moby && sound->voice.state) func_00382AF8(vars->unk_34);
                }
                vars->unk_34=-1;
            }
        }
        break;
    }
    }
}
