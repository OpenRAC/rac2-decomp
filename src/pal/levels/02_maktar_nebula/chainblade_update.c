#include "common.h"
#include "enums/text_id_pal.h"
#include "structs/vector.h"
#include "pal_units.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/audio.h"
#include "vector_math.h"
#include "game/particles.h"
#include "game/camera.h"
#include "structs/camera.h"

#include "structs/moby.h"
#include "pvars/chainblade.h"
#include "structs/hero.h"
#include "enums/skill_point.h"
extern CameraSystem g_camera_l02;
#define EFFECT (&D_L02_001BA3C0)
extern float g_chainblade_angle_step __attribute__((sda));
extern float g_chainblade_landing_point[4];
extern float arenaPosition[4] SDATA(D_L02_001B01B0);
extern float g_chainblade_start_waypoint[4] __attribute__((sda));
extern float g_chainblade_alt_waypoint[4] __attribute__((sda));
extern int g_chainblade_story_active __attribute__((sda));
extern int g_scene_trigger_flag_l02;
extern unsigned char g_skill_points[] MACRO_ADDR;
extern void chainblade_handle_hits_pal(char *);
extern void chainblade_end_chain_throw(char *);
extern void anim_start_blended_pal(char *, int, int, int);
extern void chainblade_step_follow_point_pal(char *);
extern void chainblade_steer_toward_pal(char *, VecQuad *, float, float);
extern void chainblade_clear_phase_flag(char *);
extern void brawler_advance_damage_stage(char *);
extern void arena_set_current_boss(char *, char *);
extern int moby_step_at_own_position_pal(char *);
extern void chainblade_pick_idle_anim_pal(char *, int);
extern int moby_turn_toward_target_l01_pal(char *, char *);
extern void chainblade_reset_trail(char *);
extern void chainblade_start_swing_hit(char *, int);
extern void chainblade_record_trail_sample_pal(char *, int);
extern int chainblade_should_take_off_pal(char *);
extern int chainblade_is_helper_ready(char *);
extern void moby_set_anim_type_three_pal(void *, int, int);
extern void msg_box_show_short_text_id_pal(int, int);
extern void chainblade_reset_to_idle(char *);
extern int moby_step_at_own_position_factor_pal(u8 *, float);
extern void chainblade_pick_wander_goal(char *);
extern int chainblade_should_land_pal(char *);
extern int chainblade_move_to_throw_position_pal(char *);
extern void chainblade_start_chain_throw(char *, int);
extern int chainblade_update_chain_throw_pal(char *, int);
extern void chainblade_update_effects_timers_pal(char *);

