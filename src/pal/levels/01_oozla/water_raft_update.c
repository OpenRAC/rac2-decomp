#include "names.h"
/*
 * func_PAL_L01_003DC780, the PAL copy of func_L01_003D8358 (oozla, -G8
 * profile): the same C, where the frame step 1/60 becomes 1/50, the two turn
 * rates grow by 6/5 and the spring gains are scaled by 1.44 and 1.2.
 *
 * Case 0 waits for a positive height from func_PAL_L01_003BEB40, then either
 * picks two random angles and moves to case 1 (linked object at s+0x8C) or calls func_0026FEB8 and
 * moves to case 2. Case 1 falls to case 2 once the linked object is gone or
 * in state 0xFE/0xFD. In case 2, when hero mode (0x34E) is 0 and hero+0x33C
 * points at this object, two func_002AA898 springs are driven by dot
 * products of the hero offset and the hero is moved by the resulting change;
 * otherwise the height eases towards s+0x84, the springs relax and a
 * one-shot func_002E5CF8 fires when the threshold is crossed.
 *
 * Shape notes: height stays distinct from the first dot product. The scale
 * constant is its own variable (k), read once for -k*y and k*x; reusing one
 * variable for the constant and the product made sched2 issue the zero
 * direction argument before k*x. speed*step is added to the height as one
 * product so the multiply keeps retail's operand order.
 */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct WaterRaftVars {
    /* 0x00 */ u8 pad_00[0x60];
    /* 0x60 */ f32 rotation_b[4];
    /* 0x70 */ u8 pad_70[0x10];
    /* 0x80 */ s32 unk_80;
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ u8 pad_88[0x4];
    /* 0x8C */ s32 unk_8C;
    /* 0x90 */ u8 pad_90[0x10];
    /* 0xA0 */ s32 unk_A0;
} WaterRaftVars;

