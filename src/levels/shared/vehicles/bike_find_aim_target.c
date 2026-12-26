#include "common.h"
#include "structs/moby.h"
typedef unsigned int AimTargetQuad __attribute__((mode(TI)));
extern unsigned char *g_moby_list[];
extern float fast_arc_tan(float, float);
extern float vec_length_xy(void *);
extern float vec_distance_xy(void *, void *);
extern int CollLine(void *, void *, int, void *, int);
extern void FastVecSub(void *, void *, void *);
extern float FastVecLength(void *);
extern void FastVecScale(void *, void *, float);
extern float FastVecDot(void *, void *);

/* Looks through the moby list for the nearest visible enemy or bomb in front of the shooter and returns it with the angles to aim at it. */
unsigned char *bike_find_aim_target(unsigned char *shooter, AimTargetQuad *origin, AimTargetQuad *direction, float *yaw, float *pitch, float *height, float angle, float range)
{
    float start[4], dir[4], delta[4], unit[4], target[4];
    float *startp=start, *dirp=dir;
    unsigned char *best_target=0;
    Moby *candidate;
    float distance, dot;
    *(AimTargetQuad *)startp=*origin;
    *(AimTargetQuad *)dir=*direction;
    *yaw=fast_arc_tan(dirp[0],dirp[1]);
    *pitch=-fast_arc_tan(vec_length_xy(dirp),dirp[2]);
    { int index;
    for(index=0;(candidate=g_moby_list[index])!=0;index++) {
        int type;
        if((signed char)candidate->state<0)continue;
        type=candidate->oclass;
        if(type!=0x8ba /* moby class 2234 */ && type!=MOBY_CLASS_ENEMY_HOVERBIKE && type!=MOBY_CLASS_HOVERBIKE_RACE_BOMB)continue;
        if(type==MOBY_CLASS_ENEMY_HOVERBIKE && candidate->state==3)continue;
        qcopy(target,candidate->position);
        target[2]+=0.5f;
        FastVecSub(delta,target,startp);
        distance=FastVecLength(delta);
        FastVecScale(unit,delta,1.0f/distance);
        if((candidate->oclass!=MOBY_CLASS_ENEMY_HOVERBIKE || (best_target && *(short *)(best_target+0xaa)==candidate->oclass)) && distance>range)continue;
        dot=FastVecDot(unit,shooter+0xc0);
        if(dot>0.707f || (dot>0.0f && distance<3.0f)) {
            if(CollLine(startp,target,2,shooter,0))continue;
            if(CollLine(target,startp,2,shooter,0))continue;
            range=distance;
            best_target=candidate;
            *yaw=fast_arc_tan(target[0]-startp[0],target[1]-startp[1]);
            *pitch=-fast_arc_tan(vec_distance_xy(startp,target),target[2]-startp[2]);
            *height=0.5f;
        }
    }
    }
    return best_target;
}