/* Drive the large Maktar sentry's locomotion and paired throw sequences. */
void chainblade_update_pal(Moby *self)
{
    ChainbladeVars *state=self->pvars;
    float target[4] __attribute__((aligned(16)));
    float position[4] __attribute__((aligned(16)));
    float distance, yaw, frame, value, scale;
    int result;
    u64 events, animFlags;
    unsigned char flags;

    g_chainblade_angle_step=(PI / 4);
    chainblade_handle_hits_pal(self);
    qcopy(target, state->target->position);
    distance=vec_distance_xy(self->position,target);
    yaw=fast_arc_tan(target[0]-self->position[0],target[1]-self->position[1]);
    frame=moby_get_anim_value(self);
    flags=self->behavior;
    switch (flags) {
    case 1:
        if (moby_enters_behavior(self)) {
            state->reaction.no_motion=0; state->reaction.state=CHAINBLADE_IS_HIT; state->reaction.behavior=CHAINBLADE_WAS_HIT; state->move.flags&=~4; state->info.aim_height=3.0f;
            moby_set_controller_speed_limits(self,PAL_ACCEL(PER_SEC_SQ(16)),PAL_SPEED(PER_SEC(8)),0.012147494f,PAL_SPEED(PER_SEC(DEG(720))));
            chainblade_end_chain_throw(self); state->move.area_path=cam_hook_return_minus_one(self->parent);
        }
    break;
    case 2:
        if (moby_enters_behavior(self)) {
            state->reaction.state=CHAINBLADE_IS_HIT_IN_AIR; state->reaction.behavior=4; state->reaction.no_motion=1; state->move.flags|=4;
            state->info.aim_height=5.0f; state->move.area_path=-1;
        }
        if (self->position[2]<g_chainblade_landing_point[2]-1.0f)
            self->position[2]=g_chainblade_landing_point[2]-1.0f;
    break;
    case 3:
    case 4:
        if (moby_enters_behavior(self)) chainblade_end_chain_throw(self);
    }
    switch (self->state) {
    case CHAINBLADE_WAITS: return;
    case CHAINBLADE_FLIES_TO_ARENA:
        if (moby_enters_state(self)) {
            g_chainblade_story_active=1; self->state_time=0;
            if (self->next_seq) anim_start_blended_pal(self,0,0,8);
        }
        if (self->state_time>120) {
            if (self->seq!=9) {
                if (self->next_seq!=9) anim_start_blended_pal(self,9,0,8);
                self->behavior=CHAINBLADE_IN_AIR; qcopy(state->anchor, self->position);
                qcopy(state->waypoint, g_chainblade_alt_waypoint);
            } else {
                chainblade_step_follow_point_pal(self); vec_copy(position, state->anchor);
                chainblade_steer_toward_pal(self,(VecQuad *)position,
                    fast_arc_tan(target[0]-self->position[0],target[1]-self->position[1]),0.0f);
            }
        }
        if (vec_distance_xy(self->position,arenaPosition)<18.0f) { state->timer=0; moby_set_state(self, CHAINBLADE_LANDS, CHAINBLADE_IN_AIR); }
        break;
    case CHAINBLADE_FLIES_TO_REST:
        if (moby_enters_state(self)) {
            if (self->next_seq!=9) anim_start_blended_pal(self,9,0,8);
            qcopy(state->anchor, self->position);
            value=math_random_float_range(20.0f,40.0f);
            scale=DEG(1);
            value*=scale;
            if (math_random_int_below(2)) value=-value;
            state->orbit_angle=value; qcopy(state->waypoint, g_chainblade_start_waypoint);
            chainblade_clear_phase_flag(self); brawler_advance_damage_stage(((char *)state->boss));
            arena_set_current_boss(self->parent,((char *)state->boss));
        }
        chainblade_step_follow_point_pal(self); vec_copy(position, state->anchor);
        chainblade_steer_toward_pal(self,(VecQuad *)position,
            fast_arc_tan(g_hero.motion.pos[0]-self->position[0],g_hero.motion.pos[1]-self->position[1]),0.0f);
        if (fast_vec_dist(self->position,state->waypoint)<0.5f) moby_set_state(self, CHAINBLADE_RESTS, CHAINBLADE_ON_GROUND);
        break;
    case CHAINBLADE_RESTS:
        if (moby_enters_state(self) && self->next_seq) anim_start_blended_pal(self,0,0,12);
        moby_step_at_own_position_pal(self);
        if (state->was_hit) moby_set_state(self, CHAINBLADE_FLIES_TO_ARENA, CHAINBLADE_ON_GROUND);
        break;
    case CHAINBLADE_WALKS:
        if (moby_enters_state(self) && self->next_seq!=1) anim_start_blended_pal(self,1,0,8);
        if (!math_random_int_below(400)) chainblade_pick_idle_anim_pal(self,-1);
        if (vec_distance_squared_xy(target,arenaPosition)<529.0f)
            moby_turn_toward_target_l01_pal(self,target);
        else chainblade_pick_idle_anim_pal(self,1);
        if ((self->seq==1 && frame>1.0f && frame<3.0f) || (frame>16.0f && frame<18.0f)) {
            EFFECT->shake[0].amplitude=0.05f; EFFECT->shake[0].frames=21; EFFECT->shake[0].frames_max=0;
        }
        if (distance<9.0f && FastDiffRots(yaw,self->rot[2])<DEG(5)
                && frame>3.0f && frame<15.0f) moby_set_state(self, CHAINBLADE_SWINGS, CHAINBLADE_ON_GROUND);
        break;
    case CHAINBLADE_SWINGS:
        if (moby_enters_state(self)) {
            if (self->next_seq!=2) anim_start_blended_pal(self,2,0,8);
            chainblade_reset_trail(self); self->command=0;
        }
        if (self->seq==2 && frame>19.0f && frame<23.0f) {
            chainblade_start_swing_hit(self,0); chainblade_record_trail_sample_pal(self,0);
        } else if (self->command==0 && self->seq==2 && frame>23.0f) {
            chainblade_reset_trail(self); self->command=1;
        } else if (self->seq==2 && frame>32.0f && frame<36.0f) {
            chainblade_start_swing_hit(self,1); chainblade_record_trail_sample_pal(self,1);
        } else if (self->command==1 && self->seq==2 && frame>36.0f) {
            chainblade_reset_trail(self); self->command=2;
        }
        if (self->anim_flags&2) {
            if (chainblade_should_take_off_pal(self) || chainblade_is_helper_ready(self)) moby_set_state(self, CHAINBLADE_TAKES_OFF, CHAINBLADE_ON_GROUND); else moby_set_state(self, CHAINBLADE_WALKS, CHAINBLADE_ON_GROUND);
            if (!math_random_int_below(3) || g_hero.damage_source_moby==self)
                chainblade_pick_idle_anim_pal(self,g_hero.damage_source_moby==self ? 0 : -1);
        }
        break;
    case CHAINBLADE_IS_HIT:
        qcopy(position,self->position);
        if (state->info.health>0.0f) {
            events=moby_update_hit_reaction(self,(void *)&state->reaction.fade.timer);
            if ((events&2)==2) if (chainblade_should_take_off_pal(self) || chainblade_is_helper_ready(self)) moby_set_state(self, CHAINBLADE_TAKES_OFF, CHAINBLADE_ON_GROUND); else moby_set_state(self, CHAINBLADE_WALKS, CHAINBLADE_ON_GROUND);
        } else if (frame>95.0f && frame<97.0f) {
            EFFECT->shake[0].amplitude=0.4f; EFFECT->shake[0].frames=21; EFFECT->shake[0].frames_max=0;
        } else if (frame>110.0f) moby_set_state(self, CHAINBLADE_IS_DEAD, -1);
        if (vec_distance_xy(self->position,arenaPosition)>18.0f)
            qcopy(self->position, position);
        break;
    case CHAINBLADE_IS_DEAD:
        if (moby_enters_state(self)) {
            self->anim_speed=0; self->state_time=0;
            moby_set_anim_type_three_pal(self,0,-1); self->collision=self->pclass->collision;
        }
        if (self->state_time>50) {
            int storyActive = g_chainblade_story_active;
            self->anim_speed=1.0f;
            if (storyActive && !g_skill_points[SKILL_POINT_WRENCH_NINJA_BLADE_TO_BLADE]) {
                g_skill_points[SKILL_POINT_WRENCH_NINJA_BLADE_TO_BLADE]=1; snd_play_from_global_bank(1,0,0); msg_box_show_short_text_id_pal(TEXT_YOU_GOT_A_SKILL_POINT,-1); g_scene_trigger_flag_l02=1;
            }
            part_queue_moby_for_glow(self,0,chainblade_reset_to_idle);
            if (((char *)state->boss) && (u8)((char *)state->boss)[0x20]!=254 && (u8)((char *)state->boss)[0x20]!=253 && (u8)((char *)state->boss)[0x20]>2) {
                brawler_advance_damage_stage(((char *)state->boss)); arena_set_current_boss(self->parent,((char *)state->boss));
            }
        }
        break;
    case CHAINBLADE_GESTURES:
        if (self->behavior==CHAINBLADE_IN_AIR) {
            vec_copy(position, state->waypoint);
            chainblade_steer_toward_pal(self,(VecQuad *)position,yaw,0.0f);
        } else moby_step_at_own_position_factor_pal(self,self->rot[2]);
        if (self->anim_flags&2) { moby_set_state(self, state->previous_state, state->previous_behavior); self->anim_speed=0; }
        break;
    case CHAINBLADE_FLIES:
        if (moby_enters_state(self)) {
            if (self->next_seq!=9) anim_start_blended_pal(self,9,0,8);
            state->throw_delay=0; qcopy(state->anchor, self->position);
            value=math_random_float_range(20.0f,40.0f);
            scale=DEG(1);
            value*=scale;
            if (math_random_int_below(2)) value=-value;
            state->orbit_angle=value;
        }
        chainblade_pick_wander_goal(self); chainblade_step_follow_point_pal(self);
        vec_copy(position, state->anchor);
        chainblade_steer_toward_pal(self,(VecQuad *)position,yaw,0.0f);
        if (!math_random_int_below(400)) chainblade_pick_idle_anim_pal(self,0);
        if (distance<40.0f && distance>5.0f && FastDecTimer((short *)&state->throw_delay)) {
            if (math_random_int_below(2)) {
                moby_set_state(self, CHAINBLADE_THROWS_LEFT, CHAINBLADE_IN_AIR);
                if (!math_random_int_below(6)) chainblade_pick_idle_anim_pal(self,0);
            } else {
                moby_set_state(self, CHAINBLADE_THROWS_RIGHT, CHAINBLADE_IN_AIR);
                if (!math_random_int_below(6)) chainblade_pick_idle_anim_pal(self,0);
            }
        }
        if (chainblade_should_land_pal(self)) moby_set_state(self, CHAINBLADE_LANDS, CHAINBLADE_IN_AIR);
        if (chainblade_is_helper_ready(self)) moby_set_state(self, CHAINBLADE_FLIES_TO_REST, CHAINBLADE_IN_AIR);
        break;
    case CHAINBLADE_THROWS_LEFT:
        if (moby_enters_state(self)) state->chain_thrown=0;
        if (!state->chain_thrown) {
            result=chainblade_move_to_throw_position_pal(self);
            switch (result) {
            case 0: chainblade_end_chain_throw(self); moby_set_state(self, CHAINBLADE_FLIES, -1); break;
            case 2:
                if (self->seq!=10 && self->next_seq!=10) anim_start_blended_pal(self,10,0,6);
                break;
            }
        } else {
            vec_copy(position, self->position);
            chainblade_steer_toward_pal(self,(VecQuad *)position,self->rot[2],0.0f);
        }
        if (!state->chain_thrown && self->seq==10 && frame>19.0f) {
            vec_clear_128((VecQuad *)state->move.velocity); chainblade_start_chain_throw(self,0); state->chain_thrown=1;
        }
        if (state->chain_thrown) {
            result=chainblade_update_chain_throw_pal(self,0);
            switch (result) {
            case 1: moby_set_state(self, CHAINBLADE_PULLS_LEFT, CHAINBLADE_IN_AIR); break;
            case 2: chainblade_end_chain_throw(self); state->chain_thrown=0; break;
            }
        }
        if (state->chain_thrown==1 && self->seq==10 && frame>27.0f) moby_set_state(self, CHAINBLADE_HOLDS_LEFT, CHAINBLADE_IN_AIR);
        break;
    case CHAINBLADE_HOLDS_LEFT:
        if (moby_enters_state(self) && self->next_seq!=11) anim_start_blended_pal(self,11,0,6);
        vec_copy(position, self->position);
        chainblade_steer_toward_pal(self,(VecQuad *)position,self->rot[2],0.0f);
        if (state->chain_thrown && chainblade_update_chain_throw_pal(self,0)==2) {
            moby_set_state(self, CHAINBLADE_PULLS_LEFT, CHAINBLADE_IN_AIR); chainblade_end_chain_throw(self); state->chain_thrown=0;
        }
        break;
    case CHAINBLADE_PULLS_LEFT:
        if (moby_enters_state(self) && self->next_seq!=12) anim_start_blended_pal(self,12,0,6);
        if (state->chain_thrown && chainblade_update_chain_throw_pal(self,0)==2) { chainblade_end_chain_throw(self); state->chain_thrown=0; }
        vec_copy(position, self->position);
        chainblade_steer_toward_pal(self,(VecQuad *)position,self->rot[2],0.0f);
        if (!state->chain_thrown && self->seq==12 && frame>6.0f) { chainblade_end_chain_throw(self); moby_set_state(self, CHAINBLADE_FLIES, CHAINBLADE_IN_AIR); }
        break;
    case CHAINBLADE_THROWS_RIGHT:
        if (moby_enters_state(self)) state->chain_thrown=0;
        if (!state->chain_thrown) {
            result=chainblade_move_to_throw_position_pal(self);
            switch (result) {
            case 0: chainblade_end_chain_throw(self); moby_set_state(self, CHAINBLADE_FLIES, -1); break;
            case 2:
                if (self->seq!=13 && self->next_seq!=13) anim_start_blended_pal(self,13,0,6);
                break;
            }
        } else {
            vec_copy(position, self->position);
            chainblade_steer_toward_pal(self,(VecQuad *)position,self->rot[2],0.0f);
        }
        if (!state->chain_thrown && self->seq==13 && frame>19.0f) {
            vec_clear_128((VecQuad *)state->move.velocity); chainblade_start_chain_throw(self,1); state->chain_thrown=1;
        }
        if (state->chain_thrown) {
            result=chainblade_update_chain_throw_pal(self,1);
            switch (result) {
            case 1: moby_set_state(self, CHAINBLADE_PULLS_RIGHT, CHAINBLADE_IN_AIR); break;
            case 2: chainblade_end_chain_throw(self); state->chain_thrown=0; break;
            }
        }
        if (state->chain_thrown==1 && self->seq==13 && frame>27.0f) moby_set_state(self, CHAINBLADE_HOLDS_RIGHT, CHAINBLADE_IN_AIR);
        break;
    case CHAINBLADE_HOLDS_RIGHT:
        if (moby_enters_state(self) && self->next_seq!=14) anim_start_blended_pal(self,14,0,6);
        vec_copy(position, self->position);
        chainblade_steer_toward_pal(self,(VecQuad *)position,self->rot[2],0.0f);
        if (state->chain_thrown && chainblade_update_chain_throw_pal(self,1)==2) { moby_set_state(self, CHAINBLADE_PULLS_RIGHT, CHAINBLADE_IN_AIR); chainblade_end_chain_throw(self); state->chain_thrown=0; }
        break;
    case CHAINBLADE_PULLS_RIGHT:
        if (moby_enters_state(self) && self->next_seq!=15) anim_start_blended_pal(self,15,0,6);
        if (state->chain_thrown && chainblade_update_chain_throw_pal(self,1)==2) { chainblade_end_chain_throw(self); state->chain_thrown=0; }
        vec_copy(position, self->position);
        chainblade_steer_toward_pal(self,(VecQuad *)position,self->rot[2],0.0f);
        if (!state->chain_thrown && self->seq==15 && frame>6.0f) { chainblade_end_chain_throw(self); moby_set_state(self, CHAINBLADE_FLIES, CHAINBLADE_IN_AIR); }
        break;
    case CHAINBLADE_IS_HIT_IN_AIR:
        *(VecQuad *)position=*(VecQuad *)state->anchor;
        chainblade_steer_toward_pal(self,(VecQuad *)position,self->rot[2],0.0f);
        events=moby_update_hit_reaction(self,(void *)&state->reaction.fade.timer);
        if ((events&1)==1) { moby_set_state(self, CHAINBLADE_LANDS, CHAINBLADE_IN_AIR); state->is_blocked=1; break; }
        animFlags=events&2;
        goto modeEleven;
    case CHAINBLADE_TAKES_OFF:
        if (moby_enters_state(self) && self->next_seq!=17) anim_start_blended_pal(self,17,0,8);
        { float animationFrame=moby_get_anim_value(self);
        if (self->seq==17 && animationFrame>9.0f) { self->behavior=CHAINBLADE_IN_AIR; self->state_flags&=~MOBY_BEHAVIOR_STARTED; }
        animFlags=self->anim_flags&2;
        }
    modeEleven:
        if (animFlags) moby_set_state(self, CHAINBLADE_FLIES, CHAINBLADE_IN_AIR);
        break;
    case CHAINBLADE_LANDS:
        if (moby_enters_state(self)) {
            state->move.flags&=~4;
            if (self->next_seq!=9) anim_start_blended_pal(self,9,0,8);
            chainblade_end_chain_throw(self);
        }
        if (self->position[2]<g_chainblade_landing_point[2]+1.0f && self->position[2]>g_chainblade_landing_point[2]) {
            if (self->seq!=18 && self->next_seq!=18) anim_start_blended_pal(self,18,0,8);
            moby_step_at_own_position_factor_pal(self,yaw);
        } else {
            qcopy_nc(position,self->position); position[2]=g_chainblade_landing_point[2];
            chainblade_steer_toward_pal(self,(VecQuad *)position,yaw,0.0f);
        }
        if (self->seq==18 && (state->move.ground_frames!=0 || self->position[2]<g_chainblade_landing_point[2]+0.2f)) {
            if (state->is_blocked) { anim_start_blended_pal(self,4,0,2); state->reaction.phase=0; moby_set_state(self, CHAINBLADE_IS_HIT, CHAINBLADE_WAS_HIT); }
            else moby_set_state(self, CHAINBLADE_WALKS, CHAINBLADE_ON_GROUND);
            if (self->seq==18 && frame>8.0f && frame<10.0f) {
                EFFECT->shake[0].amplitude=0.2f; EFFECT->shake[0].frames=21; EFFECT->shake[0].frames_max=0;
            }
        }
        break;
    }
    chainblade_update_effects_timers_pal(self);
}
