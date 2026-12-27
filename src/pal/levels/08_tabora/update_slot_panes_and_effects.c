#include "common.h"
#include "structs/particle.h"
#include "structs/point_light.h"
#include "units.h"
#include "structs/moby.h"
#include "game/particles.h"
#include "game/gameplay.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/collision.h"
#include "structs/collision.h"
/* update_slot_panes_and_effects_pal, the PAL copy of update_slot_panes_and_effects: the same C, where rename part_spawn_short_lived becomes part_spawn_short_lived_pal. */
#include "structs/hero.h"
#include "structs/vector.h"

extern f32 g_slot_pane_matrices[3][4][4],g_slot_pane_points[6][20][4];
extern f32 g_beam_targets[3][4] MACRO_ADDR;
extern s32 g_beam_slot_state[3] MACRO_ADDR,g_beam_slot_key[3] MACRO_ADDR,g_beam_modes[3] MACRO_ADDR,g_beam_light_masks[3] MACRO_ADDR;
extern s32 g_beam_start_light_ids[3] MACRO_ADDR,g_beam_end_light_ids[3] MACRO_ADDR;
extern f32 g_beam_wave_angles[3] MACRO_ADDR,g_beam_twist_angles[3] MACRO_ADDR,g_beam_sway_angles[3] MACRO_ADDR,g_beam_end_positions[3][4] MACRO_ADDR;
extern Vec4 g_zero_vector_l08 MACRO_ADDR;
extern CollisionHit g_collision_hit_l08;
extern PointLight g_point_lights_l08[];
extern f32 g_ground_probe_height_offset __attribute__((sda)),g_beam_light_radius __attribute__((sda));
extern char *part_spawn_short_lived_pal(void *,void *,s32,s32);
typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ u8 pad_14[0x2];
    /* 0x16 */ s16 unk_16;
    /* 0x18 */ s32 unk_18;
} UpdateSlotPanesAndEffectsData;

/* Per-frame update of one beam slot: lays out the two 20-point strips between the slot's ends
   (a sine wave and a noisy one on top of it), spawns sparks at both ends and keeps the two
   lights at the ends.  RAC1's counterpart is update_slot_panes_and_effects.

   The wording carries the allocation:
   - index is the last top-level local: PRE sorts (index<<k) after the stack addresses only when
     its pseudo number is at least 114, which puts &end before index*16 and index*64 in the
     spill slots.
   - first and second are set before the first call: sched1 lets them drift past it.
   - In loop 1 a row pointer indexed by i gives one combined giv, and loop.c emits its %hi/%lo
     after gcse, so the base stays a local pair instead of the PRE register.
   - In loop 2 the row element is stored and then updated: that store lasts until flow2 and
     makes the 50 insns that keep 1.0 in the loop while 0.3 is hoisted. */
