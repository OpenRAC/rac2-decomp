#include "common.h"
#include "structs/hero.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "pvars/arachnoid.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "game/math.h"

extern void anim_start_blended_pal(void *, s32, s32, s32);
extern f32 *arena_get_center_point(Moby *);
extern f32 math_signed_triangle_area(void *, void *, void *);
extern void mat_build_direction_roll(void *, void *, f32);
extern void joba_enemy_return_state(void *), joba_enemy_choose_attack_state(void *), joba_enemy_enter_hit_reaction(void *);
extern void joba_enemy_reset(void *), arachnoid_ready_beams(void *), arachnoid_charge_beams(void *), arachnoid_stop_beams(void *);
extern int arena_launch_fighter_toward_target_pal(Moby *, void *);
extern s32 arena_get_fighter_count(Moby *);
extern void moby_set_anim_type_three_pal(void *, s32, s32);
extern char *SpawnExplosion_pal(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, s32, s32, s32, s32);
extern f32 g_joba_attack_min_value __attribute__((sda));
extern f32 g_joba_attack_max_value __attribute__((sda));
extern f32 g_joba_orbit_radius __attribute__((sda));
extern s32 g_joba_slam_frame_period __attribute__((sda));
extern s32 g_joba_charge_frame_limit __attribute__((sda));
extern f32 g_joba_push_length __attribute__((sda));
extern f32 g_joba_height_offset __attribute__((sda));
extern s32 g_joba_max_fighter_count __attribute__((sda));
extern f32 g_joba_state_value_a __attribute__((sda));
extern f32 g_joba_state_value_b __attribute__((sda));
extern s32 g_joba_move_frame_count __attribute__((sda));
extern f32 g_joba_move_distance __attribute__((sda));
extern f32 g_joba_height_tolerance __attribute__((sda));
static __inline__ void SetAnimation(Moby *moby, s32 animation, s32 mode, s32 blend)
{
    if (moby->next_seq != animation) anim_start_blended_pal(moby, animation, mode, blend);
}
/* The two 16-bit counters at +0x278 and +0x27A, read as one value. */
static __inline__ unsigned long CounterPair(ArachnoidVars *state)
{
    return *(u32 *)state->beam_state;
}
/* joba_enemy_update_state_machine_pal, the PAL copy of joba_enemy_update_state_machine: the same C, where the frame counts
   and rates are rescaled for 50 Hz. */
/* State machine: self[0x20] picks the state and self[0xBC] holds the sub-state. Each state's
   setup runs when moby_enters_state reports the object's first pending flag as newly set. */
