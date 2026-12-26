#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/endako_boss.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/audio.h"
extern f32 math_approach_target_with_direction_mode(void *, float, void *, float, float, float, int);
extern u8 g_sound_l03_slot_table[] NOT_SDA;
extern float g_endako_boss_path_approach_speed __attribute__((sda)), g_endako_boss_path_speed_target __attribute__((sda)), g_endako_boss_path_tilt_target __attribute__((sda));
extern float g_endako_boss_path_step_rate __attribute__((sda)), g_endako_boss_path_tilt_scale __attribute__((sda)), g_endako_boss_path_turn_speed __attribute__((sda)), g_endako_boss_forced_behaviour __attribute__((sda));
/* Moves the boss along its path, bobs it up and down, and turns it to face the hero. */
void endako_boss_move_along_path(Moby *entity) {
    EndakoBossVars *state = entity->pvars;
    float delta[4];
    int next;
    float distance, target, tilt, blend, rate, speed, remaining, wave, step;
    if (state->path) {
        next = state->path_target;
        if (state->path_point < next) next--;
        else if (next < state->path_point) next++;
        FastVecSub(delta, ((u8 *)state->path)+(next*16+16), state->base_position);
        distance = FastVecLength(delta);
        remaining=fast_vec_dist(state->base_position,((u8 *)state->path)+(state->path_point*16+16));
        math_approach_target_with_braking(&state->blend,remaining,g_endako_boss_path_approach_speed*PER_SEC_SQ(1),g_endako_boss_path_approach_speed*PER_SEC_SQ(1),PER_SEC(10));
        vec_scale_to_length(delta,delta,state->blend);
        FastVecAdd(state->base_position,state->base_position,delta);
        if (distance <= state->blend) state->path_target=next;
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
        ApproachValue(&state->bob_height,0.1f,PER_SEC_SQ(30));
        ApproachValue(&state->hover_height,distance,PER_SEC(1.5f));
        break;
    case 4:
        ApproachValue(&state->bob_height,0.3f,PER_SEC_SQ(30));
        ApproachValue(&state->hover_height,1.5f,PER_SEC(1.5f));
        break;
    case 1:
        ApproachValue(&state->bob_height,0.1f,PER_SEC_SQ(30));
        ApproachValue(&state->hover_height,1.5f,PER_SEC(1.5f));
        break;
    default:
        ApproachValue(&state->bob_height,g_endako_boss_path_speed_target,PER_SEC_SQ(30));
        ApproachValue(&state->hover_height,g_endako_boss_path_tilt_target,PER_SEC(1.5f));
    }
    qcopy(entity->position,state->base_position);
    wave=FastSin(state->bob_phase);
    step=g_endako_boss_path_step_rate*DEG_PER_SEC(1);
    entity->position[2]+=state->bob_height*wave+state->hover_height;
    state->bob_phase=FastAddRotations(state->bob_phase,step);
    if(entity->behavior==0 && vec_length_xy(delta)>PER_SEC(1)) {
        tilt=DEG(10);
        target=fast_arc_tan(delta[0],delta[1]);
    } else {
        target=fast_arc_tan(state->aim.position[0]-entity->position[0],state->aim.position[1]-entity->position[1]);
        tilt=0;
        blend=state->blend*6.0f-0.1f;
        if(blend>1) blend=1;
        else if(blend<0) blend=0;
        if(blend!=0) {
            if(entity->behavior!=4) {
                if(fast_subtract_rotations(fast_arc_tan(delta[0],delta[1]),entity->rot[2])<0)
                    speed=-(g_endako_boss_path_turn_speed*DEG(1));
                else speed=g_endako_boss_path_turn_speed*DEG(1);
                target=FastAddRotations(target,speed*blend);
            }
            tilt=g_endako_boss_path_tilt_scale*(blend*DEG(1));
        }
    }
    rate=DEG_PER_SEC(6);
    if(entity->behavior==3) rate=0;
    math_approach_target_with_direction_mode(&state->base_rotation[1], tilt, &state->base_tilt_velocity, rate, DEG_PER_SEC(6), PER_SEC(DEG(720)), 0);
    math_approach_target_with_direction_mode(&state->base_rotation[2], target, &state->base_turn_velocity, rate, DEG_PER_SEC(6), PER_SEC(DEG(720)), 0);
    qcopy(entity->rot,state->base_rotation);
}
