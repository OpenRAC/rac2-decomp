#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct TriggeredMoverVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 pad_08[0x4];
    /* 0x0C */ void *unk_0C;
    /* 0x10 */ f32 unk_10[4];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ u8 pad_2C[0x8];
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
} TriggeredMoverVars;

extern unsigned char g_sound_state[];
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
        vars->unk_0C = (char *)&g_moby_l04_pool[0][*(int *)vars];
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
            char *sound=(char *)g_sound_state+vars->unk_34*0x70;
            if (*(char **)(sound+0x88)!=moby || !*(unsigned char *)(sound+0x74))
                vars->unk_34=func_00382DF8(0,4,moby);
        }
        if (func_0030EFA8(moby->position,&vars->unk_20)<0.4f) {
            moby->state=2;
            if (vars->unk_38==1) {
                func_00382DF8(1,0,moby);
                if (vars->unk_34!=-1) {
                    char *sound=(char *)g_sound_state+vars->unk_34*0x70;
                    if (*(char **)(sound+0x88)==moby && *(unsigned char *)(sound+0x74)) func_00382AF8(vars->unk_34);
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
            char *sound=(char *)g_sound_state+vars->unk_34*0x70;
            if (*(char **)(sound+0x88)!=moby || !*(unsigned char *)(sound+0x74))
                vars->unk_34=func_00382DF8(0,4,moby);
        }
        if (func_0030EFA8(moby->position,vars->unk_10)<0.1f) {
            qcopy(moby->position,vars->unk_10);
            moby->state=5;
            if (vars->unk_38==1) {
                func_00382DF8(1,0,moby);
                if (vars->unk_34!=-1) {
                    char *sound=(char *)g_sound_state+vars->unk_34*0x70;
                    if (*(char **)(sound+0x88)==moby && *(unsigned char *)(sound+0x74)) func_00382AF8(vars->unk_34);
                }
                vars->unk_34=-1;
            }
        }
        break;
    }
    }
}
