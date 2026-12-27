#include "common.h"
#include "globals/request_queue.h"
#include "units.h"
#include "pal_frames.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/animation.h"
#include "game/save.h"
#include "game/text.h"
#include "game/hero.h"
#include "vector_math.h"
/* coin_gated_door_update_pal, the PAL copy of coin_gated_door_update: the same C, with 50 Hz timers and PAL message ids. */
#include "structs/pad.h"
#include "pvars/coin_gated.h"
#include "structs/moby.h"
#include "structs/hero.h"
extern RequestQueue g_request_queue_l06;
extern char g_str_coin_door_message[];
extern unsigned char g_door_destroy_flag, g_challenge_mode_flag, g_cheats;
extern unsigned char g_coin_door_flag NOT_SDA;
extern int g_object_state_flags_c NOT_SDA, g_current_game_mode_l06;
extern int g_player_bolts MACRO_ADDR;
/* Only +4 is accessed; the object's real base is not known. */
extern struct { int pad; int flag; } g_weapon_wheel_slot_seven_l06 MACRO_ADDR;
extern struct { int normal, challenge; } g_coin_door_costs NOT_SDA;
extern Moby *g_moby_pool_start_l06;
extern void hero_reset_position_and_direction_pal(void *,void *,int,int), STUB_printf(char *);
extern void snd_play_indexed_pal(int);
extern void anim_start_blended_pal(char *,int,int,int);
static __inline__ void joint_step(char *obj,char *joint,int index,float speed,float limit)
{
    joint_turn_update(obj,joint,index,speed,limit);
}

