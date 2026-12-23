#include "common.h"
extern void aim_get_target_heading_distances(void *, void *, f32 *, f32 *, f32 *);
extern void moby_set_state(void *, s32, s32);
extern void anim_start_blended(void *, s32, s32, s32);
extern s32 flag_set_first_pending(void *);
extern f32 *arena_get_center_point(s32);
extern f32 math_signed_triangle_area(void *, void *, void *);
extern f32 math_fabs(f32);
extern void vec_clear_128(void *);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, f32);
extern f32 math_fast_sin_or_cos_a(f32), math_fast_sin_or_cos_b(f32), IntToFloat(s32);
extern void copy_matrix3x4(void *, void *), multiply_matrix3x3(void *, void *, void *);
extern void mat_build_direction_roll(void *, void *, f32);
extern f32 moby_get_anim_value(void *);
extern s32 math_random_int_below(s32);
extern void joba_enemy_return_state(void *), joba_enemy_choose_attack_state(void *), joba_enemy_enter_hit_reaction(void *);
extern void joba_enemy_reset(void *), joba_enemy_set_counters_one(void *), joba_enemy_set_counters_two(void *), joba_enemy_clear_counters(void *);
extern int arena_launch_fighter_toward_target(s32, void *);
extern s32 arena_get_fighter_count(s32);
extern void moby_set_anim_type_three(void *, s32, s32);
extern char *SpawnExplosion(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, s32, s32, s32, s32);
extern int snd_play_from_class_bank(s32, s32, void *, s32);
extern u8 g_hero_l11_state_data[];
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
extern f32 g_joba_damage_threshold __attribute__((sda));
extern s32 g_joba_move_frame_count __attribute__((sda));
extern f32 g_joba_move_distance __attribute__((sda));
extern f32 g_joba_height_tolerance __attribute__((sda));
#define F(p,o) (*(f32 *)((u8 *)(p)+(o)))
#define W(p,o) (*(s32 *)((u8 *)(p)+(o)))
#define H(p,o) (*(s16 *)((u8 *)(p)+(o)))
#define U(p,o) (*(u16 *)((u8 *)(p)+(o)))
/* Blends the moby into the given animation unless it is already playing it. */
static __inline__ void SetAnimation(u8 *moby, s32 animation, s32 mode, s32 blend)
{
    if (moby[0x43] != animation) anim_start_blended(moby, animation, mode, blend);
}
/* The two 16-bit counters at +0x278 and +0x27A, read as one value. */
static __inline__ unsigned long CounterPair(u8 *state)
{
    return *(u32 *)(state + 0x278);
}
/* State machine: self[0x20] picks the state and self[0xBC] holds the sub-state. Each state's
   setup runs when func_002B3868 reports the object's first pending flag as newly set. */
/* Runs the enemy's main state machine: waiting, turning, attacking, taking a hit and
   dying, and switches its animations to match. */
