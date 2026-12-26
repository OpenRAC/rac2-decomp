#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
extern void FastVecSub(void *,void *,void *);
extern float FastVecLength(void *);
extern float fast_vec_dist(void *,void *);
extern void math_approach_target_with_braking(void *,float,float,float,float);
extern void vec_scale_to_length(void *,void *,float);
extern void FastVecAdd(void *,void *,void *);
extern int PlayMobySound(int,int,void *);
extern f32 ApproachValue(void *,float,float);
extern float FastSin(float);
extern float FastAddRotations(float,float);
extern float vec_length_xy(void *);
extern float fast_arc_tan(float,float);
extern float fast_subtract_rotations(float,float);
extern f32 math_approach_target_with_direction_mode(void *,void *,float,float,float,float,int);
extern u8 g_sound_l03_slot_table[] NOT_SDA;
extern float g_height_threshold NOT_SDA;
extern float g_endako_boss_path_approach_speed __attribute__((sda)), g_endako_boss_path_speed_target __attribute__((sda)), g_endako_boss_path_tilt_target __attribute__((sda));
extern float g_endako_boss_path_step_rate __attribute__((sda)), g_endako_boss_path_tilt_scale __attribute__((sda)), g_endako_boss_path_turn_speed __attribute__((sda)), g_endako_boss_forced_behaviour __attribute__((sda));

/* Moves the Endako boss along its path with braking, bobs it up and down, and turns and tilts it
   toward where it is going (PAL: 50 Hz rates). */
void endako_boss_move_along_path_pal(Moby *entity) {
    u8 *state = entity->pvars;
    float delta[4];
    int next;
    float distance, target, tilt, blend, rate, speed, remaining, wave, step;
    if (*(u8 **)(state+0x2CC)) {
        next = *(int *)(state+0x2D8);
        if (*(int *)(state+0x2DC) < next) next--;
        else if (next < *(int *)(state+0x2DC)) next++;
        FastVecSub(delta, *(u8 **)(state+0x2CC)+(next*16+16), state+0x290);
        distance = FastVecLength(delta);
        remaining=fast_vec_dist(state+0x290,*(u8 **)(state+0x2CC)+(*(int *)(state+0x2DC)*16+16));
        math_approach_target_with_braking(state+0x2D0,remaining,g_endako_boss_path_approach_speed*0.00040000002f,g_endako_boss_path_approach_speed*0.00040000002f,0.20000002f);
        vec_scale_to_length(delta,delta,*(float *)(state+0x2D0));
        FastVecAdd(state+0x290,state+0x290,delta);
        if (distance <= *(float *)(state+0x2D0)) *(int *)(state+0x2D8)=next;
        {
            u8 *sound=g_sound_l03_slot_table+*(int *)(state+0x3CC)*0x70;
            if (*(u8 **)(sound+0x88)!=entity || !sound[0x74]) *(int *)(state+0x3CC)=PlayMobySound(0,4,entity);
        }
    }
    switch(entity->behavior) {
    case 3:
        distance=g_height_threshold-155.0f;
        if(distance>1.5f) distance=1.5f;
        else if(distance<0) distance=0;
        ApproachValue(state+0x300,0.1f,0.010000001f);
        ApproachValue(state+0x304,distance,0.030000001f);
        break;
    case 4:
        ApproachValue(state+0x300,0.3f,0.010000001f);
        ApproachValue(state+0x304,1.5f,0.030000001f);
        break;
    case 1:
        ApproachValue(state+0x300,0.1f,0.010000001f);
        ApproachValue(state+0x304,1.5f,0.030000001f);
        break;
    default:
        ApproachValue(state+0x300,g_endako_boss_path_speed_target,0.010000001f);
        ApproachValue(state+0x304,g_endako_boss_path_tilt_target,0.030000001f);
    }
    qcopy(entity->position,state+0x290);
    wave=FastSin(*(float *)(state+0x2C0));
    step=g_endako_boss_path_step_rate*0.0003490659f;
    entity->position[2]+=*(float *)(state+0x300)*wave+*(float *)(state+0x304);
    *(float *)(state+0x2C0)=FastAddRotations(*(float *)(state+0x2C0),step);
    if(entity->behavior==0 && vec_length_xy(delta)>0.020000001f) {
        tilt=0.17453295f;
        target=fast_arc_tan(delta[0],delta[1]);
    } else {
        target=fast_arc_tan(*(float *)(state+0x50)-entity->position[0],*(float *)(state+0x54)-entity->position[1]);
        tilt=0;
        blend=*(float *)(state+0x2D0)*4.9999995f-0.1f;
        if(blend>1) blend=1;
        else if(blend<0) blend=0;
        if(blend!=0) {
            if(entity->behavior!=4) {
                if(fast_subtract_rotations(fast_arc_tan(delta[0],delta[1]),entity->rot[2])<0)
                    speed=-(g_endako_boss_path_turn_speed*0.017453294f);
                else speed=g_endako_boss_path_turn_speed*0.017453294f;
                target=FastAddRotations(target,speed*blend);
            }
            tilt=g_endako_boss_path_tilt_scale*(blend*0.017453294f);
        }
    }
    rate=0.0025132746f;
    if(entity->behavior==3) rate=0;
    math_approach_target_with_direction_mode(state+0x2A4,state+0x3C8,tilt,rate,0.0025132746f,0.25132746f,0);
    math_approach_target_with_direction_mode(state+0x2A8,state+0x3C4,target,rate,0.0025132746f,0.25132746f,0);
    qcopy(entity->rot,state+0x2A0);
}
