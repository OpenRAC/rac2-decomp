#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct OozlaHeroFindVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ void *unk_10;
} OozlaHeroFindVars;

typedef unsigned int Quad __attribute__((mode(TI)));
typedef union { Quad q; float f[4]; } Vec;
extern int g_hero_input_lock;
extern int g_hero_input_lock_alt __attribute__((sda));
extern float g_aim_target_angle_limit __attribute__((sda)),g_aim_l01_target_max_distance __attribute__((sda));
extern char *g_target_lists[];
extern Vec g_coll_line_hit_point;
typedef struct { char pad[0x18]; char *hit; int count; Vec point; } Collision;
extern Collision g_collision_l01_hit;
extern void FastVecScale(void *,void *,float),FastVecAdd(void *,void *,void *),FastVecSub(void *,void *,void *);
extern int CollLine(void *,void *,int,void *,void *);
extern char *moby_get_private_value_0(char *);
extern float fast_arc_tan(float,float),FastDiffRots(float,float),math_fabs(float),FastArcSin(float),IntToFloat(int);
extern float vec_distance_xy(void *,void *),fast_vec_dist(void *,void *),FastVecDot(void *,void *),FastVecLength(void *);
extern void vec_build_spherical_offset(void *,float,float,float);

/* Target selection: the nearest visible candidate in front of the player within the aim cone. */
/* Picks the target the player is aiming at: the closest visible object in front of him inside the aiming cone. Returns the target and updates the aim angles. */
char *hero_l01_find_aim_target(Moby *moby,Vec *origin,float *yaw,float *pitch) {
    struct { Vec origin,offset,player; char *disabled[128]; Vec target,aim,ray,axis; } frame;
    Vec *start=&frame.origin;
    OozlaHeroFindVars *vars=moby->pvars;
    char *selected;
    Moby *candidate;
    char *definition,*hit;
    Vec *pos; int disabled_count,index,accepted,visible,tries,i;
    float best=g_aim_l01_target_max_distance,heading,elevation,delta,distance,dot,length,angle,radius;
    start->q=origin->q;
    FastVecScale(&frame.offset,g_hero.moby->rot_rows[2],0.5f);
    selected=0;
    FastVecAdd(&frame.player,g_hero.moby->position,&frame.offset);
    if(CollLine(&frame.player,start,6,g_hero.moby,0)) {
        qcopy(start,&g_coll_line_hit_point);
        return 0;
    }
    disabled_count=0; index=0;
    while((candidate=g_target_lists[index])!=0) {
        if(candidate->state==MOBY_FREE) goto next;
        if(candidate->state==MOBY_DELETED) goto next;
        if(candidate->oclass==MOBY_CLASS_SHEEP || candidate->oclass==MOBY_CLASS_DARK_SHEEP) goto next;
        { Vec *target_vec=&frame.target; qcopy(target_vec,candidate->position); }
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
        if(g_hero_input_lock || g_hero.magnet_mode || g_hero_input_lock_alt) {
            if(distance<2.5f) {
            FastVecSub(&frame.ray,candidate->position,g_hero.moby->position);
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
        if((distance>best && candidate!=vars->unk_10) || distance>g_aim_l01_target_max_distance) goto next;
        vec_build_spherical_offset(&frame.aim,distance,*yaw,*pitch+g_hero.ground_pitch*0.5f);
        FastVecAdd(&frame.aim,&frame.aim,start);
        angle=fast_vec_dist(&frame.aim,&frame.target);
        angle=FastArcSin(angle/(distance+distance)); angle+=angle;
        if(g_aim_target_angle_limit*0.017453294f<angle && (definition=moby_get_private_value_0(candidate))!=0) {
            radius=IntToFloat((unsigned char)definition[10])*0.125f;
            length=FastArcSin(radius/distance);
            if(radius<distance) { angle-=length; if(angle<0.0f) angle=0.0f; }
        }
        if(angle<g_aim_target_angle_limit*0.017453294f) {
            visible=1;
            qcopy(&frame.ray,start); tries=0;
            while(CollLine(&frame.ray,&frame.target,6,moby,0)) {
                Collision *col;
                if(++tries>6) break;
                col=&g_collision_l01_hit;
                hit=col->hit;
                if(hit) {
                    if(*(short *)(hit+0xAA)==MOBY_CLASS_SHEEP || *(short *)(hit+0xAA)==MOBY_CLASS_DARK_SHEEP) {
                        frame.disabled[disabled_count++]=hit; *(int *)(hit+0x98)=0;
                        if(disabled_count>127) break;
                        qcopy(&frame.ray,&col->point);
                        continue;
                    }
                    if(hit==candidate) break;
                }
                visible=0; break;
            }
            if(visible) { *pitch=-elevation; best=distance; if(delta<0.17453295f) *yaw=heading; selected=candidate; if(candidate==vars->unk_10) return selected; }
        }
next:
        ++index;
    }
    for(i=0;i<disabled_count;++i) { char *disabled_moby=frame.disabled[i]; *(int *)(disabled_moby+0x98)=*(int *)(*(char **)(disabled_moby+0x24)+0x10); }
    return selected;
}
