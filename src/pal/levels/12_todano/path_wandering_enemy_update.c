#include "names.h"
#include "kill_counts.h"
#include "missions.h"
/* path_wandering_enemy_update_pal, the PAL copy of path_wandering_enemy_update: the same C at 50 Hz, with its timers, turn rates and blend counts rescaled. */

#include "common.h"
#include "structs/path.h"
#include "pal_units.h"
#include "moby_classes.h"
#include "structs/checkpoint.h"
#include "pvars/timed_child_effects.h"
#include "pvars/todano_path_wandering.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/collision.h"
#include "game/hero.h"
#include "game/moby.h"
#include "game/gameplay.h"

extern CheckpointState g_level_checkpoint_l12;
extern CheckpointState g_level_state_l12;

extern u8 g_moby_kill_counts[], g_saved_mission_flags[], g_camera_eye_l12[], g_coll_hit_point_l12[];
extern u8 g_mission_flags_l12[] __attribute__((sda));
extern s32 g_current_map_index MACRO_ADDR;
extern s32 g_current_map_index_gp SDATA(D_001A79F0);
extern Moby *g_moby_pool_start_l12 MACRO_ADDR;
extern Moby *g_moby_list_start_gp SDATA(D_L12_001B2E9C);
extern LevelPath *g_paths_l12[];
extern s32 g_level_frame_count_l12 MACRO_ADDR;
extern f32 g_wanderer_speed_scale __attribute__((sda)), g_wanderer_timer_rate __attribute__((sda)), g_wanderer_slow_move_rate __attribute__((sda)), g_wanderer_fast_move_rate __attribute__((sda));
extern f32 g_wanderer_spin_rate __attribute__((sda)), g_wanderer_smooth_target __attribute__((sda));
extern s32 g_wanderer_pulse_colors[] __attribute__((sda));
extern void helper_clear_states(void *), beam_restore_child_collision(void *);
extern s32 helper_has_live_object(void *);
extern void anim_start_blended_pal(void *,s32,s32,s32);
extern s32 moby_turn_toward_target_l01_pal(void *,void *), path_pick_random_visible_point(void *,s32), path_find_visible_point(void *);
extern void spark_timer_restart_sound_pal(void *), path_find_nearby_point_at_hero_height(void *);
extern void pushable_moby_update_pal(void *,void *,f32,f32,f32,s32);
extern void value_set_and_smooth_pal(void *,f32 *,f32,s32,s32);