void update_slot_panes_and_effects_pal(s32 unused,s32 slot) {
    f32 delta[4],point[4],step[4],basis[4][4],enddelta[4],end[4],velocity[4],temp[4];
    s32 first,second,i,j,k,light;
    f32 spacing,previous,advance,height,half,angleStep,weight,wave,twist,sway,sway_amount,twist_cos,random_value,index_f,k_f;
    UpdateSlotPanesAndEffectsData *data;
    char *light_data, *light_data2;
    Particle *effect;
    Moby *owner;
    f32 (*strip_row)[4],(*strip2Row)[4];
    s32 index=slot;

    if(!game_is_playing()) return;
    first=index*2;
    second=first+1;
    FastVecSub(delta,g_beam_targets[index],g_slot_pane_matrices[index][3]);
    spacing=FastVecLength(delta)*0.05f;
    if(g_beam_slot_state[index]==2){
        g_beam_slot_state[index]=3;
        for(j=0;j<20;j++){
            g_slot_pane_points[first][j][1]=g_slot_pane_points[first][j][2]=0;
            g_slot_pane_points[first][j][3]=1;
            g_slot_pane_points[first][j][0]=spacing*(f32)j;
            g_slot_pane_points[second][j][0]=g_slot_pane_points[first][j][0];
            g_slot_pane_points[second][j][1]=g_slot_pane_points[second][j][2]=0;
            g_slot_pane_points[second][j][3]=1;
        }
    }
    g_beam_wave_angles[index]=FastAddRotations(g_beam_wave_angles[index],DEG(10));
    g_beam_twist_angles[index]=fast_subtract_rotations(g_beam_twist_angles[index],DEG(46));
    g_beam_sway_angles[index]=FastAddRotations(g_beam_sway_angles[index],0.05236f);
    vec_copy((point), g_slot_pane_matrices[index][3]);
    vec_scale_to_length(step,delta,spacing);
    previous=0;
    advance=0;
    angleStep=(360.0f/(IntToFloat(20)*0.5f))*DEG(1);
    for(i=0;i<19;i++){
        half=(advance+spacing)*0.5f;
        height=0;
        if(i>0){
            height=coll_probe_ground_height_below(point,0,0.5f)+g_ground_probe_height_offset;
            owner=g_hero.ship_moby;
            if(owner && g_collision_hit_l08.moby==owner) height=owner->position[2];
            height=point[2]-height;
            if(previous+half<height) height=previous+half;
            else if(height>0) height=(height+previous)*0.5f;
            advance=height-previous;
            previous=height;
        }
        FastVecAdd(point,point,step);
        index_f=(f32)i;
        weight=(IntToFloat(i)/IntToFloat(20))*0.3f+0.1f;
        wave=math_wrap_angle_to_pi(g_beam_wave_angles[index]+index_f*angleStep);
        weight=weight*FastSin(wave);
        strip_row=g_slot_pane_points[first];
        strip_row[i][1]=0;
        strip_row[i][3]=1;
        strip_row[i][0]=spacing*index_f;
        strip_row[i][2]=weight-height;
    }
    qcopy_nc(basis[3],g_slot_pane_matrices[index][3]);
    FastVecSub(enddelta,g_beam_targets[index],basis[3]);
    vec_scale_to_length(basis[0],enddelta,1.0f);
    FastVecCross(basis[1],basis[0],g_hero.gravity_dir);
    vec_scale_to_length(basis[1],basis[1],-1.0f);
    FastVecCross(basis[2],basis[1],basis[0]);
    transform_vector(end,g_slot_pane_points[first][18],basis);
    vec_copy(g_beam_end_positions[index], (end));
    strip2Row=g_slot_pane_points[second];
    for(k=0;k<19;k++){
        k_f=(f32)k;
        (*strip2Row)[2]=0;
        twist=math_wrap_angle_to_pi(g_beam_twist_angles[index]+k_f*DEG(57));
        sway=math_wrap_angle_to_pi(g_beam_sway_angles[index]+k_f*0.20944f);
        sway_amount=FastSin(sway)*0.5f;
        twist_cos=FastSin(twist);
        random_value=math_random_signed_float_range(0,0.2f);
        (*strip2Row)[2]=g_slot_pane_points[first][k][2];
        (*strip2Row)[2]=(*strip2Row)[2]+sway_amount*twist_cos+random_value;
        (*strip2Row)[1]=FastCos(twist)*0.3f;
        (*strip2Row)[3]=1;
        (*strip2Row)[0]=spacing*k_f;
        strip2Row++;
    }
    random_value=math_random_float_range(0.03f,0.12f);
    *(VecQuad *)velocity=0;
    velocity[0]=1;
    velocity[3]=1;
    velocity[1]=math_random_float_range(-1,1);
    velocity[2]=math_random_float_range(-1,1);
    vec_scale_to_length(velocity,velocity,random_value);
    matrix_mul_vec3(velocity,velocity,g_slot_pane_matrices[index]);
    part_spawn_short_lived_pal(g_slot_pane_matrices[index][3],velocity,127,g_beam_slot_key[index]);
    if(!math_random_int_below(3)){
        FastVecScale(temp,g_slot_pane_matrices[index],0.3f);
        FastVecAdd(temp,temp,g_slot_pane_matrices[index][3]);
        effect=part_spawn_short_lived_pal(temp,(float *)&g_zero_vector_l08,127,g_beam_slot_key[index]);
        if(effect){
            effect->timer=3;
            effect->size=120000.0f;
            data=effect->data;
            data->unk_10=1.0f/IntToFloat(3);
            data->unk_18=0x7F7F7F;
            if(g_beam_modes[index]==1) data->unk_16=1;
        }
    }
    math_random_float_range(0.01f,0.05f);
    part_spawn_random_direction_effect(velocity,0.01f,0.05f);
    part_spawn_short_lived_pal(end,velocity,127,g_beam_slot_key[index]);
    if(!math_random_int_below(3)){
        effect=part_spawn_short_lived_pal(end,(float *)&g_zero_vector_l08,127,g_beam_slot_key[index]);
        if(effect){
            effect->timer=3;
            effect->size=120000.0f;
            data=effect->data;
            data->unk_10=1.0f/IntToFloat(3);
            data->unk_18=0x7F7F7F;
            if(g_beam_modes[index]==1) data->unk_16=2;
        }
    }
    if(g_beam_light_masks[index]){
        if(g_beam_light_masks[index]&1){
            vec_copy((temp), g_slot_pane_matrices[index][3]);
            temp[2]-=0.25f;
            if(g_beam_start_light_ids[index]==-1) g_beam_start_light_ids[index]=part_alloc_effect_slot_2_l00(temp,g_beam_light_radius,0,2,1,2);
            light=g_beam_start_light_ids[index];
            if(light>=0){
                light_data=(char *)&g_point_lights_l08[light];
                vec_copy(light_data+0x10, (temp));
                *(f32 *)(light_data+0x1C)=g_beam_light_radius;
            }
        }
        if(g_beam_light_masks[index]&2){
            end[2]+=0.5f;
            if(g_beam_end_light_ids[index]==-1) g_beam_end_light_ids[index]=part_alloc_effect_slot_2_l00(end,g_beam_light_radius,0,2,1,2);
            light=g_beam_end_light_ids[index];
            if(light>=0){
                light_data2=(char *)&g_point_lights_l08[light];
                vec_copy(light_data2+0x10, (end));
                *(f32 *)(light_data2+0x1C)=g_beam_light_radius;
            }
        }
    }
}