void joba_enemy_update_state_machine(u8 *self) {
    u8 *pvars = *(u8 **)(self + 0x68);
    u8 target_point[16] __attribute__((aligned(16)));
    u8 work_matrix[64] __attribute__((aligned(16)));
    u8 roll_matrix[48] __attribute__((aligned(16)));
    f32 a,target_distance,c;
    f32 anim_frame, orbit_radius;
    f32 *arena_center;
    aim_get_target_heading_distances(self,target_point,&a,&target_distance,&c);
    switch (self[0x20]) {
    case 1:
        if (!self[0x42]) U(self,0x34) |= 0x46;
        break;
    case 2:
        moby_set_state(self,4,-1);
        joba_enemy_enter_hit_reaction(self);
        break;
    case 3:
        if (flag_set_first_pending(self)) { SetAnimation(self,8,0,10); }
        if (self[0x60] & 2) moby_set_state(self,self[0x94],H(*(u8 **)(self+0x68),0x294));
        break;
    /* Turn around the arena center. Change height (state 5) when the hero is at about the same
       height as the moby, otherwise attack when in range. */
    case 4:
        if (flag_set_first_pending(self)) {
            u8 *moby_position=self+0x10;
            arena_center = arena_get_center_point(W(self,0xB8));
            if (math_signed_triangle_area(target_point,moby_position,arena_center) > 0) {
                self[0xBC] = 1;
                if (self[0x95] == 1) SetAnimation(self,1,0,10);
                else SetAnimation(self,2,0,10);
                F(self,0x48) = g_joba_state_value_b;
            } else {
                self[0xBC] = 0;
                if (self[0x95] == 1) SetAnimation(self,2,0,10);
                else SetAnimation(self,1,0,10);
                F(self,0x48) = g_joba_state_value_b;
            }
        }
        if (math_fabs(F(g_hero_l11_state_data,8) - F(self,0x18)) < g_joba_height_tolerance) moby_set_state(self,5,-1);
        else if (target_distance > g_joba_attack_min_value && target_distance < g_joba_attack_max_value) joba_enemy_choose_attack_state(self);
        break;
    /* Fly to the other height while the moby angle turns half a circle; the distance from the
       arena center shrinks and grows back. */
    case 5:
        if (flag_set_first_pending(self)) {
            self[0xBC]=0; SetAnimation(self,9,0,10);
            vec_clear_128(pvars+0x1E0);
            if (self[0x95] == 2) F(pvars,0x1E8)=g_joba_move_distance / (f32)g_joba_move_frame_count;
            else F(pvars,0x1E8)=-g_joba_move_distance / (f32)g_joba_move_frame_count;
            F(pvars,0x270)=3.1415927410125732f / (f32)g_joba_move_frame_count;
            H(pvars,0x298)=0;
        } else if (self[0xBC] == 0) {
            if (self[0x60]&2) { self[0xBC]=1; SetAnimation(self,10,0,0); }
        } else if (self[0xBC] == 1) {
            if (U(self,0x96) > (g_joba_move_frame_count >> 1)) self[0xBC]=2;
        } else if (self[0xBC] == 2) {
            if (U(self,0x96) > g_joba_move_frame_count-10) {
                self[0xBC]=3; SetAnimation(self,9,4,0); F(self,0x48)=-1;
            }
        } else if (self[0xBC] == 3) {
            if (moby_get_anim_value(self) < 2) {
                if (F(self,0x18)>490) moby_set_state(self,4,1);
                else moby_set_state(self,4,2);
            }
        }
        FastVecAdd(self+0x10,self+0x10,pvars+0x1E0);
        mat_build_direction_roll(work_matrix,self+0xE0,F(pvars,0x270));
        copy_matrix3x4(roll_matrix,work_matrix);
        multiply_matrix3x3(self+0xC0,roll_matrix,self+0xC0);
        orbit_radius=g_joba_orbit_radius*(1-(H(pvars,0x298)*2.0f)/IntToFloat(g_joba_move_frame_count))*(1-(H(pvars,0x298)*2.0f)/IntToFloat(g_joba_move_frame_count));
        F(self,0x10)=orbit_radius*math_fast_sin_or_cos_a(F(pvars,0x250))+arena_get_center_point(W(self,0xB8))[0];
        F(self,0x14)=orbit_radius*math_fast_sin_or_cos_b(F(pvars,0x250))+arena_get_center_point(W(self,0xB8))[1];
        U(pvars,0x298)++;
        break;
    case 6:
        if (flag_set_first_pending(self)) {
            SetAnimation(self,3,0,10); H(pvars,0x296)=0; self[0xBC]=0; joba_enemy_set_counters_one(self);
        }
        anim_frame=moby_get_anim_value(self);
        if (!self[0xBC] && CounterPair(pvars)==0x10001 && self[0x42]==3 && anim_frame>30) {
            joba_enemy_set_counters_two(self); self[0xBC]=1;
        } else if (self[0xBC]==1 && self[0x42]==3 && (self[0x60]&2)) {
            SetAnimation(self,0,0,10); self[0xBC]=2;
        } else if (self[0xBC]==2 && CounterPair(pvars)==0) {
            joba_enemy_return_state(self); if (H(pvars,0x296)) joba_enemy_enter_hit_reaction(self);
        }
        break;
    /* Send fighters at intervals until the arena is full or the time limit passes. */
    case 7:
        if (flag_set_first_pending(self)) { SetAnimation(self,4,0,10); self[0xBC]=0; joba_enemy_set_counters_one(self); }
        switch (self[0xBC]) {
        case 0:
            if (self[0x60]&2) { SetAnimation(self,5,0,10); self[0xBC]=1; U(self,0x96)=g_joba_slam_frame_period-1; }
            break;
        case 1:
            if (U(self,0x96) % g_joba_slam_frame_period == 0) {
                u8 *offset=work_matrix;
                u8 *my_position=self+0x10;
                arena_center=arena_get_center_point(W(self,0xB8));
                FastVecSub(offset,my_position,arena_center);
                W(work_matrix,8)=0;
                vec_scale_to_length(offset,offset,g_joba_push_length);
                arena_center=arena_get_center_point(W(self,0xB8));
                FastVecAdd(offset,offset,arena_center);
                if (self[0x95]==2) F(work_matrix,8)=F(self,0x18)+g_joba_height_offset;
                else if (self[0x95]==1) F(work_matrix,8)=F(self,0x18)-g_joba_height_offset;
                arena_launch_fighter_toward_target(W(self,0xB8),work_matrix);
            }
            if (arena_get_fighter_count(W(self,0xB8)) >= g_joba_max_fighter_count || U(self,0x96)>g_joba_charge_frame_limit) {
                SetAnimation(self,6,0,10); self[0xBC]=2;
            }
            if (math_fabs(F(g_hero_l11_state_data,8)-F(self,0x18)) < g_joba_height_tolerance) moby_set_state(self,5,-1);
            break;
        case 2:
            if (self[0x60]&2) joba_enemy_return_state(self);
            break;
        }
        break;
    case 8:
        if (flag_set_first_pending(self)) {
            SetAnimation(self,7,0,3);
            if (U(pvars,0x278)<2 && U(pvars,0x27A)<2) { self[0xBC]=0; H(pvars,0x296)=0; joba_enemy_set_counters_one(self); }
            else self[0xBC]=3;
            if (F(pvars,0x20)<=0) moby_set_state(self,9,-1);
        }
        anim_frame=moby_get_anim_value(self);
        if (self[0xBC]==0 && CounterPair(pvars)==0x10001 && self[0x42]==7 && anim_frame>32) {
            joba_enemy_set_counters_two(self); self[0xBC]=1;
        } else if (self[0xBC]==1 && self[0x42]==7 && (self[0x60]&2)) {
            SetAnimation(self,0,0,10); self[0xBC]=2;
        } else if (self[0xBC]==2 && CounterPair(pvars)==0) {
            joba_enemy_return_state(self); if (H(pvars,0x296)) joba_enemy_enter_hit_reaction(self);
        } else if (self[0xBC]==3 && self[0x42]==7 && (self[0x60]&2)) joba_enemy_return_state(self);
        break;
    /* Death: drift toward the arena center while falling, then explode. */
    case 9:
        if (flag_set_first_pending(self)) {
            arena_center=arena_get_center_point(W(self,0xB8));
            FastVecSub(pvars+0x1E0,arena_center,self+0x10);
            W(pvars,0x1E8)=0;
            vec_scale_to_length(pvars+0x1E0,pvars+0x1E0,0.1666666716337204f);
            F(self,0x48)=g_joba_state_value_a;
            joba_enemy_clear_counters(self);
            U(self,0x34)&=0xEFFF;
        }
        F(pvars,0x1E8)-=0.0027777778450399637f;
        FastVecAdd(self+0x10,self+0x10,pvars+0x1E0);
        arena_center=arena_get_center_point(W(self,0xB8));
        if (F(self,0x18)<arena_center[2]+5 || !math_random_int_below(0x1C2) || U(self,0x96)>=301) {
            moby_set_anim_type_three(self,0,-1);
            joba_enemy_reset(self);
            SpawnExplosion(self+0x10,0,25,15,30,20,30,0,3,0,1,1,0,0);
            snd_play_from_class_bank(0,0,self,0xDF7);
        }
        break;
    }
}
