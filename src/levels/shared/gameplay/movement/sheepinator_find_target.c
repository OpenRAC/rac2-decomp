#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/sheepinator.h"
typedef unsigned int Quad __attribute__((mode(TI)));
typedef union { Quad q; float f[4]; } Vec;
extern int g_hero_locked_flag;
extern float g_sheepinator_target_cone_angle __attribute__((sda)),g_sheepinator_beam_range __attribute__((sda));
extern char *g_target_l00_list[],*g_hit_l00_result[];
extern Vec g_hero_l00_position;
extern void FastVecScale(void *,void *,float),FastVecAdd(void *,void *,void *),FastVecSub(void *,void *,void *);
extern int CollLine(void *,void *,int,void *,void *);
extern char *moby_get_private_value_0(char *);
extern float fast_arc_tan(float,float),FastDiffRots(float,float),math_fabs(float),FastArcSin(float),IntToFloat(int);
extern float vec_distance_xy(void *,void *),fast_vec_dist(void *,void *),FastVecDot(void *,void *),FastVecLength(void *);
extern void vec_build_spherical_offset(void *,float,float,float);

/* Target selection: the nearest visible candidate in front of the player within the aim cone. */
/* Picks the best enemy for the Sheepinator beam to lock onto and sets the aiming angles toward it. */
char *sheepinator_find_target(Moby *obj,Vec *origin,float *yaw,float *pitch) {
    struct { Vec origin,offset,player,target,aim,ray,axis; } frame;
    Vec *start=&frame.origin;
    SheepinatorVars *ctx=obj->pvars;
    char *selected;
    Moby *candidate;
    char *definition,*hit;
    Vec *pos; int index,accepted,visible;
    float best=g_sheepinator_beam_range,heading,elevation,delta,distance,dot,length,angle,radius;
    start->q=origin->q;
    FastVecScale(&frame.offset,g_hero.moby->rot_rows[2],0.5f);
    selected=0;
    FastVecAdd(&frame.player,g_hero.moby->position,&frame.offset);
    if(CollLine(&frame.player,start,6,g_hero.moby,0)) {
        qcopy(start,&g_hero_l00_position);
        return 0;
    }
    index=0;
    while((candidate=g_target_l00_list[index])!=0) {
        if(candidate->state==MOBY_FREE) goto next;
        if(candidate->state==MOBY_DELETED) goto next;
        if(candidate->oclass==MOBY_CLASS_SHEEP || candidate->oclass==MOBY_CLASS_DARK_SHEEP) goto next;
        { Vec *t=&frame.target; pos=(Vec *)candidate->position; qcopy(t,pos); }
        definition=moby_get_private_value_0(candidate);
        if(!definition || *(unsigned char *)(definition+0xE)==3) goto next;
        FastVecScale(&frame.aim,candidate->rot_rows[2],*(float *)(definition+0x10));
        FastVecAdd(&frame.target,&frame.target,&frame.aim);
        if(!candidate || !candidate->pclass || candidate->pclass->type!=MOBY_TYPE_CREATURE) goto next;
        accepted=0;
        heading=fast_arc_tan(frame.target.f[0]-start->f[0],frame.target.f[1]-start->f[1]);
        elevation=fast_arc_tan(vec_distance_xy(start,&frame.target),frame.target.f[2]-start->f[2]);
        delta=FastDiffRots(*yaw,heading);
        distance=fast_vec_dist(start,&frame.target);
        if(g_hero_locked_flag || g_hero.magnet_mode) {
            if(distance<2.5f) {
            FastVecSub(&frame.ray,pos,g_hero.moby->position);
            dot=FastVecDot(&frame.ray,g_hero.moby->rot_rows[2]);
            if(math_fabs(dot)<2.0f) {
                FastVecScale(&frame.axis,g_hero.moby->rot_rows[2],dot);
                FastVecSub(&frame.ray,&frame.ray,&frame.axis);
                dot=FastVecDot(&frame.ray,g_hero.moby->rot_rows);
                { float len=FastVecLength(&frame.ray);
                if(len!=0.0f && 1.5707964f-FastArcSin(dot/len)<1.0471977f) accepted=1; }
            }
            }
        } else {
            if(distance<2.5f) {
                char *pobj=g_hero.moby;
                angle=fast_arc_tan(candidate->position[0]-g_hero.motion.pos[0],candidate->position[1]-g_hero.motion.pos[1]);
                if(FastDiffRots(*(float *)(pobj+0xF8),angle)<1.0471977f && math_fabs(start->f[2]-frame.target.f[2])<2.0f) accepted=1;
            }
        }
        if(accepted && !CollLine(start,&frame.target,6,g_hero.moby,0)) { selected=candidate; *pitch=-elevation; *yaw=heading; break; }
        if((distance>best && candidate!=ctx->owner) || distance>g_sheepinator_beam_range) goto next;
        vec_build_spherical_offset(&frame.aim,distance,*yaw,*pitch+g_hero.ground_pitch*0.5f);
        FastVecAdd(&frame.aim,&frame.aim,start);
        angle=fast_vec_dist(&frame.aim,&frame.target);
        angle=FastArcSin(angle/(distance+distance)); angle+=angle;
        if(g_sheepinator_target_cone_angle*0.017453294f<angle && (definition=moby_get_private_value_0(candidate))!=0) {
            radius=IntToFloat((unsigned char)definition[10])*0.125f;
            length=FastArcSin(radius/distance);
            if(radius<distance) { angle-=length; if(angle<0.0f) angle=0.0f; }
        }
        if(angle<g_sheepinator_target_cone_angle*0.017453294f) {
            visible=1;
            if(CollLine(start,&frame.target,6,obj,0)) {
                hit=g_hit_l00_result[0];
                if(!hit || hit!=candidate) visible=0;
            }
            if(visible) { *pitch=-elevation; best=distance; if(delta<0.17453295f) *yaw=heading; selected=candidate; if(candidate==ctx->owner) break; }
        }
next:
        ++index;
    }
    return selected;
}
