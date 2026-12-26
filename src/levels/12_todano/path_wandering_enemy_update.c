#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct TodanoPathWanderingVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ u16 unk_24;
    /* 0x26 */ u8 pad_26[0xA];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ u8 pad_34[0x1C];
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ u8 pad_64[0x1C];
    /* 0x80 */ f32 unk_80;
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ s32 unk_88;
    /* 0x8C */ u8 pad_8C[0x10];
    /* 0x9C */ void *unk_9C;
    /* 0xA0 */ u8 pad_A0[0xA0];
    /* 0x140 */ f32 unk_140[4];
    /* 0x150 */ f32 unk_150[4];
    /* 0x160 */ u8 pad_160[0x18];
    /* 0x178 */ f32 unk_178;
    /* 0x17C */ u8 pad_17C[0x11C];
    /* 0x298 */ s32 unk_298;
    /* 0x29C */ s32 cuboid_index;
    /* 0x2A0 */ f32 unk_2A0[4];
    /* 0x2B0 */ s32 number;
    /* 0x2B4 */ s32 target;
    /* 0x2B8 */ s32 unk_2B8;
    /* 0x2BC */ f32 phase;
    /* 0x2C0 */ s32 unk_2C0;
    /* 0x2C4 */ s32 unk_2C4;
    /* 0x2C8 */ s32 unk_2C8;
    /* 0x2CC */ u8 pad_2CC[0x4];
    /* 0x2D0 */ f32 unk_2D0[4];
    /* 0x2E0 */ u8 pad_2E0[0x80];
    /* 0x360 */ s32 extent;
} TodanoPathWanderingVars;


extern struct { u8 pad[0x464]; u8 flags[0]; } g_object_flags, g_wanderer_flag_table;
extern u8 g_moby_nibble_table[], g_moby_group_flags[], g_hero_prev_position[], g_wanderer_ground_hit[];
extern u8 g_collected_item_flags[] __attribute__((sda));
extern s32 g_current_map_index MACRO_ADDR;
extern s32 D_001A79F0_gp SDATA(D_001A79F0);
extern u8 *g_moby_list_start MACRO_ADDR;
extern u8 *D_L12_001B2E9C_gp SDATA(D_L12_001B2E9C);
extern s32 *g_path_zone_table[];
extern s32 g_frame_l12_counter MACRO_ADDR;
extern s32 D_L12_001B29C8_gp SDATA(D_L12_001B29C8);
extern f32 g_wanderer_speed_scale __attribute__((sda)), g_wanderer_timer_rate __attribute__((sda)), g_wanderer_slow_move_rate __attribute__((sda)), g_wanderer_fast_move_rate __attribute__((sda));
extern f32 g_wanderer_spin_rate __attribute__((sda)), g_wanderer_smooth_target __attribute__((sda));
extern s32 g_wanderer_pulse_colors[] __attribute__((sda));
extern void DeleteMoby(void *), helper_clear_states(void *), beam_restore_child_collision(void *);
extern s32 helper_has_live_object(void *);
extern f32 fast_vec_dist(void *, void *), vec_distance_xy(void *, void *);
extern void moby_update_ground_check(void *), moby_set_state(void *,s32,s32);
extern void anim_start_blended(void *,s32,s32,s32);
extern s32 math_random_int_below(s32), flag_set_first_pending(void *), flag_is_third_pending_set(void *);
extern f32 math_step_int_toward_target(s32 *,s32,s32);
extern void moby_set_controller_speed_limits(void *,f32,f32,f32,f32);
extern s32 moby_l01_turn_toward_target(void *,void *), path_pick_random_visible_point(void *,s32), path_find_visible_point(void *);
extern void spark_timer_restart_sound(void *), path_find_nearby_point_at_hero_height(void *);
extern s32 CollLine(void *,void *,s32,void *,s32);
extern f32 FastVecDot(void *,void *), fast_arc_tan(f32,f32);
extern s32 moby_start_effect_from_entry(void *,f32);
extern void pushable_moby_update(void *,void *,f32,f32,f32,s32);
extern s32 moby_pack_handle(void *), IsPointInCuboid(void *,s32);
extern void FastVecAdd(void *,void *,void *), vec_set_length_xy(void *,void *,f32);
extern f32 vec_length_xy(void *);
extern s32 coll_test_point(void *,s32,void *,f32);
extern void vec_scale_to_length(void *,void *,f32), reflect_vector(void *,void *,void *), FastVecScale(void *,void *,f32), vec_clear_128(void *);
extern f32 FastAddRotations(f32,f32);
extern s32 PulseColor(s32,s32,f32);
extern void value_set_and_smooth(void *,f32 *,f32,s32,s32);

