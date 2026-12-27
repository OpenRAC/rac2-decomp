#include "common.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/audio.h"
/*
 * water_raft_update_pal, the PAL copy of water_raft_update (oozla, -G8
 * profile): the same C, where the frame step 1/60 becomes 1/50, the two turn
 * rates grow by 6/5 and the spring gains are scaled by 1.44 and 1.2.
 *
 * Case 0 waits for a positive height from level_get_water_height_pal, then either
 * picks two random angles and moves to case 1 (linked object at s+0x8C) or calls STUB_printf and
 * moves to case 2. Case 1 falls to case 2 once the linked object is gone or
 * in state 0xFE/0xFD. In case 2, when hero mode (0x34E) is 0 and hero+0x33C
 * points at this object, two math_approach_with_velocity springs are driven by dot
 * products of the hero offset and the hero is moved by the resulting change;
 * otherwise the height eases towards s+0x84, the springs relax and a
 * one-shot PlayMobySound fires when the threshold is crossed.
 *
 * Shape notes: height stays distinct from the first dot product. The scale
 * constant is its own variable (k), read once for -k*y and k*x; reusing one
 * variable for the constant and the product made sched2 issue the zero
 * direction argument before k*x. speed*step is added to the height as one
 * product so the multiply keeps retail's operand order.
 */
#include "pvars/water_raft.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

extern Moby *g_moby_pool_start_l01;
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
extern f32 level_get_water_height_pal(void);
extern void STUB_printf(void *,s32,s32);
/* Updates the water raft. It bobs on the water surface, tilts under the hero's weight, and splashes when it settles (PAL: 50 Hz rates). */
void water_raft_update_pal(Moby *moby)
{
    f32 delta[4] __attribute__((aligned(16)));
    f32 rotation[4] __attribute__((aligned(16)));
    f32 relative[4] __attribute__((aligned(16)));
    f32 oldAngle[4] __attribute__((aligned(16)));
    f32 oldPos[4] __attribute__((aligned(16)));
    f32 move[4] __attribute__((aligned(16)));
    WaterRaftVars *vars = moby->pvars;
    f32 tilt_scale, height, previous, slope_x, slope_y, pitch, scale, speed, step;
    Moby *linked_moby;
    FastVecScale(delta,moby->position,-1.0f);
    qcopy(rotation,moby->rot);
    previous=moby->position[2];
    height=level_get_water_height_pal();
    vars->highest_z=height+0.2f;
    switch(moby->state) {
    case 0:
        if(height>0.0f) {
            vars->unk_80=1;
            qcopy(vars->rotation_b,moby->rot);
            qzero_nc(vars->tilt_velocity);
            if(vars->linked_moby!=-1) {
                moby->position[2]=vars->highest_z-5.0f;
                moby->rot[0]=math_random_float_range(-(PI / 2),(PI / 2));
                moby->rot[1]=math_random_float_range(-(PI / 2),(PI / 2));
                moby->state=1;
            } else {
                STUB_printf(g_str_water_raft_debug,moby->uid,moby->oclass);
                moby->state=2;
            }
        }
        break;
    case 1:
        linked_moby=&g_moby_pool_start_l01[vars->linked_moby];
        if(!linked_moby || linked_moby->state==MOBY_FREE || linked_moby->state==MOBY_DELETED) moby->state=2;
        break;
    case 2:
        if(g_hero.air_frames==0 && g_hero.ground_moby==moby) {
            FastVecSub(relative,g_hero.motion.pos,moby->position);
            slope_x=FastVecDot(relative,moby->rot_rows);
            slope_y=FastVecDot(relative,moby->rot_rows[1]);
            tilt_scale=g_raft_tilt_scale;
            pitch=-tilt_scale*slope_y;
            vec_copy(oldAngle, vars->rotation_b);
            vec_copy(oldPos, moby->position);
            scale=tilt_scale*slope_x;
            math_approach_with_velocity(vars->rotation_b,pitch,vars->tilt_velocity,g_raft_tilt_approach_accel*1.44f,g_raft_tilt_approach_max_speed*1.44f,g_raft_tilt_approach_damping*1.2f,0);
            math_approach_with_velocity(&vars->rotation_b[1],scale,&vars->tilt_velocity[1],g_raft_tilt_approach_accel*1.44f,g_raft_tilt_approach_max_speed*1.44f,g_raft_tilt_approach_damping*1.2f,0);
            mat_transform_offset_two_matrices(g_hero.motion.pos,move,moby->position,oldAngle,vars->rotation_b);
            FastVecSub(g_hero.motion.platform_delta,move,g_hero.motion.pos);
            g_hero.motion.platform_delta[2]+=moby->position[2]-oldPos[2];
        } else {
            speed=g_raft_speed;
            step=(vars->highest_z-moby->position[2])*PAL_SPEED(PER_SEC(1));
            moby->position[2]=moby->position[2]+speed*step;
            if(moby->position[2]<vars->highest_z-2.0f) moby->position[2]+=speed*PAL_SPEED(PER_SEC(1));
            else {
                math_approach_with_velocity(vars->rotation_b,0.0f,vars->tilt_velocity,g_raft_level_approach_accel*1.44f,g_raft_level_approach_max_speed*1.44f,g_raft_level_approach_damping*1.2f,0);
                math_approach_with_velocity(&vars->rotation_b[1],0.0f,&vars->tilt_velocity[1],g_raft_level_approach_accel*1.44f,g_raft_level_approach_max_speed*1.44f,g_raft_level_approach_damping*1.2f,0);
            }
            if(moby->position[2]>vars->highest_z) moby->position[2]=vars->highest_z;
            if(previous<height-g_raft_water_splash_margin && moby->position[2]>=height-g_raft_water_splash_margin && !vars->is_in_water) {
                PlayMobySound(0,0,moby);
                vars->is_in_water=1;
            }
        }
        moby_wobble(moby,&vars->wobble_phase,&vars->wobble_turn,DEG_PER_SEC(69),0.008726647f,PAL_SPEED(DEG_PER_SEC(31)));
        moby->rot[0]=FastAddRotations(vars->rotation_b[0],moby->rot[0]);
        moby->rot[1]=FastAddRotations(vars->rotation_b[1],moby->rot[1]);
        FastVecAdd(delta,delta,moby->position);
        moby_ride_from_poses(&vars->ride,delta,rotation,moby->rot);
        break;
    }
}
