#include "common.h"
#include "structs/moby.h"
#include "pvars/chainblade.h"
#include "structs/hero.h"
#include "enums/item_id.h"

typedef int Quadword __attribute__((mode(TI)));
/* Partial current dispatch context; the payload's full extent is not inferred. */
typedef struct {
    u8 reserved_00[0x18]; u8 enabled, count, kind; u8 reserved_1b[0x65]; u8 payload[1];
} DispatchContext;
typedef unsigned long DispatchFlags;
typedef struct { u8 prefix[0x160]; float amount; int reserved164; int kind; int detail; } EffectTuning;
extern EffectTuning g_camera_l02_state;
#define EFFECT (&D_L02_001BA3C0)
extern float g_chainblade_angle_step __attribute__((sda));
extern float g_chainblade_landing_point[4];
extern float arenaPosition[4] SDATA(D_L02_001B01B0);
extern float g_chainblade_start_waypoint[4] __attribute__((sda));
extern float g_chainblade_alt_waypoint[4] __attribute__((sda));
extern int g_chainblade_story_active __attribute__((sda));
extern int g_one_shot_flag;
extern unsigned char g_item_enabled_flags[] MACRO_ADDR;
extern void chainblade_handle_hits(char *);
extern float vec_distance_xy(void *, void *);
extern float fast_vec_dist(void *, void *);
extern float fast_arc_tan(float, float);
extern float moby_get_anim_value(char *);
extern int flag_set_second_pending(u8 *);
extern int flag_set_first_pending(u8 *);
extern void moby_set_controller_speed_limits(u8 *, float, float, float, float);
extern void chainblade_end_chain_throw(char *);
extern int cam_hook_return_minus_one(char *);
extern void anim_start_blended(char *, int, int, int);
extern void moby_set_state(u8 *, s32, s32);
extern void chainblade_step_follow_point(char *);
extern void chainblade_steer_toward(char *, Quadword *, float, float);
extern float math_random_float_range(float, float);
extern int math_random_int_below(int);
extern void chainblade_clear_phase_flag(char *);
extern void brawler_advance_damage_stage(char *);
extern void arena_set_current_boss(char *, char *);
/* Keeps func_002B50E0's int result in v0. */
extern int moby_step_at_own_position(char *);
extern void chainblade_pick_idle_anim(char *, int);
extern float vec_distance_squared_xy(void *, void *);
extern int moby_l01_turn_toward_target(char *, char *);
extern float FastDiffRots(float, float);
/* Retail passes self at every site; the leaf does not read it. */
extern void chainblade_reset_trail(char *);
extern void chainblade_start_swing_hit(char *, int);
extern void chainblade_record_trail_sample(char *, int);
extern int chainblade_should_take_off(char *);
extern int chainblade_is_helper_ready(char *);
extern DispatchFlags moby_dispatch_action_by_kind(void *, DispatchContext *);
/* Extra caller slots are retained at this legacy entry; its leaf ignores them. */
extern void moby_set_anim_type_three(void *, int, int);
extern int snd_play_from_global_bank(int, int, void *);
extern void value_set_entry_by_index(int, int);
extern void part_queue_moby_for_glow(char *, int, void (*)(char *));
extern void chainblade_reset_to_idle(char *);
extern int moby_step_at_own_position_factor(u8 *, float);
extern void chainblade_pick_wander_goal(char *);
extern int FastDecTimer(short *);
extern int chainblade_should_land(char *);
extern int chainblade_move_to_throw_position(char *);
extern void vec_clear_128(Quadword *);
extern void chainblade_start_chain_throw(char *, int);
extern int chainblade_update_chain_throw(char *, int);
extern void chainblade_update_effects_timers(char *);
#define SET_MODE(m,r) func_002A7750((u8 *)self,(m),(r))

