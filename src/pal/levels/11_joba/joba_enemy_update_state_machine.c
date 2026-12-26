#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct JobaEnemy2PalVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ u8 pad_24[0x1C4];
    /* 0x1E8 */ f32 unk_1E8;
    /* 0x1EC */ u8 pad_1EC[0x64];
    /* 0x250 */ f32 unk_250;
    /* 0x254 */ u8 pad_254[0x1C];
    /* 0x270 */ f32 roll;
    /* 0x274 */ u8 pad_274[0x4];
    /* 0x278 */ u32 unk_278;
    /* 0x27C */ u8 pad_27C[0x1A];
    /* 0x296 */ s16 unk_296;
    /* 0x298 */ s16 unk_298;
} JobaEnemy2PalVars;

extern void aim_get_target_heading_distances(void *, void *, f32 *, f32 *, f32 *);
extern void moby_set_state(void *, s32, s32);
extern void anim_start_blended_pal(void *, s32, s32, s32);
extern s32 flag_set_first_pending(void *);
extern f32 *arena_get_center_point(s32);
extern f32 math_signed_triangle_area(void *, void *, void *);
extern f32 math_fabs(f32);
extern void vec_clear_128(void *);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, f32);
extern f32 FastCos(f32), FastSin(f32), IntToFloat(s32);
extern void copy_matrix3x4(void *, void *), multiply_matrix3x3(void *, void *, void *);
extern void mat_build_direction_roll(void *, void *, f32);
extern f32 moby_get_anim_value(void *);
extern s32 math_random_int_below(s32);
extern void joba_enemy_return_state(void *), joba_enemy_choose_attack_state(void *), joba_enemy_enter_hit_reaction(void *);
extern void joba_enemy_reset(void *), joba_enemy_set_counters_one(void *), joba_enemy_set_counters_two(void *), joba_enemy_clear_counters(void *);
extern int arena_launch_fighter_toward_target_pal(s32, void *);
extern s32 arena_get_fighter_count(s32);
extern void moby_set_anim_type_three_pal(void *, s32, s32);
extern char *SpawnExplosion_pal(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, s32, s32, s32, s32);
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
static __inline__ void SetAnimation(u8 *p, s32 animation, s32 mode, s32 blend)
{
    if (p[0x43] != animation) anim_start_blended_pal(p, animation, mode, blend);
}
/* The two 16-bit counters at +0x278 and +0x27A, read as one value. */
static __inline__ unsigned long CounterPair(JobaEnemy2PalVars *state)
{
    return state->unk_278;
}
/* func_PAL_L11_003F61F8, the PAL copy of func_L11_003F1F48: the same C, where the frame counts
   and rates are rescaled for 50 Hz. */
/* State machine: self[0x20] picks the state and self[0xBC] holds the sub-state. Each state's
   setup runs when func_002B3868 reports the object's first pending flag as newly set. */
