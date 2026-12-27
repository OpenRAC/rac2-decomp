#include "common.h"
#include "structs/cuboid.h"
#include "units.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
/* floating_platform_update_us2, the USA v2.00 copy of UpdateFloatingPlatform: the same C, where the snap-back to the attached object moves ahead of the switch, also fires when its state field 0x20 is zero, raises the height only below 0xB8 - 0.2, and clears 0xC4 before re-entering mode 1. */
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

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

typedef float Vec[4] __attribute__((aligned(16)));
extern float level_get_water_height(void);
extern void STUB_printf(const char *, ...);
extern void platform_sink_when_hit(void *);
extern Moby *g_moby_pool_start_l01 __attribute__((sda));
extern Cuboid *g_cuboids_l01;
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
void floating_platform_update_us2(Moby *moby)
{
    Vec old_pos,old_rot,anchor,target,delta,prev_rot,prev_pos,out;
    FloatingPlatformUpdateVars *s=moby->pvars;
    Moby *other;
    u8 *cursor;
    float height;
    float *fieldD0,*fieldD4,*fieldD8,*field_dc;
    qcopy_nc(old_pos,moby->position);
    qcopy_nc(old_rot,moby->rot);
    height=level_get_water_height();
    if(moby->state!=0) {
        Moby *attached;
        if(s->unk_B0[2]+5.0f<height) return;
        attached=s->attached;
        if(attached!=0 && (attached->behavior>=7 || *(float *)(attached->pvars+0x20)==0.0f)) {
            moby->position[0]=s->unk_B0[0];
            moby->position[1]=s->unk_B0[1];
            if(moby->position[2]<s->unk_B0[2]-0.2f) moby->position[2]=s->unk_B0[2];
            s->timer=0;
            moby_set_state(moby,1,-1);
            return;
        }
    }
    switch(moby->state) {
    case 0:
        if(0.0f<height) {
            if(s->unk_C0==-1) {
                STUB_printf(g_str_swing_debug_format,moby->oclass,moby->uid);
                s->attached=0;
                DeleteMoby(moby);
                return;
            }
            s->attached=&g_moby_pool_start_l01[s->unk_C0];
            qcopy(s->rotation_b,moby->rot);
            qzero((u8 *)s+0xA0);
            qcopy(s->unk_B0,moby->position);
            moby_set_state(moby,1,-1);
        }
        break;
    case 1: {
        float limit,secondary;
        qcopy(anchor,g_cuboids_l01[*(int *)(((u8 *)((Moby *)s->attached)->pvars)+0x2CC)].position);
        anchor[2]=moby->position[2];
        vec_scale_to_length(target,(s->attached)+0xC0,5.0f);
        FastVecAdd(target,target,(s->attached)+0x10);
        if(g_hero.air_frames==0 && g_hero.ground_moby==moby) {
            float dot_x,dotY,y,x,scale;
            FastVecSub(delta,*(Vec *)g_hero.motion.pos,moby->position);
            dot_x=FastVecDot(delta,moby->rot_rows);
            dotY=FastVecDot(delta,moby->rot_rows[1]);
            scale=g_swing_object_scale;
            y=-scale*dotY;
            x=scale*dot_x;
            vec_copy(prev_rot, s->rotation_b);
            vec_copy(prev_pos, moby->position);
            math_approach_with_velocity(s->rotation_b,y,(float *)((u8 *)s+0xA0),g_swing_tilt_accel*DEG_PER_SEC_SQ(1),g_swing_tilt_max_speed,g_swing_tilt_damping*DEG_PER_SEC(1),0);
            math_approach_with_velocity(&s->rotation_b[1],x,(float *)((u8 *)s+0xA4),g_swing_tilt_accel*DEG_PER_SEC_SQ(1),g_swing_tilt_max_speed,g_swing_tilt_damping*DEG_PER_SEC(1),0);
            mat_transform_offset_two_matrices(*(Vec *)g_hero.motion.pos,out,moby->position,prev_rot,s->rotation_b);
        } else {
            math_approach_with_velocity(s->rotation_b,0.0f,(float *)((u8 *)s+0xA0),g_swing_return_accel*DEG_PER_SEC_SQ(1),g_swing_return_max_speed,g_swing_return_damping*DEG_PER_SEC(1),0);
            math_approach_with_velocity(&s->rotation_b[1],0.0f,(float *)((u8 *)s+0xA4),g_swing_return_accel*DEG_PER_SEC_SQ(1),g_swing_return_max_speed,g_swing_return_damping*DEG_PER_SEC(1),0);
            other=s->attached;
            if(other!=0 && other->state!=MOBY_FREE && other->state!=MOBY_DELETED && other->behavior>=2) {
                float dist,dist2;
                FastVecSub(delta,moby->position,other->position);
                dist=FastVecLength(delta);
                dist2=vec_distance_xy(moby->position,target);
                if(dist2<dist) { FastVecSub(delta,moby->position,target); dist=dist2; }
                if(dist<g_swing_outer_pull_radius) {
                    float falloff,anchor_distance,d;
                    dist=g_swing_outer_pull_radius-dist;
                    falloff=dist/(g_swing_outer_pull_radius-g_swing_inner_pull_radius);
                    if(falloff>1.0f) falloff=1.0f;
                    else if(falloff<0.0f) falloff=0.0f;
                    vec_scale_to_length(delta,delta,dist*falloff);
                    clamp_vector_length(delta,delta,g_swing_pull_time_b*(1.0f/60.0f));
                    anchor_distance=vec_distance_xy((s->attached)+0x10,anchor);
                    FastVecSub(prev_rot,moby->position,anchor);
                    d=FastVecLength(prev_rot)-anchor_distance;
                    d=d/math_fabs(d);
                    d*=1.0f/60.0f;
                    vec_scale_to_length(prev_rot,prev_rot,(g_swing_rotation_strength*d)*falloff);
                    FastVecAdd(moby->position,moby->position,prev_rot);
                    FastVecAdd(moby->position,moby->position,delta);
                }
            }
        }
        FastVecSub(delta,s->unk_B0,moby->position);
        fieldD8=(float *)((u8 *)s+0xD8);
        FastVecScale(delta,delta,g_swing_pull_scale);
        field_dc=(float *)((u8 *)s+0xDC); fieldD0=(float *)((u8 *)s+0xD0);
        clamp_vector_length(delta,delta,g_swing_pull_time_a*(1.0f/60.0f));
        fieldD4=(float *)((u8 *)s+0xD4);
        FastVecAdd(moby->position,moby->position,delta);
        limit=vec_distance_xy(moby->position,(s->attached)+0x10);
        secondary=vec_distance_xy(moby->position,target);
        limit=limit<secondary?limit:secondary;
        cursor=0;
        GetFirstMobyInGroup(&cursor,moby->group,0,0);
        while(cursor!=0) {
            float dist,dist2,falloff;
            FastVecSub(delta,moby->position,cursor+0x10);
            dist=FastVecLength(delta);
            if(dist<g_swing_outer_push_radius) {
                dist2=vec_distance_xy(cursor+0x10,(s->attached)+0x10);
                secondary=vec_distance_xy(moby->position,target);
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
                } else FastVecAdd(moby->position,moby->position,delta);
            }
            GetNextMobyInGroup(&cursor,cursor,0,0);
        }
        {
            float dist;
            FastVecSub(delta,moby->position,anchor);
            dist=FastVecLength(delta);
            if(dist<g_swing_min_radius) {
                vec_scale_to_length(delta,delta,g_swing_min_radius);
                FastVecAdd(moby->position,anchor,delta);
            } else if(g_swing_max_radius<dist) {
                vec_scale_to_length(delta,delta,g_swing_max_radius);
                FastVecAdd(moby->position,anchor,delta);
            }
        }
        moby->position[2]=height;
        moby_bob(moby,fieldD8,field_dc,0.08f,PER_SEC(DEG(30)),-1.0f);
        moby_wobble(moby,fieldD0,fieldD4,DEG_PER_SEC(150),DEG_PER_SEC(25),DEG_PER_SEC(31));
        moby->rot[0]=FastAddRotations(s->rotation_b[0],moby->rot[0]);
        moby->rot[1]=FastAddRotations(s->rotation_b[1],moby->rot[1]);
        platform_sink_when_hit(moby);
        break;
    }
    case 2:
        if(height-g_swing_sink_height_limit<moby->position[2]) moby->position[2]-=g_swing_sink_speed*(1.0f/60.0f);
        if(fast_dec_word_timer(&s->timer)) moby_set_state(moby,3,-1);
        break;
    case 3:
        if(moby->position[2]<height) {
            moby->position[2]+=g_swing_rise_speed*(1.0f/60.0f);
            if(height<moby->position[2]) {
                moby->position[2]=height;
                moby_set_state(moby,1,-1);
            }
        }
        break;
    case 4:
    case 5:
        break;
    }
    if(moby->position[0]<10.0f) moby->position[0]=10.0f;
    if(moby->position[0]>1013.0f) moby->position[0]=1013.0f;
    if(moby->position[1]<10.0f) moby->position[1]=10.0f;
    if(moby->position[1]>1013.0f) moby->position[1]=1013.0f;
    if(moby->position[2]<10.0f) moby->position[2]=10.0f;
    if(moby->position[2]>1013.0f) moby->position[2]=1013.0f;
    if(moby->state!=2) {
        FastVecSub(anchor,moby->position,old_pos);
        moby_ride_from_poses((u8 *)s+0x50,anchor,old_rot,moby->rot);
    }
}