/* Updates an enemy that wanders between path points, walks or runs to a new point, and turns to face the hero when it is targeted (PAL: 50 Hz timings). */
void path_wandering_enemy_update_pal(Moby *self)
{
    f32 oldpos[4], from[4], to[4];
    TodanoPathWanderingVars *st = self->pvars;
    LevelPath *path;
    s32 was0=0, was1=0;
    u16 id=self->uid;
    if (g_level_checkpoint_l12.mobys.gone[(s16)id]) { DeleteMoby(self); return; }
    { s32 flags=KILL_COUNT_BYTE(id);
    flags = ((id & 1) ? flags >> 4 : flags) & 7;
    if(flags) { DeleteMoby(self); return; } }
    path=(int *)g_paths_l12[st->zone];
    if (helper_has_live_object(&g_moby_pool_start_l12[st->linked_moby])) was0=1;
    if (helper_has_live_object(&g_moby_pool_start_l12[st->linked_moby_2])) was1=1;
    if (st->linked_moby!=-1) beam_restore_child_collision(&g_moby_pool_start_l12[st->linked_moby]);
    if (st->linked_moby_2!=-1) beam_restore_child_collision(&g_moby_list_start_gp[st->linked_moby_2]);
    self->scale=self->pclass->scale*g_wanderer_speed_scale;
    qcopy(oldpos,self->position);
    if (self->in_view && fast_vec_dist(self->position,g_camera_eye_l12)<24.0f) {
        moby_update_ground_check(self); self->shadow_range=22;
    }
    if (!self->behavior) {
        if (self==g_hero.lock_moby) {
            moby_set_state(self,FLYING_HOOK_CARRIES_HERO,FLYING_HOOK_HOLDS_HERO); qcopy(st->home,self->position);
        } else {
            if (vec_distance_xy(self->position,g_hero.motion.pos)<st->target_distance) self->flags|=0x1000;
            else self->flags&=0xefff;
        }
    }
    switch(self->state) {
    case 0:
        st->info.max_health=1;
        st->info.health=1.0f; st->info.aim_height=1.5f; st->move.arrive_distance=0.05f;
        st->move.clearance=0.2f; st->move.radius=0.825f; st->move.max_step_up=0.4f; st->move.max_step_down=0.4f;
        st->move.max_slope=DEG(90); st->move.walk_angle=DEG(30);
        st->move.flags|=1; st->move.body_turns[1]=&st->joint_turn;
        st->number=0; qcopy(self->position,path->points);
        self->state=FLYING_HOOK_HOVERS; self->update_dist=128; self->flags|=0x1000;
        break;
    case FLYING_HOOK_HOVERS:
        if (moby_enters_state(self)) {
            s32 anim=self->next_seq; if(anim!=math_random_int_below(2)) anim_start_blended_pal(self,math_random_int_below(2),0,8);
            st->wait_frames=vec_distance_xy(self->position,&path->points[st->target])>24.0f?25:150;
        }
        if (st->wait_frames<self->state_time) {
            if (st->number<st->target && vec_distance_xy(self->position,&path->points[st->target])>20.0f)
                moby_set_state(self,FLYING_HOOK_FLIES_AHEAD,-1);
            else moby_set_state(self,FLYING_HOOK_FLIES_TO_POINT,-1);
        }
        break;
    case FLYING_HOOK_FLIES_AHEAD:
        if(moby_enters_state(self)) {
            if(self->next_seq!=5) anim_start_blended_pal(self,5,0,17);
            math_step_int_toward_target((s32 *)&st->number,st->target,1);
            { f32 speed=g_wanderer_fast_move_rate;
              moby_set_controller_speed_limits(self,PAL_ACCEL(PER_SEC_SQ(8)),speed*PAL_SPEED(PER_SEC(1)),PAL_ACCEL(DEG(0.2f)),PAL_SPEED(PER_SEC(DEG(720)))); }
        }
        if(st->number<st->target) {
            qcopy(from,self->position); from[2]+=0.5f;
            qcopy(to,(unsigned char *)&path->points[st->number + 1]); to[2]+=0.5f;
            if(!CollLine(from,to,2,self,0)) st->number++;
        }
        moby_turn_toward_target_l01_pal(self,&path->points[st->number]);
        if(vec_distance_xy(self->position,&path->points[st->target])<8.0f) moby_set_state(self,FLYING_HOOK_HOVERS,-1);
        break;
    case FLYING_HOOK_FLIES_TO_POINT:
        if(moby_enters_state(self)) {
            if(self->next_seq!=4) anim_start_blended_pal(self,4,0,17);
            { s32 next=path_pick_random_visible_point(self,1);
            f32 rate=g_wanderer_slow_move_rate*PAL_SPEED(PER_SEC(1)); st->number=next;
            moby_set_controller_speed_limits(self,PAL_ACCEL(PER_SEC_SQ(4)),rate,PAL_ACCEL(DEG_PER_SEC(3)),PAL_SPEED(PER_SEC(DEG(360)))); }
            st->wait_frames=vec_distance_xy(self->position,&path->points[st->target])>24.0f?750:250;
        }
        if((moby_turn_toward_target_l01_pal(self,&path->points[st->number])&128)||self->state_time>=250) moby_set_state(self,FLYING_HOOK_HOVERS,-1);
        break;
    case FLYING_HOOK_FLIES_AWAY:
        if(moby_enters_state(self)) {
            if(self->next_seq!=5) anim_start_blended_pal(self,5,0,17);
            { s32 next=path_pick_random_visible_point(self,0);
            f32 rate=g_wanderer_fast_move_rate*PAL_SPEED(PER_SEC(1)); st->number=next;
            moby_set_controller_speed_limits(self,PAL_ACCEL(PER_SEC_SQ(14)),rate,PAL_ACCEL(DEG(0.2f)),PAL_SPEED(PER_SEC(DEG(1440)))); }
        }
        if(moby_turn_toward_target_l01_pal(self,&path->points[st->number])&128) st->number=path_pick_random_visible_point(self,1);
        if(self->state_time>=350) moby_set_state(self,FLYING_HOOK_HOVERS,-1);
        break;
    case FLYING_HOOK_CARRIES_HERO: {
        f32 dot;
        if(moby_enters_state(self)) {
            if(self->next_seq!=7) anim_start_blended_pal(self,7,0,8);
            st->timer=0;
        }
        dot=FastVecDot(self->rot_rows,st->push_velocity);
        if(dot< -PAL_SPEED(PER_SEC(2))) { if(self->next_seq!=10) anim_start_blended_pal(self,10,0,8); }
        else if(dot>PAL_SPEED(PER_SEC(2))) { if(self->next_seq!=9) anim_start_blended_pal(self,9,0,8); }
        else { if(self->next_seq!=7) anim_start_blended_pal(self,7,0,8); }
        moby_start_effect_from_entry(self,fast_arc_tan(g_hero.motion.pos[0]-self->position[0],g_hero.motion.pos[1]-self->position[1]));
        if(helper_has_live_object(&g_moby_pool_start_l12[st->linked_moby])) was0=1;
        if(helper_has_live_object(&g_moby_pool_start_l12[st->linked_moby_2])) was1=1;
        if(st->linked_moby!=-1) beam_restore_child_collision(&g_moby_pool_start_l12[st->linked_moby]);
        if(st->linked_moby_2!=-1) beam_restore_child_collision(&g_moby_list_start_gp[st->linked_moby_2]);
        pushable_moby_update_pal(self,st->push_velocity,0.7f,0.5f,0.1f,st->extent);
        spark_timer_restart_sound_pal(self);
        if(moby_is_switched_on(self)) moby_set_state(self,FLYING_HOOK_IS_LET_GO,-1);
        else if(self!=g_hero.lock_moby) { moby_set_state(self,FLYING_HOOK_FLIES_AWAY,FLYING_HOOK_IS_FREE); goto choose_path; }
        break;
    }
    case FLYING_HOOK_IS_LET_GO:
        if(moby_enters_state(self)) { if(self->next_seq!=10) anim_start_blended_pal(self,10,0,8); }
        moby_start_effect_from_entry(self,fast_arc_tan(g_hero.motion.pos[0]-self->position[0],g_hero.motion.pos[1]-self->position[1]));
        spark_timer_restart_sound_pal(self);
        break;
    case FLYING_HOOK_IS_GONE:
        if(moby_enters_state(self)) {
            Moby *p=CreateMoby(MOBY_CLASS_TIMED_CHILD_EFFECTS);
            if(p) {
                TimedChildEffectsVars *ps;
                p->parent=self; p->update_dist=255; qcopy(p->position,self->position);
                ps=p->pvars; ps->child_moby=self;
                ps->saved_flags=self->flags; ps->handle=moby_pack_handle(self);
                self->collision=0; self->flags=(self->flags|0x41)&0xefff;
            }
        }
        self->collision=0; self->flags=(self->flags|0x41)&0xefff;
        if(self->state_time>50) {
            g_level_state_l12.mobys.gone[self->uid]=self->mission+2;
            { s32 saveid=self->mission;
            if(saveid==255 || (!(g_mission_flags_l12[(u8)saveid]&128) && MISSION_IS_DONE_ON(g_current_map_index_gp, (u8)saveid)))
                g_level_checkpoint_l12.mobys.gone[self->uid]=saveid+2; }
            DeleteMoby(self); return;
        }
        break;
    case FLYING_HOOK_FALLS:
        FastVecAdd(self->position,self->position,st->bounce_velocity);
        st->bounce_velocity[2]-=g_wanderer_timer_rate*PAL_ACCEL(PER_SEC_SQ(1));
        spark_timer_restart_sound_pal(self);
        if(IsPointInCuboid(self->position,st->cuboid_index)) {
            f32 len=vec_length_xy(st->bounce_velocity);
            if(len>PAL_SPEED(PER_SEC(1))) len=PAL_SPEED(PER_SEC(1));
            vec_set_length_xy(st->bounce_velocity,st->bounce_velocity,len);
        }
        qcopy(from,self->position); from[2]+=0.5f;
        if(coll_test_point(from,0,self,0.5f)) {
            qcopy(self->position,g_coll_hit_point_l12); self->position[2]-=0.5f;
            vec_scale_to_length(g_coll_hit_point_l12+0x10,g_coll_hit_point_l12+0x10,1.0f);
            if(FastVecDot(g_coll_hit_point_l12+0x10,st->bounce_velocity)<0.0f) {
                reflect_vector(st->bounce_velocity,st->bounce_velocity,g_coll_hit_point_l12+0x10);
                FastVecScale(st->bounce_velocity,st->bounce_velocity,0.5f);
            }
            if((*(f32 *)((u8 *)g_coll_hit_point_l12+0x18))>=0.95f) {
                self->flags|=0x1000; moby_set_state(self,FLYING_HOOK_HOVERS,FLYING_HOOK_IS_FREE);
                qcopy(st->home,self->position); vec_clear_128(st->push_velocity);
            choose_path:
                st->number=path_find_visible_point(self);
            }
        }
        break;
    }
    if(st->linked_moby!=-1 && !was0) helper_clear_states(&g_moby_pool_start_l12[st->linked_moby]);
    if(st->linked_moby_2!=-1 && !was1) helper_clear_states(&g_moby_pool_start_l12[st->linked_moby_2]);
    if(!(g_level_frame_count_l12&15)) path_find_nearby_point_at_hero_height(self);
    if(self->in_view) {
        st->phase=FastAddRotations(st->phase,g_wanderer_spin_rate*PAL_SPEED(DEG_PER_SEC(1)));
        self->glow_color=PulseColor(g_wanderer_pulse_colors[0],g_wanderer_pulse_colors[1],st->phase);
    }
    self->state_time++;
    qcopy(st->last_position,self->position);
    value_set_and_smooth_pal(self,(f32 *)(&st->joint2_turn),g_wanderer_smooth_target,2,1);
}
