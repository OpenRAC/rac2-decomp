/* func_PAL_L12_00429808, the PAL copy of func_L12_00424370: the same C at 50 Hz, with its timers, turn rates and blend counts rescaled. */

#include "common.h"
#include "pvars/timed_child_effects.h"
#include "pvars/todano_path_wandering.h"
#include "structs/moby.h"
#include "structs/hero.h"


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
extern void anim_start_blended_pal(void *,s32,s32,s32);
extern s32 math_random_int_below(s32), flag_set_first_pending(void *), flag_is_third_pending_set(void *);
extern f32 math_step_int_toward_target(s32 *,s32,s32);
extern void moby_set_controller_speed_limits(void *,f32,f32,f32,f32);
extern s32 moby_l01_turn_toward_target_pal(void *,void *), path_pick_random_visible_point(void *,s32), path_find_visible_point(void *);
extern void spark_timer_restart_sound_pal(void *), path_find_nearby_point_at_hero_height(void *);
extern s32 CollLine(void *,void *,s32,void *,s32);
extern f32 FastVecDot(void *,void *), fast_arc_tan(f32,f32);
extern s32 moby_start_effect_from_entry(void *,f32);
extern void pushable_moby_update_pal(void *,void *,f32,f32,f32,s32);
extern s32 moby_pack_handle(void *), IsPointInCuboid(void *,s32);
extern void FastVecAdd(void *,void *,void *), vec_set_length_xy(void *,void *,f32);
extern f32 vec_length_xy(void *);
extern s32 coll_test_point(void *,s32,void *,f32);
extern void vec_scale_to_length(void *,void *,f32), reflect_vector(void *,void *,void *), FastVecScale(void *,void *,f32), vec_clear_128(void *);
extern f32 FastAddRotations(f32,f32);
extern s32 PulseColor(s32,s32,f32);
extern void value_set_and_smooth_pal(void *,f32 *,f32,s32,s32);

