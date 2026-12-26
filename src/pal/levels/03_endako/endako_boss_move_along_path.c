#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/endako_boss.h"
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
extern float g_endako_boss_path_approach_speed __attribute__((sda)), g_endako_boss_path_speed_target __attribute__((sda)), g_endako_boss_path_tilt_target __attribute__((sda));
extern float g_endako_boss_path_step_rate __attribute__((sda)), g_endako_boss_path_tilt_scale __attribute__((sda)), g_endako_boss_path_turn_speed __attribute__((sda)), g_endako_boss_forced_behaviour __attribute__((sda));

/* Moves the Endako boss along its path with braking, bobs it up and down, and turns and tilts it
   toward where it is going (PAL: 50 Hz rates). */
void endako_boss_move_along_path_pal(Moby *entity) {
    EndakoBossVars *state = entity->pvars;
    float delta[4];
    int next;
    float distance, target, tilt, blend, rate, speed, remaining, wave, step;
    if (state->path) {
        next = state->unk_2D8;
        if (state->unk_2DC < next) next--;
        else if (next < state->unk_2DC) next++;
        FastVecSub(delta, ((u8 *)state->path)+(next*16+16), state->unk_290);
        distance = FastVecLength(delta);
        remaining=fast_vec_dist(state->unk_290,((u8 *)state->path)+(state->unk_2DC*16+16));
        math_approach_target_with_braking(&state->blend,remaining,g_endako_boss_path_approach_speed*0.00040000002f,g_endako_boss_path_approach_speed*0.00040000002f,0.20000002f);
        vec_scale_to_length(delta,delta,state->blend);
        FastVecAdd(state->unk_290,state->unk_290,delta);
        if (distance <= state->blend) state->unk_2D8=next;
        {
            u8 *sound=g_sound_l03_slot_table+state->sound*0x70;
            if (*(u8 **)(sound+0x88)!=entity || !sound[0x74]) state->sound=PlayMobySound(0,4,entity);
        }
    }
    switch(entity->behavior) {
    case 3:
        distance=g_hero.ground_z-155.0f;
        if(distance>1.5f) distance=1.5f;
        else if(distance<0) distance=0;
        ApproachValue(&state->unk_300,0.1f,0.010000001f);
        ApproachValue(&state->unk_304,distance,0.030000001f);
        break;
    case 4:
        ApproachValue(&state->unk_300,0.3f,0.010000001f);
        ApproachValue(&state->unk_304,1.5f,0.030000001f);
        break;
    case 1:
        ApproachValue(&state->unk_300,0.1f,0.010000001f);
        ApproachValue(&state->unk_304,1.5f,0.030000001f);
        break;
    default:
        ApproachValue(&state->unk_300,g_endako_boss_path_speed_target,0.010000001f);
        ApproachValue(&state->unk_304,g_endako_boss_path_tilt_target,0.030000001f);
    }
    qcopy(entity->position,state->unk_290);
    wave=FastSin(state->unk_2C0);
    step=g_endako_boss_path_step_rate*0.0003490659f;
    entity->position[2]+=state->unk_300*wave+state->unk_304;
    state->unk_2C0=FastAddRotations(state->unk_2C0,step);
    if(entity->behavior==0 && vec_length_xy(delta)>0.020000001f) {
        tilt=0.17453295f;
        target=fast_arc_tan(delta[0],delta[1]);
    } else {
        target=fast_arc_tan(state->aim.position[0]-entity->position[0],state->aim.position[1]-entity->position[1]);
        tilt=0;
        blend=state->blend*4.9999995f-0.1f;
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
    math_approach_target_with_direction_mode(&state->unk_2A0[1],(u8 *)state+0x3C8,tilt,rate,0.0025132746f,0.25132746f,0);
    math_approach_target_with_direction_mode(&state->unk_2A0[2],(u8 *)state+0x3C4,target,rate,0.0025132746f,0.25132746f,0);
    qcopy(entity->rot,state->unk_2A0);
}