/* Updates a coin-gated door: waits for the hero, asks for payment, takes the coins and opens (PAL: 50 Hz timings). */
void coin_gated_door_update_pal(Moby *obj)
{
    float target[4], origin[4], delta[4];
    CoinGatedVars *state=obj->pvars;
    float speed, limit, yaw, pitch, angle;
    int active;
    switch(obj->state) {
    case 0:
        if(g_door_destroy_flag) goto destroy;
        moby_reset_vars_defaults(obj);
        if(state->is_open) moby_set_state(obj,6,-1);
        else if(g_object_state_flags_c&0x400) moby_set_state(obj,2,-1);
        else moby_set_state(obj,1,-1);
        break;
    case 1:
        if(IsPointInCuboid(g_hero.motion.pos,state->cuboid_index)) {
            level_apply_index_for_key(obj);
            req_push_queue(&g_request_queue_l06,0x4a);
            req_launch_queued(&g_request_queue_l06);
            moby_set_state(obj,2,-1);
        }
        break;
    case 2: {
        g_weapon_wheel_slot_seven_l06.flag=1;
        if(g_current_game_mode_l06==2) {obj->in_view=0;obj->flags|=1;}
        if(game_is_either_mode_two()) break;
        g_weapon_wheel_slot_seven_l06.flag=0;
        obj->flags&=0xfffe; obj->in_view=1;
        target[0]=456.0800f;target[1]=251.2400f;target[2]=68.9200f;
        origin[2]=-DEG(120);
        hero_reset_position_and_direction_pal(target,origin,0,1);
        {
            int challenge = g_challenge_mode_flag;
            int coins = g_player_bolts;
            if(challenge) {
                if(coins>=g_coin_door_costs.challenge) {moby_set_state(obj,4,-1);break;}
            } else if(coins>=g_coin_door_costs.normal) goto state4;
            moby_set_state(obj,3,-1);
            break;
        state4:
            moby_set_state(obj,4,-1);break;
        }
    }
    case 3: {
        int challenge = g_challenge_mode_flag;
        int coins = g_player_bolts;
        if(challenge ? g_coin_door_costs.challenge<coins : g_coin_door_costs.normal<coins) {
            moby_set_state(obj,4,-1); break;
        }
        if(hero_is_reachable_for_count(obj,10,2.5f)) {
            module_call_table_handler(150);
            text_print_localized_formatted(0x1320,g_challenge_mode_flag ? g_coin_door_costs.challenge : g_coin_door_costs.normal,-1);
            level_apply_index_for_key(obj);
        }
        break;
    }
    case 4: {
        int challenge = g_challenge_mode_flag;
        int coins = g_player_bolts;
        if(challenge ? coins<g_coin_door_costs.challenge : coins<g_coin_door_costs.normal) {
            module_call_table_handler(150);moby_set_state(obj,3,-1);break;
        }
        if(hero_is_reachable_for_count(obj,10,2.5f)) {
            module_call_table_handler(150);
            text_print_localized_formatted(0x1321,g_challenge_mode_flag ? g_coin_door_costs.challenge : g_coin_door_costs.normal,-1);
            level_apply_index_for_key(obj);
            if(g_pad_state.pressed&PAD_TRIANGLE) {
                req_push_queue(&g_request_queue_l06,0x4b);req_push_queue(&g_request_queue_l06,7);req_push_queue(&g_request_queue_l06,0x4c);req_launch_queued(&g_request_queue_l06);moby_set_state(obj,5,-1);
            }
        }
        break;
    }
    case 5:
        g_weapon_wheel_slot_seven_l06.flag=1;
        if(g_current_game_mode_l06==2) {obj->in_view=0;obj->flags|=1;}
        if(game_is_either_mode_two()) break;
        g_weapon_wheel_slot_seven_l06.flag=0;obj->in_view=1;obj->flags&=0xfffe;
        if(obj->group!=255) moby_set_byte_on_group(obj->group,1);
        STUB_printf(g_str_coin_door_message);
        g_coin_door_flag=1;
        if(!g_door_destroy_flag) {
            moby_mark_flag_and_append_to_list(7);snd_play_indexed_pal(7);
            {
                int challenge = g_challenge_mode_flag;
                int coins = g_player_bolts;
                int left;
                if(challenge) left=coins-g_coin_door_costs.challenge;
                else left=coins-g_coin_door_costs.normal;
                g_player_bolts=left;
            }
            module_call_table_handler(150);
        }
        if(state->linked_moby!=-1) *(unsigned char *)((u8 *)g_moby_pool_start_l06 + ((state->linked_moby<<8)+0xbc))=1;
        MemcardSave(0,-1);
        DeleteMoby(obj);
        return;
    case 6:
        if(g_current_game_mode_l06==2) {obj->in_view=0;obj->flags|=1;}
        else {obj->in_view=1;obj->flags&=0xfffe;}
        if(g_door_destroy_flag) {destroy:DeleteMoby(obj);return;}
        break;
    }
    if(obj->state) {
        if(obj->next_seq==2 && FastDecTimer(&state->idle_delay)) {
            state->idle_delay=FloatToInt((math_random_float_range(1200,2400)*5.0f+2.0f)*0.16666667f);
            if(obj->next_seq!=3) anim_start_blended_pal(obj,3,0,PAL_FRAMES(math_random_int_range(10,20)));
        } else if(obj->anim_flags&2) {
            if(obj->next_seq!=2) anim_start_blended_pal(obj,2,0,PAL_FRAMES(math_random_int_range(10,20)));
            obj->anim_speed=math_random_float_range(0.9f,1.1f);
        }
    }
    speed=0.02f;
    limit=0.3f;
    active=0;
    if(obj->next_seq==2) {
        active=1;
        if(vec_distance_xy(obj->position,g_hero.motion.pos)<8.0f && FastDiffRots(obj->rot[2],fast_arc_tan(g_hero.motion.body_center[0]-obj->position[0],g_hero.motion.body_center[1]-obj->position[1]))<DEG(90)) {
            if(FastVecLength(g_hero.motion.displacement)>0.01f) state->look_frames=100;
            else fast_dec_word_timer(&state->look_frames);
        } else if(state->look_frames) {state->look_frames=0;qcopy(state->look_target,g_hero.motion.body_center);}
        if(fast_dec_word_timer(&state->look_delay)) {
            state->look_delay=FloatToInt((math_random_float_range(180,300)*5.0f+2.0f)*0.16666667f);
            angle=FastAddRotations(obj->rot[2],math_random_float_range(-90,90)*DEG(1));
            vec_build_spherical_offset(state->look_target,6,angle,math_random_float_range(0,30)*DEG(1));
            FastVecAdd(state->look_target,state->look_target,obj->position);
        }
        if(state->look_frames) {qcopy(target,g_hero.motion.body_center);speed=0.04f;limit=0.3f;}
        else qcopy(target,state->look_target);
    }
    if(active) {
        qcopy(origin,obj->position);origin[2]+=2;
        FastVecSub(delta,target,origin);
        yaw=fast_subtract_rotations(fast_arc_tan(delta[0],delta[1]),obj->rot[2]);
        pitch=-fast_arc_tan(vec_length_xy(delta),delta[2]);
        if(yaw>DEG(90)) yaw=DEG(90);
        else if(yaw< -DEG(90)) yaw= -DEG(90);
        if(pitch>DEG(30)) pitch=DEG(30);
        else if(pitch< -DEG(30)) pitch= -DEG(30);
        state->pitch=pitch;state->head_yaw=yaw*0.6f;state->head_turn.goal[2]=yaw*0.4f;
    }
    if(g_cheats) state->talk_distance=2.75f;
    joint_step(obj,state,0,speed*1.44f,limit*1.44f);joint_step(obj,&state->head_turn,1,speed*1.44f,limit*1.44f);
}