/* Updates an enemy that wanders between path points, walks or runs to a new point, and turns to face the hero when it is targeted (PAL: 50 Hz timings). */
void path_wandering_enemy_update_pal(Moby *self)
{
    f32 old_pos[4], ray_from[4], ray_to[4];
    TodanoPathWanderingVars *vars = self->pvars;
    s32 *path;
    s32 had_helper0=0, had_helper1=0;
    u16 object_id=(*(u16 *)((u8 *)(self)+0xb2));
    if (g_object_flags.flags[(s16)object_id]) { DeleteMoby(self); return; }
    { s32 flags=g_moby_nibble_table[((s16)object_id>>1)+(g_current_map_index<<10)];
    flags = ((object_id & 1) ? flags >> 4 : flags) & 7;
    if(flags) { DeleteMoby(self); return; } }
    path=g_path_zone_table[(vars->unk_298)];
    if (helper_has_live_object(g_moby_list_start+((vars->unk_2C4)<<8))) had_helper0=1;
    if (helper_has_live_object(g_moby_list_start+((vars->unk_2C8)<<8))) had_helper1=1;
    if ((vars->unk_2C4)!=-1) beam_restore_child_collision(g_moby_list_start+((vars->unk_2C4)<<8));
    if ((vars->unk_2C8)!=-1) beam_restore_child_collision(D_L12_001B2E9C_gp+((vars->unk_2C8)<<8));
    (*(f32 *)((u8 *)(self)+0x2c))=(*(f32 *)((u8 *)(self->pclass)+0x24))*g_wanderer_speed_scale;
    qcopy(old_pos,self->position);
    if (self->in_view && fast_vec_dist(self->position,g_hero_prev_position)<24.0f) {
        moby_update_ground_check(self); self->shadow_range=22;
    }
    if (!self->behavior) {
        if (self==g_hero.lock_moby) {
            moby_set_state(self,5,1); qcopy(vars->unk_150,self->position);
        } else {
            if (vec_distance_xy(self->position,(&g_hero.motion))<(vars->unk_178)) (*(u16 *)((u8 *)(self)+0x34))|=0x1000;
            else (*(u16 *)((u8 *)(self)+0x34))&=0xefff;
        }
    }
    switch(self->state) {
    case 0:
        vars->info.max_health=1;
        vars->info.health=1.0f; vars->info.aim_height=1.5f; vars->move.arrive_distance=0.05f;
        vars->move.clearance=0.2f; vars->move.radius=0.825f; vars->move.max_step_up=0.4f; vars->move.max_step_down=0.4f;
        vars->move.max_slope=1.5707964897155762f; vars->move.walk_angle=0.523598849773407f;
        vars->move.flags|=1; vars->move.body_turns[1]=(u8 *)vars+0x190;
        (vars->number)=0; qcopy(self->position,(u8 *)path+0x10);
        self->state=1; self->update_dist=128; (*(u16 *)((u8 *)(self)+0x34))|=0x1000;
        break;
    case 1:
        if (flag_set_first_pending(self)) {
            s32 anim=self->next_seq; if(anim!=math_random_int_below(2)) anim_start_blended_pal(self,math_random_int_below(2),0,8);
            (vars->unk_2B8)=vec_distance_xy(self->position,((vars->target)*16+0x10)+(u8 *)path)>24.0f?25:150;
        }
        if ((vars->unk_2B8)<(*(u16 *)((u8 *)(self)+0x96))) {
            if ((vars->number)<(vars->target) && vec_distance_xy(self->position,((vars->target)*16+0x10)+(u8 *)path)>20.0f)
                moby_set_state(self,4,-1);
            else moby_set_state(self,2,-1);
        }
        break;
    case 4:
        if(flag_set_first_pending(self)) {
            if(self->next_seq!=5) anim_start_blended_pal(self,5,0,17);
            math_step_int_toward_target((s32 *)&vars->number,(vars->target),1);
            { f32 speed=g_wanderer_fast_move_rate;
              moby_set_controller_speed_limits(self,0.0032000002f,speed*0.020000001f,0.005026549f,0.25132746f); }
        }
        if((vars->number)<(vars->target)) {
            qcopy(ray_from,self->position); ray_from[2]+=0.5f;
            qcopy(ray_to,((vars->number)*16)+(u8 *)path+0x20); ray_to[2]+=0.5f;
            if(!CollLine(ray_from,ray_to,2,self,0)) (vars->number)++;
        }
        moby_l01_turn_toward_target_pal(self,((vars->number)*16+0x10)+(u8 *)path);
        if(vec_distance_xy(self->position,((vars->target)*16+0x10)+(u8 *)path)<8.0f) moby_set_state(self,1,-1);
        break;
    case 2:
        if(flag_set_first_pending(self)) {
            if(self->next_seq!=4) anim_start_blended_pal(self,4,0,17);
            { s32 next=path_pick_random_visible_point(self,1);
            f32 rate=g_wanderer_slow_move_rate*0.020000001f; (vars->number)=next;
            moby_set_controller_speed_limits(self,0.0016000001f,rate,0.0012566373f,0.12566373f); }
            (vars->unk_2B8)=vec_distance_xy(self->position,((vars->target)*16+0x10)+(u8 *)path)>24.0f?750:250;
        }
        if((moby_l01_turn_toward_target_pal(self,((vars->number)*16+0x10)+(u8 *)path)&128)||(*(u16 *)((u8 *)(self)+0x96))>=250) moby_set_state(self,1,-1);
        break;
    case 3:
        if(flag_set_first_pending(self)) {
            if(self->next_seq!=5) anim_start_blended_pal(self,5,0,17);
            { s32 next=path_pick_random_visible_point(self,0);
            f32 rate=g_wanderer_fast_move_rate*0.020000001f; (vars->number)=next;
            moby_set_controller_speed_limits(self,0.0056000003f,rate,0.005026549f,0.5026549f); }
        }
        if(moby_l01_turn_toward_target_pal(self,((vars->number)*16+0x10)+(u8 *)path)&128) (vars->number)=path_pick_random_visible_point(self,1);
        if((*(u16 *)((u8 *)(self)+0x96))>=350) moby_set_state(self,1,-1);
        break;
    case 5: {
        f32 dot;
        if(flag_set_first_pending(self)) {
            if(self->next_seq!=7) anim_start_blended_pal(self,7,0,8);
            (vars->timer)=0;
        }
        dot=FastVecDot(self->rot_rows,vars->unk_140);
        if(dot< -0.040000003f) { if(self->next_seq!=10) anim_start_blended_pal(self,10,0,8); }
        else if(dot>0.040000003f) { if(self->next_seq!=9) anim_start_blended_pal(self,9,0,8); }
        else { if(self->next_seq!=7) anim_start_blended_pal(self,7,0,8); }
        moby_start_effect_from_entry(self,fast_arc_tan(g_hero.motion.pos[0]-(*(f32 *)((u8 *)(self)+0x10)),g_hero.motion.pos[1]-(*(f32 *)((u8 *)(self)+0x14))));
        if(helper_has_live_object(g_moby_list_start+((vars->unk_2C4)<<8))) had_helper0=1;
        if(helper_has_live_object(g_moby_list_start+((vars->unk_2C8)<<8))) had_helper1=1;
        if((vars->unk_2C4)!=-1) beam_restore_child_collision(g_moby_list_start+((vars->unk_2C4)<<8));
        if((vars->unk_2C8)!=-1) beam_restore_child_collision(D_L12_001B2E9C_gp+((vars->unk_2C8)<<8));
        pushable_moby_update_pal(self,vars->unk_140,0.7f,0.5f,0.1f,(vars->extent));
        spark_timer_restart_sound_pal(self);
        if(flag_is_third_pending_set(self)) moby_set_state(self,6,-1);
        else if(self!=g_hero.lock_moby) { moby_set_state(self,3,0); goto choose_path; }
        break;
    }
    case 6:
        if(flag_set_first_pending(self)) { if(self->next_seq!=10) anim_start_blended_pal(self,10,0,8); }
        moby_start_effect_from_entry(self,fast_arc_tan(g_hero.motion.pos[0]-(*(f32 *)((u8 *)(self)+0x10)),g_hero.motion.pos[1]-(*(f32 *)((u8 *)(self)+0x14))));
        spark_timer_restart_sound_pal(self);
        break;
    case 8:
        if(flag_set_first_pending(self)) {
            Moby *child=CreateMoby(0x9bb);
            if(child) {
                TimedChildEffectsVars *child_vars;
                child->parent=self; child->update_dist=255; qcopy(child->position,self->position);
                child_vars=child->pvars; child_vars->unk_10=self;
                (child_vars->unk_20)=(*(u16 *)((u8 *)(self)+0x34)); (child_vars->unk_30)=moby_pack_handle(self);
                (*(s32 *)((u8 *)(self)+0x98))=0; (*(u16 *)((u8 *)(self)+0x34))=((*(u16 *)((u8 *)(self)+0x34))|0x41)&0xefff;
            }
        }
        (*(s32 *)((u8 *)(self)+0x98))=0; (*(u16 *)((u8 *)(self)+0x34))=((*(u16 *)((u8 *)(self)+0x34))|0x41)&0xefff;
        if((*(u16 *)((u8 *)(self)+0x96))>50) {
            g_wanderer_flag_table.flags[self->uid]=self->mission+2;
            { s32 saveid=self->mission;
            if(saveid==255 || (!(g_collected_item_flags[(u8)saveid]&128) && (g_moby_group_flags[(u8)saveid+(D_001A79F0_gp<<4)]&128)))
                g_object_flags.flags[self->uid]=saveid+2; }
            DeleteMoby(self); return;
        }
        break;
    case 7:
        FastVecAdd(self->position,self->position,vars->unk_2A0);
        (vars->unk_2A0[2])-=g_wanderer_timer_rate*0.00040000002f;
        spark_timer_restart_sound_pal(self);
        if(IsPointInCuboid(self->position,(vars->cuboid_index))) {
            f32 length_xy=vec_length_xy(vars->unk_2A0);
            if(length_xy>0.020000001f) length_xy=0.020000001f;
            vec_set_length_xy(vars->unk_2A0,vars->unk_2A0,length_xy);
        }
        qcopy(ray_from,self->position); ray_from[2]+=0.5f;
        if(coll_test_point(ray_from,0,self,0.5f)) {
            qcopy(self->position,g_wanderer_ground_hit); (*(f32 *)((u8 *)(self)+0x18))-=0.5f;
            vec_scale_to_length(g_wanderer_ground_hit+0x10,g_wanderer_ground_hit+0x10,1.0f);
            if(FastVecDot(g_wanderer_ground_hit+0x10,vars->unk_2A0)<0.0f) {
                reflect_vector(vars->unk_2A0,vars->unk_2A0,g_wanderer_ground_hit+0x10);
                FastVecScale(vars->unk_2A0,vars->unk_2A0,0.5f);
            }
            if((*(f32 *)((u8 *)(g_wanderer_ground_hit)+0x18))>=0.95f) {
                (*(u16 *)((u8 *)(self)+0x34))|=0x1000; moby_set_state(self,1,0);
                qcopy(vars->unk_150,self->position); vec_clear_128(vars->unk_140);
            choose_path:
                (vars->number)=path_find_visible_point(self);
            }
        }
        break;
    }
    if((vars->unk_2C4)!=-1 && !had_helper0) helper_clear_states(g_moby_list_start+((vars->unk_2C4)<<8));
    if((vars->unk_2C8)!=-1 && !had_helper1) helper_clear_states(g_moby_list_start+((vars->unk_2C8)<<8));
    if(!(g_frame_l12_counter&15)) path_find_nearby_point_at_hero_height(self);
    if(self->in_view) {
        (vars->phase)=FastAddRotations((vars->phase),g_wanderer_spin_rate*0.0003490659f);
        (*(s32 *)((u8 *)(self)+0x78))=PulseColor(g_wanderer_pulse_colors[0],g_wanderer_pulse_colors[1],(vars->phase));
    }
    (*(u16 *)((u8 *)(self)+0x96))++;
    qcopy(vars->unk_2D0,self->position);
    value_set_and_smooth_pal(self,(f32 *)((u8 *)vars+0x2e0),g_wanderer_smooth_target,2,1);
}