/* Updates an enemy that wanders between path points, walks or runs to a new point, and turns to face the hero when it is targeted. */
void path_wandering_enemy_update(Moby *self)
{
    f32 oldpos[4], from[4], to[4];
    TodanoPathWanderingVars *st = self->pvars;
    s32 *path;
    s32 was0=0, was1=0;
    u16 id=*(u16 *)((u8 *)self + 0xb2);
    if (g_object_flags.flags[(s16)id]) { DeleteMoby(self); return; }
    { s32 flags=g_moby_nibble_table[((s16)id>>1)+(g_current_map_index<<10)];
    flags = ((id & 1) ? flags >> 4 : flags) & 7;
    if(flags) { DeleteMoby(self); return; } }
    path=g_path_zone_table[st->unk_298];
    if (helper_has_live_object(g_moby_list_start+(st->unk_2C4<<8))) was0=1;
    if (helper_has_live_object(g_moby_list_start+(st->unk_2C8<<8))) was1=1;
    if (st->unk_2C4!=-1) beam_restore_child_collision(g_moby_list_start+(st->unk_2C4<<8));
    if (st->unk_2C8!=-1) beam_restore_child_collision(D_L12_001B2E9C_gp+(st->unk_2C8<<8));
    *(f32 *)((u8 *)self + 0x2c)=*(f32 *)((u8 *)self->pclass + 0x24)*g_wanderer_speed_scale;
    qcopy(oldpos,self->position);
    if (self->in_view && fast_vec_dist(self->position,g_hero_prev_position)<24.0f) {
        moby_update_ground_check(self); self->shadow_range=22;
    }
    if (!self->behavior) {
        if (self==g_hero.lock_moby) {
            moby_set_state(self,5,1); qcopy(st->unk_150,self->position);
        } else {
            if (vec_distance_xy(self->position,g_hero.motion.pos)<st->unk_178) *(u16 *)((u8 *)self + 0x34)|=0x1000;
            else *(u16 *)((u8 *)self + 0x34)&=0xefff;
        }
    }
    switch(self->state) {
    case 0:
        st->unk_24=1;
        st->unk_20=1.0f; st->unk_30=1.5f; st->unk_84=0.05f;
        st->unk_54=0.2f; st->unk_50=0.825f; st->unk_58=0.4f; st->unk_5C=0.4f;
        st->unk_60=1.5707964897155762f; st->unk_80=0.523598849773407f;
        st->unk_88|=1; st->unk_9C=(u8 *)st+0x190;
        st->number=0; qcopy(self->position,(u8 *)path+0x10);
        self->state=1; self->update_dist=128; *(u16 *)((u8 *)self + 0x34)|=0x1000;
        break;
    case 1:
        if (flag_set_first_pending(self)) {
            s32 anim=self->next_seq; if(anim!=math_random_int_below(2)) anim_start_blended(self,math_random_int_below(2),0,10);
            st->unk_2B8=vec_distance_xy(self->position,(st->target*16+0x10)+(u8 *)path)>24.0f?30:180;
        }
        if (st->unk_2B8<*(u16 *)((u8 *)self + 0x96)) {
            if (st->number<st->target && vec_distance_xy(self->position,(st->target*16+0x10)+(u8 *)path)>20.0f)
                moby_set_state(self,4,-1);
            else moby_set_state(self,2,-1);
        }
        break;
    case 4:
        if(flag_set_first_pending(self)) {
            if(self->next_seq!=5) anim_start_blended(self,5,0,20);
            math_step_int_toward_target((s32 *)&st->number,st->target,1);
            { f32 speed=g_wanderer_fast_move_rate;
              moby_set_controller_speed_limits(self,0.0022222223f,speed*0.016666668f,0.0034906589426100254f,0.20943955f); }
        }
        if(st->number<st->target) {
            qcopy(from,self->position); from[2]+=0.5f;
            qcopy(to,(st->number*16)+(u8 *)path+0x20); to[2]+=0.5f;
            if(!CollLine(from,to,2,self,0)) (st->number)++;
        }
        moby_l01_turn_toward_target(self,(st->number*16+0x10)+(u8 *)path);
        if(vec_distance_xy(self->position,(st->target*16+0x10)+(u8 *)path)<8.0f) moby_set_state(self,1,-1);
        break;
    case 2:
        if(flag_set_first_pending(self)) {
            if(self->next_seq!=4) anim_start_blended(self,4,0,20);
            { s32 next=path_pick_random_visible_point(self,1);
            f32 rate=g_wanderer_slow_move_rate*0.016666668f; st->number=next;
            moby_set_controller_speed_limits(self,0.0011111111380159855f,rate,0.0008726647356525064f,0.10471977f); }
            st->unk_2B8=vec_distance_xy(self->position,(st->target*16+0x10)+(u8 *)path)>24.0f?900:300;
        }
        if((moby_l01_turn_toward_target(self,(st->number*16+0x10)+(u8 *)path)&128)||*(u16 *)((u8 *)self + 0x96)>=300) moby_set_state(self,1,-1);
        break;
    case 3:
        if(flag_set_first_pending(self)) {
            if(self->next_seq!=5) anim_start_blended(self,5,0,20);
            { s32 next=path_pick_random_visible_point(self,0);
            f32 rate=g_wanderer_fast_move_rate*0.016666668f; st->number=next;
            moby_set_controller_speed_limits(self,0.003888889f,rate,0.0034906589426100254f,0.4188791f); }
        }
        if(moby_l01_turn_toward_target(self,(st->number*16+0x10)+(u8 *)path)&128) st->number=path_pick_random_visible_point(self,1);
        if(*(u16 *)((u8 *)self + 0x96)>=420) moby_set_state(self,1,-1);
        break;
    case 5: {
        f32 dot;
        if(flag_set_first_pending(self)) {
            if(self->next_seq!=7) anim_start_blended(self,7,0,10);
            st->unk_2C0=0;
        }
        dot=FastVecDot(self->rot_rows,st->unk_140);
        if(dot< -0.033333335f) { if(self->next_seq!=10) anim_start_blended(self,10,0,10); }
        else if(dot>0.033333335f) { if(self->next_seq!=9) anim_start_blended(self,9,0,10); }
        else { if(self->next_seq!=7) anim_start_blended(self,7,0,10); }
        moby_start_effect_from_entry(self,fast_arc_tan(g_hero.motion.pos[0]-*(f32 *)((u8 *)self + 0x10),g_hero.motion.pos[1]-*(f32 *)((u8 *)self + 0x14)));
        if(helper_has_live_object(g_moby_list_start+(st->unk_2C4<<8))) was0=1;
        if(helper_has_live_object(g_moby_list_start+(st->unk_2C8<<8))) was1=1;
        if(st->unk_2C4!=-1) beam_restore_child_collision(g_moby_list_start+(st->unk_2C4<<8));
        if(st->unk_2C8!=-1) beam_restore_child_collision(D_L12_001B2E9C_gp+(st->unk_2C8<<8));
        pushable_moby_update(self,st->unk_140,0.7f,0.5f,0.1f,st->extent);
        spark_timer_restart_sound(self);
        if(flag_is_third_pending_set(self)) moby_set_state(self,6,-1);
        else if(self!=g_hero.lock_moby) { moby_set_state(self,3,0); goto choose_path; }
        break;
    }
    case 6:
        if(flag_set_first_pending(self)) { if(self->next_seq!=10) anim_start_blended(self,10,0,10); }
        moby_start_effect_from_entry(self,fast_arc_tan(g_hero.motion.pos[0]-*(f32 *)((u8 *)self + 0x10),g_hero.motion.pos[1]-*(f32 *)((u8 *)self + 0x14)));
        spark_timer_restart_sound(self);
        break;
    case 8:
        if(flag_set_first_pending(self)) {
            Moby *p=CreateMoby(0x9bb);
            if(p) {
                u8 *ps;
                p->parent=self; p->update_dist=255; qcopy(p->position,self->position);
                ps=p->pvars; *(u8 **)(ps+0x10)=self;
                *(s32 *)((u8 *)ps + 0x20)=*(u16 *)((u8 *)self + 0x34); *(s32 *)((u8 *)ps + 0x30)=moby_pack_handle(self);
                *(s32 *)((u8 *)self + 0x98)=0; *(u16 *)((u8 *)self + 0x34)=(*(u16 *)((u8 *)self + 0x34)|0x41)&0xefff;
            }
        }
        *(s32 *)((u8 *)self + 0x98)=0; *(u16 *)((u8 *)self + 0x34)=(*(u16 *)((u8 *)self + 0x34)|0x41)&0xefff;
        if(*(u16 *)((u8 *)self + 0x96)>60) {
            g_wanderer_flag_table.flags[self->uid]=self->mission+2;
            { s32 saveid=self->mission;
            if(saveid==255 || (!(g_collected_item_flags[(u8)saveid]&128) && (g_moby_group_flags[(u8)saveid+(D_001A79F0_gp<<4)]&128)))
                g_object_flags.flags[self->uid]=saveid+2; }
            DeleteMoby(self); return;
        }
        break;
    case 7:
        FastVecAdd(self->position,self->position,st->unk_2A0);
        st->unk_2A0[2]-=g_wanderer_timer_rate*0.00027777778f;
        spark_timer_restart_sound(self);
        if(IsPointInCuboid(self->position,st->cuboid_index)) {
            f32 len=vec_length_xy(st->unk_2A0);
            if(len>0.016666668f) len=0.016666668f;
            vec_set_length_xy(st->unk_2A0,st->unk_2A0,len);
        }
        qcopy(from,self->position); from[2]+=0.5f;
        if(coll_test_point(from,0,self,0.5f)) {
            qcopy(self->position,g_wanderer_ground_hit); *(f32 *)((u8 *)self + 0x18)-=0.5f;
            vec_scale_to_length(g_wanderer_ground_hit+0x10,g_wanderer_ground_hit+0x10,1.0f);
            if(FastVecDot(g_wanderer_ground_hit+0x10,st->unk_2A0)<0.0f) {
                reflect_vector(st->unk_2A0,st->unk_2A0,g_wanderer_ground_hit+0x10);
                FastVecScale(st->unk_2A0,st->unk_2A0,0.5f);
            }
            if(*(f32 *)((u8 *)g_wanderer_ground_hit + 0x18)>=0.95f) {
                *(u16 *)((u8 *)self + 0x34)|=0x1000; moby_set_state(self,1,0);
                qcopy(st->unk_150,self->position); vec_clear_128(st->unk_140);
            choose_path:
                st->number=path_find_visible_point(self);
            }
        }
        break;
    }
    if(st->unk_2C4!=-1 && !was0) helper_clear_states(g_moby_list_start+(st->unk_2C4<<8));
    if(st->unk_2C8!=-1 && !was1) helper_clear_states(g_moby_list_start+(st->unk_2C8<<8));
    if(!(g_frame_l12_counter&15)) path_find_nearby_point_at_hero_height(self);
    if(self->in_view) {
        st->phase=FastAddRotations(st->phase,g_wanderer_spin_rate*0.00029088825f);
        *(s32 *)((u8 *)self + 0x78)=PulseColor(g_wanderer_pulse_colors[0],g_wanderer_pulse_colors[1],st->phase);
    }
    (*(u16 *)((u8 *)self + 0x96))++;
    qcopy(st->unk_2D0,self->position);
    value_set_and_smooth(self,(f32 *)((u8 *)st+0x2e0),g_wanderer_smooth_target,2,1);
}