void joba_enemy_update_state_machine_pal(Moby *self) {
    ArachnoidVars *state = self->pvars;
    u8 target_point[16] __attribute__((aligned(16)));
    u8 work_matrix[64] __attribute__((aligned(16)));
    u8 roll_matrix[48] __attribute__((aligned(16)));
    f32 a,target_distance,c;
    f32 anim_frame, orbit_radius;
    f32 *arena_center;
    aim_get_target_heading_distances(self,target_point,&a,&target_distance,&c);
    switch (self->state) {
    case ARACHNOID_BEAM_READY:
        if (!self->seq) self->flags |= MOBY_NO_UPDATE | MOBY_NO_BOUNDS | MOBY_NO_ANIM;
        break;
    case ARACHNOID_BEAM_CHARGES:
        moby_set_state(self,ARACHNOID_BEAM_HOLDS,-1);
        joba_enemy_enter_hit_reaction(self);
        break;
    case ARACHNOID_BEAM_SHOOTS:
        if (moby_enters_state(self)) { SetAnimation(self,8,0,8); }
        if (self->anim_flags & MOBY_ANIM_ENDED) moby_set_state(self,self->prev_state,((ArachnoidVars *)self->pvars)->sub_state);
        break;
    case ARACHNOID_BEAM_HOLDS:
        if (moby_enters_state(self)) {
            u8 *moby_position=self->position;
            arena_center = arena_get_center_point(self->parent);
            if (math_signed_triangle_area(target_point,moby_position,arena_center) > 0) {
                self->command = 1;
                if (self->behavior == 1) SetAnimation(self,1,0,8);
                else SetAnimation(self,2,0,8);
                self->anim_speed = g_joba_state_value_b;
            } else {
                self->command = 0;
                if (self->behavior == 1) SetAnimation(self,2,0,8);
                else SetAnimation(self,1,0,8);
                self->anim_speed = g_joba_state_value_b;
            }
        }
        if (math_fabs(g_hero.motion.pos[2] - self->position[2]) < g_joba_height_tolerance) moby_set_state(self,ARACHNOID_BEAM_FOLLOWS,-1);
        else if (target_distance > g_joba_attack_min_value && target_distance < g_joba_attack_max_value) joba_enemy_choose_attack_state(self);
        break;
    case ARACHNOID_BEAM_FOLLOWS:
        if (moby_enters_state(self)) {
            self->command=0; SetAnimation(self,9,0,8);
            vec_clear_128(state->velocity);
            if (self->behavior == 2) state->velocity[2]=g_joba_move_distance / (f32)(PAL_FRAMES(g_joba_move_frame_count));
            else state->velocity[2]=-g_joba_move_distance / (f32)(PAL_FRAMES(g_joba_move_frame_count));
            state->roll=PI / (f32)(PAL_FRAMES(g_joba_move_frame_count));
            state->move_frames=0;
        } else if (self->command == 0) {
            if (self->anim_flags&MOBY_ANIM_ENDED) { self->command=1; SetAnimation(self,10,0,0); }
        } else if (self->command == 1) {
            if (self->state_time > PAL_FRAMES(g_joba_move_frame_count >> 1)) self->command=2;
        } else if (self->command == 2) {
            if (self->state_time > PAL_FRAMES(g_joba_move_frame_count - 10)) {
                self->command=3; SetAnimation(self,9,4,0); self->anim_speed=-1;
            }
        } else if (self->command == 3) {
            if (moby_get_anim_value(self) < 2) {
                if (self->position[2]>490) moby_set_state(self,ARACHNOID_BEAM_HOLDS,1);
                else moby_set_state(self,ARACHNOID_BEAM_HOLDS,2);
            }
        }
        FastVecAdd(self->position,self->position,state->velocity);
        mat_build_direction_roll(work_matrix,self->rot_rows[2],state->roll);
        copy_matrix3x4(roll_matrix,work_matrix);
        multiply_matrix3x3(self->rot_rows,roll_matrix,self->rot_rows);
        orbit_radius=g_joba_orbit_radius*(1-(state->move_frames*2.0f)/IntToFloat(g_joba_move_frame_count))*(1-(state->move_frames*2.0f)/IntToFloat(g_joba_move_frame_count));
        self->position[0]=orbit_radius*FastCos(state->orbit_angle)+arena_get_center_point(self->parent)[0];
        self->position[1]=orbit_radius*FastSin(state->orbit_angle)+arena_get_center_point(self->parent)[1];
        state->move_frames++;
        break;
    case 6:
        if (moby_enters_state(self)) {
            SetAnimation(self,3,0,8); state->was_hit=0; self->command=0; arachnoid_ready_beams(self);
        }
        anim_frame=moby_get_anim_value(self);
        if (!self->command && CounterPair(state)==0x10001 && self->seq==3 && anim_frame>30) {
            arachnoid_charge_beams(self); self->command=1;
        } else if (self->command==1 && self->seq==3 && (self->anim_flags&MOBY_ANIM_ENDED)) {
            SetAnimation(self,0,0,8); self->command=2;
        } else if (self->command==2 && CounterPair(state)==0) {
            joba_enemy_return_state(self); if (state->was_hit) joba_enemy_enter_hit_reaction(self);
        }
        break;
    case 7:
        if (moby_enters_state(self)) { SetAnimation(self,4,0,8); self->command=0; arachnoid_ready_beams(self); }
        switch (self->command) {
        case 0:
            if (self->anim_flags&MOBY_ANIM_ENDED) { SetAnimation(self,5,0,8); self->command=1; self->state_time=PAL_FRAMES(g_joba_slam_frame_period) - 1; }
            break;
        case 1:
            if (self->state_time % PAL_FRAMES(g_joba_slam_frame_period) == 0) {
                u8 *offset=work_matrix;
                u8 *my_position=self->position;
                arena_center=arena_get_center_point(self->parent);
                FastVecSub(offset,my_position,arena_center);
                *(s32 *)((u8 *)work_matrix + 8)=0;
                vec_scale_to_length(offset,offset,g_joba_push_length);
                arena_center=arena_get_center_point(self->parent);
                FastVecAdd(offset,offset,arena_center);
                if (self->behavior==2) *(f32 *)((u8 *)work_matrix + 8)=self->position[2]+g_joba_height_offset;
                else if (self->behavior==1) *(f32 *)((u8 *)work_matrix + 8)=self->position[2]-g_joba_height_offset;
                arena_launch_fighter_toward_target_pal(self->parent,work_matrix);
            }
            if (arena_get_fighter_count(self->parent) >= g_joba_max_fighter_count || self->state_time>PAL_FRAMES(g_joba_charge_frame_limit)) {
                SetAnimation(self,6,0,8); self->command=2;
            }
            if (math_fabs(g_hero.motion.pos[2]-self->position[2]) < g_joba_height_tolerance) moby_set_state(self,ARACHNOID_BEAM_FOLLOWS,-1);
            break;
        case 2:
            if (self->anim_flags&MOBY_ANIM_ENDED) joba_enemy_return_state(self);
            break;
        }
        break;
    case 8:
        if (moby_enters_state(self)) {
            SetAnimation(self,7,0,2);
            if (state->beam_state[0]<2 && state->beam_state[1]<2) { self->command=0; state->was_hit=0; arachnoid_ready_beams(self); }
            else self->command=3;
            if (state->info.health<=0) moby_set_state(self,9,-1);
        }
        anim_frame=moby_get_anim_value(self);
        if (self->command==0 && CounterPair(state)==0x10001 && self->seq==7 && anim_frame>32) {
            arachnoid_charge_beams(self); self->command=1;
        } else if (self->command==1 && self->seq==7 && (self->anim_flags&MOBY_ANIM_ENDED)) {
            SetAnimation(self,0,0,8); self->command=2;
        } else if (self->command==2 && CounterPair(state)==0) {
            joba_enemy_return_state(self); if (state->was_hit) joba_enemy_enter_hit_reaction(self);
        } else if (self->command==3 && self->seq==7 && (self->anim_flags&MOBY_ANIM_ENDED)) joba_enemy_return_state(self);
        break;
    case 9:
        if (moby_enters_state(self)) {
            arena_center=arena_get_center_point(self->parent);
            FastVecSub(state->velocity,arena_center,self->position);
            state->velocity[2]=0;
            vec_scale_to_length(state->velocity,state->velocity,PAL_SPEED(PER_SEC(10)));
            self->anim_speed=g_joba_state_value_a;
            arachnoid_stop_beams(self);
            self->flags&=0xEFFF;
        }
        state->velocity[2]-=0.004f;
        FastVecAdd(self->position,self->position,state->velocity);
        arena_center=arena_get_center_point(self->parent);
        if (self->position[2]<arena_center[2]+5 || !math_random_int_below(0x1C2) || self->state_time>=301) {
            moby_set_anim_type_three_pal(self,0,-1);
            joba_enemy_reset(self);
            SpawnExplosion_pal(self->position,0,25,15,30,20,30,0,3,0,1,1,0,0);
            snd_play_from_class_bank(0,0,self,0xDF7);
        }
        break;
    }
}
