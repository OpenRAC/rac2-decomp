#include "names.h"
/* func_US2_L01_003DAD3C, the USA v2.00 copy of func_L01_003D98E0: the same C, where the snap-back to the attached object moves ahead of the switch, also fires when its state field 0x20 is zero, raises the height only below 0xB8 - 0.2, and clears 0xC4 before re-entering mode 1. */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct FloatingPlatformUpdateVars {
    /* 0x00 */ u8 pad_00[0x90];
    /* 0x90 */ f32 rotation_b[4];
    /* 0xA0 */ u8 pad_A0[0x10];
    /* 0xB0 */ f32 unk_B0[4];
    /* 0xC0 */ s32 unk_C0;
    /* 0xC4 */ s32 timer;
    /* 0xC8 */ void *attached;
} FloatingPlatformUpdateVars;

typedef int Quad __attribute__((mode(TI)));
typedef float Vec[4] __attribute__((aligned(16)));
extern float level_get_water_height(void);
extern void STUB_printf(const char *, ...);
extern void DeleteMoby(void *);
extern void moby_set_state(void *, int, int);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern float FastVecDot(void *, void *);
extern float FastVecLength(void *);
extern float vec_distance_xy(void *, void *);
extern float math_fabs(float);
extern void clamp_vector_length(void *, void *, float);
extern void FastVecScale(void *, void *, float);
extern float math_approach_with_velocity(float *position, float target, float *velocity, float acceleration, float damping, float limit, int direction);
extern void mat_transform_offset_two_matrices(void *, void *, void *, void *, void *);
extern int GetFirstMobyInGroup(void *, int, int, int);
extern int GetNextMobyInGroup(void *, void *, int, int);
extern void math_update_wrapped_angle_offset(void *, void *, void *, float, float, float);
extern void moby_scale_owner_words_by_angles(void *, void *, void *, float, float, float);
extern float FastAddRotations(float, float);
extern void platform_sink_when_hit(void *);
extern int fast_dec_word_timer(void *);
extern void mat_combine_and_store(void *, void *, void *, void *);
extern u8 *g_moby_l01_table __attribute__((sda));
typedef struct {
    u8 pad00[0x30];
    Vec position;
    u8 pad40[0x40];
} AnchorRecord;
extern AnchorRecord *g_swamp_patrol_positions;
extern char g_str_swing_debug_format[];
extern float g_swing_object_scale __attribute__((sda));
extern float g_swing_tilt_accel __attribute__((sda));
extern float g_swing_tilt_max_speed __attribute__((sda));
extern float g_swing_tilt_damping __attribute__((sda));
extern float g_swing_return_accel __attribute__((sda));
extern float g_swing_return_max_speed __attribute__((sda));
extern float g_swing_return_damping __attribute__((sda));
extern float g_swing_outer_pull_radius __attribute__((sda));
extern float g_swing_inner_pull_radius __attribute__((sda));
extern float g_swing_pull_scale __attribute__((sda));
extern float g_swing_pull_time_a __attribute__((sda));
extern float g_swing_pull_time_b __attribute__((sda));
extern float g_swing_rotation_strength __attribute__((sda));
extern float g_swing_outer_push_radius __attribute__((sda));
extern float g_swing_inner_push_radius __attribute__((sda));
extern float g_swing_push_time __attribute__((sda));
extern float g_swing_min_radius __attribute__((sda));
extern float g_swing_max_radius __attribute__((sda));
extern float g_swing_sink_height_limit __attribute__((sda));
extern float g_swing_sink_speed __attribute__((sda));
extern float g_swing_rise_speed __attribute__((sda));