void joba_enemy_update_state_machine_pal(Moby *self) {
    JobaEnemy2PalVars *state = self->pvars;
    u8 query[16] __attribute__((aligned(16)));
    u8 vector[64] __attribute__((aligned(16)));
    u8 matrix[48] __attribute__((aligned(16)));
    f32 heading_a,heading_b,heading_c;
    f32 anim_value, amplitude;
    f32 *pos;
    aim_get_target_heading_distances(self,query,&heading_a,&heading_b,&heading_c);
    switch (self->state) {
    case 1:
        if (!self->seq) *(u16 *)((u8 *)self + 0x34) |= 0x46;
        break;
    case 2:
        moby_set_state(self,4,-1);
        joba_enemy_enter_hit_reaction(self);
        break;
    case 3:
        if (flag_set_first_pending(self)) { SetAnimation(self,8,0,8); }
        if (self->anim_flags & MOBY_ANIM_ENDED) moby_set_state(self,self->prev_state,*(s16 *)((u8 *)self->pvars + 0x294));
        break;
    case 4:
        if (flag_set_first_pending(self)) {
            u8 *here=self->position;
            pos = arena_get_center_point(*(s32 *)((u8 *)self + 0xB8));
            if (math_signed_triangle_area(query,here,pos) > 0) {
                self->unk_BC = 1;
                if (self->behavior == 1) SetAnimation(self,1,0,8);
                else SetAnimation(self,2,0,8);
                *(f32 *)((u8 *)self + 0x48) = g_joba_state_value_b;
            } else {
                self->unk_BC = 0;
                if (self->behavior == 1) SetAnimation(self,2,0,8);
                else SetAnimation(self,1,0,8);
                *(f32 *)((u8 *)self + 0x48) = g_joba_state_value_b;
            }
        }
        if (math_fabs(*(f32 *)((u8 *)g_hero_l11_state_data + 8) - *(f32 *)((u8 *)self + 0x18)) < g_joba_height_tolerance) moby_set_state(self,5,-1);
        else if (heading_b > g_joba_attack_min_value && heading_b < g_joba_attack_max_value) joba_enemy_choose_attack_state(self);
        break;
    case 5:
        if (flag_set_first_pending(self)) {
            self->unk_BC=0; SetAnimation(self,9,0,8);
            vec_clear_128((u8 *)state+0x1E0);
            if (self->behavior == 2) state->unk_1E8=g_joba_move_distance / (f32)((g_joba_move_frame_count * 5 + 2) / 6);
            else state->unk_1E8=-g_joba_move_distance / (f32)((g_joba_move_frame_count * 5 + 2) / 6);
            state->roll=3.1415927410125732f / (f32)((g_joba_move_frame_count * 5 + 2) / 6);
            state->unk_298=0;
        } else if (self->unk_BC == 0) {
            if (self->anim_flags&MOBY_ANIM_ENDED) { self->unk_BC=1; SetAnimation(self,10,0,0); }
        } else if (self->unk_BC == 1) {
            if (*(u16 *)((u8 *)self + 0x96) > ((g_joba_move_frame_count >> 1) * 5 + 2) / 6) self->unk_BC=2;
        } else if (self->unk_BC == 2) {
            if (*(u16 *)((u8 *)self + 0x96) > ((g_joba_move_frame_count - 10) * 5 + 2) / 6) {
                self->unk_BC=3; SetAnimation(self,9,4,0); *(f32 *)((u8 *)self + 0x48)=-1;
            }
        } else if (self->unk_BC == 3) {
            if (moby_get_anim_value(self) < 2) {
                if (*(f32 *)((u8 *)self + 0x18)>490) moby_set_state(self,4,1);
                else moby_set_state(self,4,2);
            }
        }
        FastVecAdd(self->position,self->position,(u8 *)state+0x1E0);
        mat_build_direction_roll(vector,self->rot_rows[2],state->roll);
        copy_matrix3x4(matrix,vector);
        multiply_matrix3x3(self->rot_rows,matrix,self->rot_rows);
        amplitude=g_joba_orbit_radius*(1-(state->unk_298*2.0f)/IntToFloat(g_joba_move_frame_count))*(1-(state->unk_298*2.0f)/IntToFloat(g_joba_move_frame_count));
        *(f32 *)((u8 *)self + 0x10)=amplitude*FastCos(state->unk_250)+arena_get_center_point(*(s32 *)((u8 *)self + 0xB8))[0];
        *(f32 *)((u8 *)self + 0x14)=amplitude*FastSin(state->unk_250)+arena_get_center_point(*(s32 *)((u8 *)self + 0xB8))[1];
        state->unk_298++;
        break;
    case 6:
        if (flag_set_first_pending(self)) {
            SetAnimation(self,3,0,8); state->unk_296=0; self->unk_BC=0; joba_enemy_set_counters_one(self);
        }
        anim_value=moby_get_anim_value(self);
        if (!self->unk_BC && CounterPair(state)==0x10001 && self->seq==3 && anim_value>30) {
            joba_enemy_set_counters_two(self); self->unk_BC=1;
        } else if (self->unk_BC==1 && self->seq==3 && (self->anim_flags&MOBY_ANIM_ENDED)) {
            SetAnimation(self,0,0,8); self->unk_BC=2;
        } else if (self->unk_BC==2 && CounterPair(state)==0) {
            joba_enemy_return_state(self); if (state->unk_296) joba_enemy_enter_hit_reaction(self);
        }
        break;
    case 7:
        if (flag_set_first_pending(self)) { SetAnimation(self,4,0,8); self->unk_BC=0; joba_enemy_set_counters_one(self); }
        switch (self->unk_BC) {
        case 0:
            if (self->anim_flags&MOBY_ANIM_ENDED) { SetAnimation(self,5,0,8); self->unk_BC=1; *(u16 *)((u8 *)self + 0x96)=(g_joba_slam_frame_period * 5 + 2) / 6 - 1; }
            break;
        case 1:
            if (*(u16 *)((u8 *)self + 0x96) % ((g_joba_slam_frame_period * 5 + 2) / 6) == 0) {
                u8 *v=vector;
                u8 *position=self->position;
                pos=arena_get_center_point(*(s32 *)((u8 *)self + 0xB8));
                FastVecSub(v,position,pos);
                *(s32 *)((u8 *)vector + 8)=0;
                vec_scale_to_length(v,v,g_joba_push_length);
                pos=arena_get_center_point(*(s32 *)((u8 *)self + 0xB8));
                FastVecAdd(v,v,pos);
                if (self->behavior==2) *(f32 *)((u8 *)vector + 8)=*(f32 *)((u8 *)self + 0x18)+g_joba_height_offset;
                else if (self->behavior==1) *(f32 *)((u8 *)vector + 8)=*(f32 *)((u8 *)self + 0x18)-g_joba_height_offset;
                arena_launch_fighter_toward_target_pal(*(s32 *)((u8 *)self + 0xB8),vector);
            }
            if (arena_get_fighter_count(*(s32 *)((u8 *)self + 0xB8)) >= g_joba_max_fighter_count || *(u16 *)((u8 *)self + 0x96)>(g_joba_charge_frame_limit * 5 + 2) / 6) {
                SetAnimation(self,6,0,8); self->unk_BC=2;
            }
            if (math_fabs(*(f32 *)((u8 *)g_hero_l11_state_data + 8)-*(f32 *)((u8 *)self + 0x18)) < g_joba_height_tolerance) moby_set_state(self,5,-1);
            break;
        case 2:
            if (self->anim_flags&MOBY_ANIM_ENDED) joba_enemy_return_state(self);
            break;
        }
        break;
    case 8:
        if (flag_set_first_pending(self)) {
            SetAnimation(self,7,0,2);
            if (*(u16 *)&state->unk_278<2 && *(u16 *)((u8 *)state + 0x27A)<2) { self->unk_BC=0; state->unk_296=0; joba_enemy_set_counters_one(self); }
            else self->unk_BC=3;
            if (state->unk_20<=0) moby_set_state(self,9,-1);
        }
        anim_value=moby_get_anim_value(self);
        if (self->unk_BC==0 && CounterPair(state)==0x10001 && self->seq==7 && anim_value>32) {
            joba_enemy_set_counters_two(self); self->unk_BC=1;
        } else if (self->unk_BC==1 && self->seq==7 && (self->anim_flags&MOBY_ANIM_ENDED)) {
            SetAnimation(self,0,0,8); self->unk_BC=2;
        } else if (self->unk_BC==2 && CounterPair(state)==0) {
            joba_enemy_return_state(self); if (state->unk_296) joba_enemy_enter_hit_reaction(self);
        } else if (self->unk_BC==3 && self->seq==7 && (self->anim_flags&MOBY_ANIM_ENDED)) joba_enemy_return_state(self);
        break;
    case 9:
        if (flag_set_first_pending(self)) {
            pos=arena_get_center_point(*(s32 *)((u8 *)self + 0xB8));
            FastVecSub((u8 *)state+0x1E0,pos,self->position);
            state->unk_1E8=0;
            vec_scale_to_length((u8 *)state+0x1E0,(u8 *)state+0x1E0,0.20000002f);
            *(f32 *)((u8 *)self + 0x48)=g_joba_state_value_a;
            joba_enemy_clear_counters(self);
            *(u16 *)((u8 *)self + 0x34)&=0xEFFF;
        }
        state->unk_1E8-=0.004f;
        FastVecAdd(self->position,self->position,(u8 *)state+0x1E0);
        pos=arena_get_center_point(*(s32 *)((u8 *)self + 0xB8));
        if (*(f32 *)((u8 *)self + 0x18)<pos[2]+5 || !math_random_int_below(0x1C2) || *(u16 *)((u8 *)self + 0x96)>=301) {
            moby_set_anim_type_three_pal(self,0,-1);
            joba_enemy_reset(self);
            SpawnExplosion_pal(self->position,0,25,15,30,20,30,0,3,0,1,1,0,0);
            snd_play_from_class_bank(0,0,self,0xDF7);
        }
        break;
    }
}