typedef int Quad __attribute__((mode(TI)));
extern u8 *g_moby_l01_table;
extern u8 g_str_water_raft_debug[];
extern f32 g_raft_water_splash_margin __attribute__((sda));
extern f32 g_raft_tilt_scale __attribute__((sda));
extern f32 g_raft_speed __attribute__((sda));
extern f32 g_raft_tilt_approach_accel __attribute__((sda));
extern f32 g_raft_tilt_approach_max_speed __attribute__((sda));
extern f32 g_raft_tilt_approach_damping __attribute__((sda));
extern f32 g_raft_level_approach_accel __attribute__((sda));
extern f32 g_raft_level_approach_max_speed __attribute__((sda));
extern f32 g_raft_level_approach_damping __attribute__((sda));
extern void FastVecScale(void *,void *,f32);
extern f32 level_get_water_height_pal(void);
extern f32 math_random_float_range(f32,f32);
extern void STUB_printf(void *,s32,s32);
extern void FastVecSub(void *,void *,void *);
extern f32 FastVecDot(void *,void *);
extern f32 math_approach_with_velocity(void *,f32,void *,f32,f32,f32,s32);
extern void mat_transform_offset_two_matrices(void *,void *,void *,void *,void *);
extern s32 PlayMobySound(s32,s32,void *);
extern void moby_scale_owner_words_by_angles(void *,void *,void *,f32,f32,f32);
extern f32 FastAddRotations(f32,f32);
extern void FastVecAdd(void *,void *,void *);
extern void mat_combine_and_store(void *,void *,void *,void *);
/* Updates the water raft. It bobs on the water surface, tilts under the hero's weight, and splashes when it settles (PAL: 50 Hz rates). */
void water_raft_update_pal(Moby *moby)
{
    f32 delta[4] __attribute__((aligned(16)));
    f32 rotation[4] __attribute__((aligned(16)));
    f32 relative[4] __attribute__((aligned(16)));
    f32 old_angle[4] __attribute__((aligned(16)));
    f32 old_pos[4] __attribute__((aligned(16)));
    f32 move[4] __attribute__((aligned(16)));
    WaterRaftVars *vars = moby->pvars;
    f32 tilt, height, previous, offset_x, offset_y, pitch, scale, speed, step;
    u8 *linked_moby;
    FastVecScale(delta,moby->position,-1.0f);
    qcopy(rotation,moby->rot);
    previous=moby->position[2];
    height=level_get_water_height_pal();
    vars->unk_84=height+0.2f;
    switch(moby->state) {
    case 0:
        if(height>0.0f) {
            vars->unk_80=1;
            qcopy(vars->rotation_b,moby->rot);
            qzero_nc((u8 *)vars+0x70);
            if(vars->unk_8C!=-1) {
                moby->position[2]=vars->unk_84-5.0f;
                moby->rot[0]=math_random_float_range(-1.57079637f,1.57079637f);
                moby->rot[1]=math_random_float_range(-1.57079637f,1.57079637f);
                moby->state=1;
            } else {
                STUB_printf(g_str_water_raft_debug,moby->uid,moby->oclass);
                moby->state=2;
            }
        }
        break;
    case 1:
        linked_moby=g_moby_l01_table+(vars->unk_8C<<8);
        if(!linked_moby || linked_moby[0x20]==0xFE || linked_moby[0x20]==0xFD) moby->state=2;
        break;
    case 2:
        if(g_hero.air_frames==0 && g_hero.ground_moby==moby) {
            FastVecSub(relative,g_hero.motion.pos,moby->position);
            offset_x=FastVecDot(relative,moby->rot_rows);
            offset_y=FastVecDot(relative,moby->rot_rows[1]);
            tilt=g_raft_tilt_scale;
            pitch=-tilt*offset_y;
            *(Quad *)old_angle=*(Quad *)vars->rotation_b;
            *(Quad *)old_pos=*(Quad *)moby->position;
            scale=tilt*offset_x;
            math_approach_with_velocity(vars->rotation_b,pitch,(u8 *)vars+0x70,g_raft_tilt_approach_accel*1.44f,g_raft_tilt_approach_max_speed*1.44f,g_raft_tilt_approach_damping*1.2f,0);
            math_approach_with_velocity(&vars->rotation_b[1],scale,(u8 *)vars+0x74,g_raft_tilt_approach_accel*1.44f,g_raft_tilt_approach_max_speed*1.44f,g_raft_tilt_approach_damping*1.2f,0);
            mat_transform_offset_two_matrices(g_hero.motion.pos,move,moby->position,old_angle,vars->rotation_b);
            FastVecSub(g_hero.motion.platform_delta,move,g_hero.motion.pos);
            g_hero.motion.platform_delta[2]+=moby->position[2]-old_pos[2];
        } else {
            speed=g_raft_speed;
            step=(vars->unk_84-moby->position[2])*0.020000001f;
            moby->position[2]=moby->position[2]+speed*step;
            if(moby->position[2]<vars->unk_84-2.0f) moby->position[2]+=speed*0.020000001f;
            else {
                math_approach_with_velocity(vars->rotation_b,0.0f,(u8 *)vars+0x70,g_raft_level_approach_accel*1.44f,g_raft_level_approach_max_speed*1.44f,g_raft_level_approach_damping*1.2f,0);
                math_approach_with_velocity(&vars->rotation_b[1],0.0f,(u8 *)vars+0x74,g_raft_level_approach_accel*1.44f,g_raft_level_approach_max_speed*1.44f,g_raft_level_approach_damping*1.2f,0);
            }
            if(moby->position[2]>vars->unk_84) moby->position[2]=vars->unk_84;
            if(previous<height-g_raft_water_splash_margin && moby->position[2]>=height-g_raft_water_splash_margin && !vars->unk_A0) {
                PlayMobySound(0,0,moby);
                vars->unk_A0=1;
            }
        }
        moby_scale_owner_words_by_angles(moby,(u8 *)vars+0x90,(u8 *)vars+0x94,0.0200712885708f,0.008726647f,0.010821043f);
        moby->rot[0]=FastAddRotations(vars->rotation_b[0],moby->rot[0]);
        moby->rot[1]=FastAddRotations(vars->rotation_b[1],moby->rot[1]);
        FastVecAdd(delta,delta,moby->position);
        mat_combine_and_store((u8 *)vars+0x20,delta,rotation,moby->rot);
        break;
    }
}