/* Updates a floating platform: bobs it with the water height, carries the attached object and resets it when it sinks. */
void floating_platform_update_us2(Moby *m)
{
    Vec old_pos,old_rot,anchor,target,delta,prev_rot,prev_pos,out;
    FloatingPlatformUpdateVars *s=m->pvars;
    Moby *other;
    u8 *cursor;
    float height;
    float *fieldD0,*fieldD4,*fieldD8,*field_dc;
    qcopy_nc(old_pos,m->position);
    qcopy_nc(old_rot,m->rot);
    height=level_get_water_height();
    if(m->state!=0) {
        Moby *attached;
        if(s->unk_B0[2]+5.0f<height) return;
        attached=s->attached;
        if(attached!=0 && (attached->behavior>=7 || *(float *)(attached->pvars+0x20)==0.0f)) {
            m->position[0]=s->unk_B0[0];
            m->position[1]=s->unk_B0[1];
            if(m->position[2]<s->unk_B0[2]-0.2f) m->position[2]=s->unk_B0[2];
            s->timer=0;
            moby_set_state(m,1,-1);
            return;
        }
    }
    switch(m->state) {
    case 0:
        if(0.0f<height) {
            if(s->unk_C0==-1) {
                STUB_printf(g_str_swing_debug_format,m->oclass,m->uid);
                *(int *)&s->attached=0;
                DeleteMoby(m);
                return;
            }
            s->attached=g_moby_l01_table+(s->unk_C0<<8);
            qcopy(s->rotation_b,m->rot);
            qzero((u8 *)s+0xA0);
            qcopy(s->unk_B0,m->position);
            moby_set_state(m,1,-1);
        }
        break;
    case 1: {
        float limit,secondary;
        qcopy(anchor,g_swamp_patrol_positions[*(int *)(*(u8 **)(((u8 *)s->attached)+0x68)+0x2CC)].position);
        anchor[2]=m->position[2];
        vec_scale_to_length(target,((u8 *)s->attached)+0xC0,5.0f);
        FastVecAdd(target,target,((u8 *)s->attached)+0x10);
        if(g_hero.air_frames==0 && g_hero.ground_moby==m) {
            float dot_x,dotY,y,x,scale;
            FastVecSub(delta,*(Vec *)&g_hero.motion,m->position);
            dot_x=FastVecDot(delta,m->rot_rows);
            dotY=FastVecDot(delta,m->rot_rows[1]);
            scale=g_swing_object_scale;
            y=-scale*dotY;
            x=scale*dot_x;
            *(Quad *)prev_rot=*(Quad *)s->rotation_b;
            *(Quad *)prev_pos=*(Quad *)m->position;
            math_approach_with_velocity(s->rotation_b,y,(float *)((u8 *)s+0xA0),g_swing_tilt_accel*4.848137450608192e-06f,g_swing_tilt_max_speed,g_swing_tilt_damping*0.0002908882452175021f,0);
            math_approach_with_velocity(&s->rotation_b[1],x,(float *)((u8 *)s+0xA4),g_swing_tilt_accel*4.848137450608192e-06f,g_swing_tilt_max_speed,g_swing_tilt_damping*0.0002908882452175021f,0);
            mat_transform_offset_two_matrices(*(Vec *)&g_hero.motion,out,m->position,prev_rot,s->rotation_b);
        } else {
            math_approach_with_velocity(s->rotation_b,0.0f,(float *)((u8 *)s+0xA0),g_swing_return_accel*4.848137450608192e-06f,g_swing_return_max_speed,g_swing_return_damping*0.0002908882452175021f,0);
            math_approach_with_velocity(&s->rotation_b[1],0.0f,(float *)((u8 *)s+0xA4),g_swing_return_accel*4.848137450608192e-06f,g_swing_return_max_speed,g_swing_return_damping*0.0002908882452175021f,0);
            other=s->attached;
            if(other!=0 && other->state!=MOBY_FREE && other->state!=MOBY_DELETED && other->behavior>=2) {
                float dist,dist2;
                FastVecSub(delta,m->position,other->position);
                dist=FastVecLength(delta);
                dist2=vec_distance_xy(m->position,target);
                if(dist2<dist) { FastVecSub(delta,m->position,target); dist=dist2; }
                if(dist<g_swing_outer_pull_radius) {
                    float falloff,anchor_distance,d;
                    dist=g_swing_outer_pull_radius-dist;
                    falloff=dist/(g_swing_outer_pull_radius-g_swing_inner_pull_radius);
                    if(falloff>1.0f) falloff=1.0f;
                    else if(falloff<0.0f) falloff=0.0f;
                    vec_scale_to_length(delta,delta,dist*falloff);
                    clamp_vector_length(delta,delta,g_swing_pull_time_b*(1.0f/60.0f));
                    anchor_distance=vec_distance_xy(((u8 *)s->attached)+0x10,anchor);
                    FastVecSub(prev_rot,m->position,anchor);
                    d=FastVecLength(prev_rot)-anchor_distance;
                    d=d/math_fabs(d);
                    d*=1.0f/60.0f;
                    vec_scale_to_length(prev_rot,prev_rot,(g_swing_rotation_strength*d)*falloff);
                    FastVecAdd(m->position,m->position,prev_rot);
                    FastVecAdd(m->position,m->position,delta);
                }
            }
        }
        FastVecSub(delta,s->unk_B0,m->position);
        fieldD8=(float *)((u8 *)s+0xD8);
        FastVecScale(delta,delta,g_swing_pull_scale);
        field_dc=(float *)((u8 *)s+0xDC); fieldD0=(float *)((u8 *)s+0xD0);
        clamp_vector_length(delta,delta,g_swing_pull_time_a*(1.0f/60.0f));
        fieldD4=(float *)((u8 *)s+0xD4);
        FastVecAdd(m->position,m->position,delta);
        limit=vec_distance_xy(m->position,((u8 *)s->attached)+0x10);
        secondary=vec_distance_xy(m->position,target);
        limit=limit<secondary?limit:secondary;
        cursor=0;
        GetFirstMobyInGroup(&cursor,m->group,0,0);
        while(cursor!=0) {
            float dist,dist2,falloff;
            FastVecSub(delta,m->position,cursor+0x10);
            dist=FastVecLength(delta);
            if(dist<g_swing_outer_push_radius) {
                dist2=vec_distance_xy(cursor+0x10,((u8 *)s->attached)+0x10);
                secondary=vec_distance_xy(m->position,target);
                dist2=dist2<secondary?dist2:secondary;
                dist=g_swing_outer_push_radius-dist;
                falloff=dist/(g_swing_outer_push_radius-g_swing_inner_push_radius);
                if(falloff>1.0f) falloff=1.0f;
                else if(falloff<0.0f) falloff=0.0f;
                vec_scale_to_length(delta,delta,dist*falloff);
                clamp_vector_length(delta,delta,g_swing_push_time*(1.0f/60.0f));
                if(limit<dist2) {
                    float radius;
                    FastVecSub(cursor+0x10,cursor+0x10,delta);
                    FastVecSub(prev_rot,cursor+0x10,anchor);
                    radius=FastVecLength(prev_rot);
                    if(radius<g_swing_min_radius) {
                        vec_scale_to_length(prev_rot,prev_rot,g_swing_min_radius);
                        FastVecAdd(cursor+0x10,anchor,prev_rot);
                    } else if(g_swing_max_radius<radius) {
                        vec_scale_to_length(prev_rot,prev_rot,g_swing_max_radius);
                        FastVecAdd(cursor+0x10,anchor,prev_rot);
                    }
                } else FastVecAdd(m->position,m->position,delta);
            }
            GetNextMobyInGroup(&cursor,cursor,0,0);
        }
        {
            float dist;
            FastVecSub(delta,m->position,anchor);
            dist=FastVecLength(delta);
            if(dist<g_swing_min_radius) {
                vec_scale_to_length(delta,delta,g_swing_min_radius);
                FastVecAdd(m->position,anchor,delta);
            } else if(g_swing_max_radius<dist) {
                vec_scale_to_length(delta,delta,g_swing_max_radius);
                FastVecAdd(m->position,anchor,delta);
            }
        }
        m->position[2]=height;
        math_update_wrapped_angle_offset(m,fieldD8,field_dc,0.08f,0.008726648055016994f,-1.0f);
        moby_scale_owner_words_by_angles(m,fieldD0,fieldD4,0.04363323748111725f,0.007272206246852875f,0.00901753549f);
        m->rot[0]=FastAddRotations(s->rotation_b[0],m->rot[0]);
        m->rot[1]=FastAddRotations(s->rotation_b[1],m->rot[1]);
        platform_sink_when_hit(m);
        break;
    }
    case 2:
        if(height-g_swing_sink_height_limit<m->position[2]) m->position[2]-=g_swing_sink_speed*(1.0f/60.0f);
        if(fast_dec_word_timer(&s->timer)) moby_set_state(m,3,-1);
        break;
    case 3:
        if(m->position[2]<height) {
            m->position[2]+=g_swing_rise_speed*(1.0f/60.0f);
            if(height<m->position[2]) {
                m->position[2]=height;
                moby_set_state(m,1,-1);
            }
        }
        break;
    case 4:
    case 5:
        break;
    }
    if(m->position[0]<10.0f) m->position[0]=10.0f;
    if(m->position[0]>1013.0f) m->position[0]=1013.0f;
    if(m->position[1]<10.0f) m->position[1]=10.0f;
    if(m->position[1]>1013.0f) m->position[1]=1013.0f;
    if(m->position[2]<10.0f) m->position[2]=10.0f;
    if(m->position[2]>1013.0f) m->position[2]=1013.0f;
    if(m->state!=2) {
        FastVecSub(anchor,m->position,old_pos);
        mat_combine_and_store((u8 *)s+0x50,anchor,old_rot,m->rot);
    }
}