/* Drive the large Maktar sentry's locomotion and paired throw sequences. */
/* Per-frame update handler of the Chainblade moby (class 2552). */
void chainblade_update(Moby *self)
{
    ChainbladeVars *state=self->pvars;
    float target[4] __attribute__((aligned(16)));
    float position[4] __attribute__((aligned(16)));
    float distance, yaw, frame, value, scale;
    int result;
    DispatchFlags events, animFlags;
    unsigned char flags;

    g_chainblade_angle_step=0.7853981633974483f;
    chainblade_handle_hits(self);
    qcopy(target, (((ChainbladeVars *)state)->target)+0x10);
    distance=vec_distance_xy(self->position,target);
    yaw=fast_arc_tan(target[0]-self->position[0],target[1]-self->position[1]);
    frame=moby_get_anim_value(self);
    flags=self->behavior;
    switch (flags) {
    case 1:
        if (flag_set_second_pending((u8 *)self)) {
            (((ChainbladeVars *)state)->reaction.no_motion)=0; (((ChainbladeVars *)state)->reaction.state)=8; (((ChainbladeVars *)state)->reaction.behavior)=3; (((ChainbladeVars *)state)->move.flags)&=~4; (((ChainbladeVars *)state)->info.aim_height)=3.0f;
            moby_set_controller_speed_limits((u8 *)self,0.0044444446f,0.13333334f,0.008435759f,0.20943955f);
            chainblade_end_chain_throw(self); (((ChainbladeVars *)state)->move.area_path)=cam_hook_return_minus_one((char *)self->parent);
        }
    break;
    case 2:
        if (flag_set_second_pending((u8 *)self)) {
            (((ChainbladeVars *)state)->reaction.state)=18; (((ChainbladeVars *)state)->reaction.behavior)=4; (((ChainbladeVars *)state)->reaction.no_motion)=1; (((ChainbladeVars *)state)->move.flags)|=4;
            (((ChainbladeVars *)state)->info.aim_height)=5.0f; (((ChainbladeVars *)state)->move.area_path)=-1;
        }
        if (self->position[2]<g_chainblade_landing_point[2]-1.0f)
            self->position[2]=g_chainblade_landing_point[2]-1.0f;
    break;
    case 3:
    case 4:
        if (flag_set_second_pending((u8 *)self)) chainblade_end_chain_throw(self);
    }
    switch (self->state) {
    case 1: return;
    case 2:
        if (flag_set_first_pending((u8 *)self)) {
            g_chainblade_story_active=1; self->state_time=0;
            if (self->next_seq) anim_start_blended(self,0,0,10);
        }
        if (self->state_time>120) {
            if (self->seq!=9) {
                if (self->next_seq!=9) anim_start_blended(self,9,0,10);
                self->behavior=2; qcopy(((ChainbladeVars *)state)->anchor, self->position);
                qcopy(((ChainbladeVars *)state)->waypoint, g_chainblade_alt_waypoint);
            } else {
                chainblade_step_follow_point(self); *(Quadword *)position=*(Quadword *)((ChainbladeVars *)state)->anchor;
                chainblade_steer_toward(self,(Quadword *)position,
                    fast_arc_tan(target[0]-self->position[0],target[1]-self->position[1]),0.0f);
            }
        }
        if (vec_distance_xy(self->position,arenaPosition)<18.0f) { (((ChainbladeVars *)state)->timer)=0; SET_MODE(20,2); }
        break;
    case 3:
        if (flag_set_first_pending((u8 *)self)) {
            if (self->next_seq!=9) anim_start_blended(self,9,0,10);
            qcopy(((ChainbladeVars *)state)->anchor, self->position);
            value=math_random_float_range(20.0f,40.0f);
            scale=0.017453294f;
            value*=scale;
            if (math_random_int_below(2)) value=-value;
            (((ChainbladeVars *)state)->orbit_angle)=value; qcopy(((ChainbladeVars *)state)->waypoint, g_chainblade_start_waypoint);
            chainblade_clear_phase_flag(self); brawler_advance_damage_stage(((char *)((ChainbladeVars *)state)->boss));
            arena_set_current_boss((char *)self->parent,((char *)((ChainbladeVars *)state)->boss));
        }
        chainblade_step_follow_point(self); *(Quadword *)position=*(Quadword *)((ChainbladeVars *)state)->anchor;
        chainblade_steer_toward(self,(Quadword *)position,
            fast_arc_tan(g_hero.motion.pos[0]-self->position[0],g_hero.motion.pos[1]-self->position[1]),0.0f);
        if (fast_vec_dist(self->position,((ChainbladeVars *)state)->waypoint)<0.5f) SET_MODE(4,1);
        break;
    case 4:
        if (flag_set_first_pending((u8 *)self) && self->next_seq) anim_start_blended(self,0,0,15);
        moby_step_at_own_position(self);
        if (((ChainbladeVars *)state)->was_hit) SET_MODE(2,1);
        break;
    case 6:
        if (flag_set_first_pending((u8 *)self) && self->next_seq!=1) anim_start_blended(self,1,0,10);
        if (!math_random_int_below(400)) chainblade_pick_idle_anim(self,-1);
        if (vec_distance_squared_xy(target,arenaPosition)<529.0f)
            moby_l01_turn_toward_target(self,(char *)target);
        else chainblade_pick_idle_anim(self,1);
        if ((self->seq==1 && frame>1.0f && frame<3.0f) || (frame>16.0f && frame<18.0f)) {
            EFFECT->amount=0.05f; EFFECT->kind=25; EFFECT->detail=0;
        }
        if (distance<9.0f && FastDiffRots(yaw,self->rot[2])<0.087266475f
                && frame>3.0f && frame<15.0f) SET_MODE(7,1);
        break;
    case 7:
        if (flag_set_first_pending((u8 *)self)) {
            if (self->next_seq!=2) anim_start_blended(self,2,0,10);
            chainblade_reset_trail(self); self->command=0;
        }
        if (self->seq==2 && frame>19.0f && frame<23.0f) {
            chainblade_start_swing_hit(self,0); chainblade_record_trail_sample(self,0);
        } else if (self->command==0 && self->seq==2 && frame>23.0f) {
            chainblade_reset_trail(self); self->command=1;
        } else if (self->seq==2 && frame>32.0f && frame<36.0f) {
            chainblade_start_swing_hit(self,1); chainblade_record_trail_sample(self,1);
        } else if (self->command==1 && self->seq==2 && frame>36.0f) {
            chainblade_reset_trail(self); self->command=2;
        }
        if (self->anim_flags&2) {
            if (chainblade_should_take_off(self) || chainblade_is_helper_ready(self)) SET_MODE(19,1); else SET_MODE(6,1);
            if (!math_random_int_below(3) || g_hero.damage_source_moby==self)
                chainblade_pick_idle_anim(self,g_hero.damage_source_moby==self ? 0 : -1);
        }
        break;
    case 8:
        qcopy(position,self->position);
        if ((((ChainbladeVars *)state)->info.health)>0.0f) {
            events=moby_dispatch_action_by_kind(self,(void *)&((ChainbladeVars *)state)->reaction.fade.timer);
            if ((events&2)==2) if (chainblade_should_take_off(self) || chainblade_is_helper_ready(self)) SET_MODE(19,1); else SET_MODE(6,1);
        } else if (frame>95.0f && frame<97.0f) {
            EFFECT->amount=0.4f; EFFECT->kind=25; EFFECT->detail=0;
        } else if (frame>110.0f) SET_MODE(9,-1);
        if (vec_distance_xy(self->position,arenaPosition)>18.0f)
            qcopy(self->position, position);
        break;
    case 9:
        if (flag_set_first_pending((u8 *)self)) {
            *(int *)&self->anim_speed=0; self->state_time=0;
            moby_set_anim_type_three(self,0,-1); self->collision=self->pclass->collision;
        }
        if (self->state_time>60) {
            int storyActive = g_chainblade_story_active;
            self->anim_speed=1.0f;
            if (storyActive && !g_item_enabled_flags[ITEM_PLAIN_PACK]) {
                g_item_enabled_flags[ITEM_PLAIN_PACK]=1; snd_play_from_global_bank(1,0,0); value_set_entry_by_index(0x1233,-1); g_one_shot_flag=1;
            }
            part_queue_moby_for_glow(self,0,chainblade_reset_to_idle);
            if (((char *)((ChainbladeVars *)state)->boss) && (u8)((char *)((ChainbladeVars *)state)->boss)[0x20]!=254 && (u8)((char *)((ChainbladeVars *)state)->boss)[0x20]!=253 && (u8)((char *)((ChainbladeVars *)state)->boss)[0x20]>2) {
                brawler_advance_damage_stage(((char *)((ChainbladeVars *)state)->boss)); arena_set_current_boss((char *)self->parent,((char *)((ChainbladeVars *)state)->boss));
            }
        }
        break;
    case 10:
        if (self->behavior==2) {
            *(Quadword *)position=*(Quadword *)((ChainbladeVars *)state)->waypoint;
            chainblade_steer_toward(self,(Quadword *)position,yaw,0.0f);
        } else moby_step_at_own_position_factor((u8 *)self,self->rot[2]);
        if (self->anim_flags&2) { SET_MODE((state->previous_state),(state->previous_behavior)); *(int *)&self->anim_speed=0; }
        break;
    case 11:
        if (flag_set_first_pending((u8 *)self)) {
            if (self->next_seq!=9) anim_start_blended(self,9,0,10);
            (((ChainbladeVars *)state)->throw_delay)=0; qcopy(((ChainbladeVars *)state)->anchor, self->position);
            value=math_random_float_range(20.0f,40.0f);
            scale=0.017453294f;
            value*=scale;
            if (math_random_int_below(2)) value=-value;
            (((ChainbladeVars *)state)->orbit_angle)=value;
        }
        chainblade_pick_wander_goal(self); chainblade_step_follow_point(self);
        *(Quadword *)position=*(Quadword *)((ChainbladeVars *)state)->anchor;
        chainblade_steer_toward(self,(Quadword *)position,yaw,0.0f);
        if (!math_random_int_below(400)) chainblade_pick_idle_anim(self,0);
        if (distance<40.0f && distance>5.0f && FastDecTimer((short *)&((ChainbladeVars *)state)->throw_delay)) {
            if (math_random_int_below(2)) {
                SET_MODE(12,2);
                if (!math_random_int_below(6)) chainblade_pick_idle_anim(self,0);
            } else {
                SET_MODE(15,2);
                if (!math_random_int_below(6)) chainblade_pick_idle_anim(self,0);
            }
        }
        if (chainblade_should_land(self)) SET_MODE(20,2);
        if (chainblade_is_helper_ready(self)) SET_MODE(3,2);
        break;
    case 12:
        if (flag_set_first_pending((u8 *)self)) (((ChainbladeVars *)state)->chain_thrown)=0;
        if (!(((ChainbladeVars *)state)->chain_thrown)) {
            result=chainblade_move_to_throw_position(self);
            switch (result) {
            case 0: chainblade_end_chain_throw(self); SET_MODE(11,-1); break;
            case 2:
                if (self->seq!=10 && self->next_seq!=10) anim_start_blended(self,10,0,7);
                break;
            }
        } else {
            *(Quadword *)position=*(Quadword *)self->position;
            chainblade_steer_toward(self,(Quadword *)position,self->rot[2],0.0f);
        }
        if (!(((ChainbladeVars *)state)->chain_thrown) && self->seq==10 && frame>19.0f) {
            vec_clear_128((Quadword *)((ChainbladeVars *)state)->move.velocity); chainblade_start_chain_throw(self,0); (((ChainbladeVars *)state)->chain_thrown)=1;
        }
        if (((ChainbladeVars *)state)->chain_thrown) {
            result=chainblade_update_chain_throw(self,0);
            switch (result) {
            case 1: SET_MODE(14,2); break;
            case 2: chainblade_end_chain_throw(self); (((ChainbladeVars *)state)->chain_thrown)=0; break;
            }
        }
        if ((((ChainbladeVars *)state)->chain_thrown)==1 && self->seq==10 && frame>27.0f) SET_MODE(13,2);
        break;
    case 13:
        if (flag_set_first_pending((u8 *)self) && self->next_seq!=11) anim_start_blended(self,11,0,7);
        *(Quadword *)position=*(Quadword *)self->position;
        chainblade_steer_toward(self,(Quadword *)position,self->rot[2],0.0f);
        if ((((ChainbladeVars *)state)->chain_thrown) && chainblade_update_chain_throw(self,0)==2) {
            SET_MODE(14,2); chainblade_end_chain_throw(self); (((ChainbladeVars *)state)->chain_thrown)=0;
        }
        break;
    case 14:
        if (flag_set_first_pending((u8 *)self) && self->next_seq!=12) anim_start_blended(self,12,0,7);
        if ((((ChainbladeVars *)state)->chain_thrown) && chainblade_update_chain_throw(self,0)==2) { chainblade_end_chain_throw(self); (((ChainbladeVars *)state)->chain_thrown)=0; }
        *(Quadword *)position=*(Quadword *)self->position;
        chainblade_steer_toward(self,(Quadword *)position,self->rot[2],0.0f);
        if (!(((ChainbladeVars *)state)->chain_thrown) && self->seq==12 && frame>6.0f) { chainblade_end_chain_throw(self); SET_MODE(11,2); }
        break;
    case 15:
        if (flag_set_first_pending((u8 *)self)) (((ChainbladeVars *)state)->chain_thrown)=0;
        if (!(((ChainbladeVars *)state)->chain_thrown)) {
            result=chainblade_move_to_throw_position(self);
            switch (result) {
            case 0: chainblade_end_chain_throw(self); SET_MODE(11,-1); break;
            case 2:
                if (self->seq!=13 && self->next_seq!=13) anim_start_blended(self,13,0,7);
                break;
            }
        } else {
            *(Quadword *)position=*(Quadword *)self->position;
            chainblade_steer_toward(self,(Quadword *)position,self->rot[2],0.0f);
        }
        if (!(((ChainbladeVars *)state)->chain_thrown) && self->seq==13 && frame>19.0f) {
            vec_clear_128((Quadword *)((ChainbladeVars *)state)->move.velocity); chainblade_start_chain_throw(self,1); (((ChainbladeVars *)state)->chain_thrown)=1;
        }
        if (((ChainbladeVars *)state)->chain_thrown) {
            result=chainblade_update_chain_throw(self,1);
            switch (result) {
            case 1: SET_MODE(17,2); break;
            case 2: chainblade_end_chain_throw(self); (((ChainbladeVars *)state)->chain_thrown)=0; break;
            }
        }
        if ((((ChainbladeVars *)state)->chain_thrown)==1 && self->seq==13 && frame>27.0f) SET_MODE(16,2);
        break;
    case 16:
        if (flag_set_first_pending((u8 *)self) && self->next_seq!=14) anim_start_blended(self,14,0,7);
        *(Quadword *)position=*(Quadword *)self->position;
        chainblade_steer_toward(self,(Quadword *)position,self->rot[2],0.0f);
        if ((((ChainbladeVars *)state)->chain_thrown) && chainblade_update_chain_throw(self,1)==2) { SET_MODE(17,2); chainblade_end_chain_throw(self); (((ChainbladeVars *)state)->chain_thrown)=0; }
        break;
    case 17:
        if (flag_set_first_pending((u8 *)self) && self->next_seq!=15) anim_start_blended(self,15,0,7);
        if ((((ChainbladeVars *)state)->chain_thrown) && chainblade_update_chain_throw(self,1)==2) { chainblade_end_chain_throw(self); (((ChainbladeVars *)state)->chain_thrown)=0; }
        *(Quadword *)position=*(Quadword *)self->position;
        chainblade_steer_toward(self,(Quadword *)position,self->rot[2],0.0f);
        if (!(((ChainbladeVars *)state)->chain_thrown) && self->seq==15 && frame>6.0f) { chainblade_end_chain_throw(self); SET_MODE(11,2); }
        break;
    case 18:
        *(Quadword *)position=*(Quadword *)((ChainbladeVars *)state)->anchor;
        chainblade_steer_toward(self,(Quadword *)position,self->rot[2],0.0f);
        events=moby_dispatch_action_by_kind(self,(void *)&((ChainbladeVars *)state)->reaction.fade.timer);
        if ((events&1)==1) { SET_MODE(20,2); (((ChainbladeVars *)state)->is_blocked)=1; break; }
        animFlags=events&2;
        goto modeEleven;
    case 19:
        if (flag_set_first_pending((u8 *)self) && self->next_seq!=17) anim_start_blended(self,17,0,10);
        { float animationFrame=moby_get_anim_value(self);
        if (self->seq==17 && animationFrame>9.0f) { self->behavior=2; self->pending_flags&=~2; }
        animFlags=self->anim_flags&2;
        }
    modeEleven:
        if (animFlags) SET_MODE(11,2);
        break;
    case 20:
        if (flag_set_first_pending((u8 *)self)) {
            (((ChainbladeVars *)state)->move.flags)&=~4;
            if (self->next_seq!=9) anim_start_blended(self,9,0,10);
            chainblade_end_chain_throw(self);
        }
        if (self->position[2]<g_chainblade_landing_point[2]+1.0f && self->position[2]>g_chainblade_landing_point[2]) {
            if (self->seq!=18 && self->next_seq!=18) anim_start_blended(self,18,0,10);
            moby_step_at_own_position_factor((u8 *)self,yaw);
        } else {
            qcopy_nc(position,self->position); position[2]=g_chainblade_landing_point[2];
            chainblade_steer_toward(self,(Quadword *)position,yaw,0.0f);
        }
        if (self->seq==18 && ((((ChainbladeVars *)state)->move.ground_frames)!=0 || self->position[2]<g_chainblade_landing_point[2]+0.2f)) {
            if (((ChainbladeVars *)state)->is_blocked) { anim_start_blended(self,4,0,3); (((ChainbladeVars *)state)->reaction.phase)=0; SET_MODE(8,3); }
            else SET_MODE(6,1);
            if (self->seq==18 && frame>8.0f && frame<10.0f) {
                EFFECT->amount=0.2f; EFFECT->kind=25; EFFECT->detail=0;
            }
        }
        break;
    }
    chainblade_update_effects_timers(self);
}
