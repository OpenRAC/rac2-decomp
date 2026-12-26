#include "common.h"
#include "pvars/path_enemy.h"
#include "structs/moby.h"
extern int g_robot_kill_counter MACRO_ADDR;
extern int g_hero_l12_control_mode MACRO_ADDR;
typedef struct L12GlobalState {
    char pad0[0x24]; int f24;
    char pad28[0x40]; int f68; short f6C;
    char pad6E[4]; short f72;
} L12GlobalState;
extern L12GlobalState g_path_shooter_state;
extern char *g_path_zone_table[];
extern void path_enemy_init_scale(void *);
extern int moby_dispatch_action_by_kind(void *,void *);
extern void DeleteMoby(void *);
extern void moby_set_state(void *,int,int);
extern int math_random_int_below(int);
extern void anim_start_blended(void *,int,int,int);
extern int enemy_claim_attack_turn(void *,int);
/* The wrapper leaves func_002B50E0's integer status in the return register. */
extern int moby_step_at_own_position_factor(void *,float);
extern s32 snd_resume_music_stream(void);
extern void tourist_increment_counters(int);
extern int path_find_next_stop_point(void *,int);
extern int AimAtPathCursorAndAdvance(void *);
extern float FastAddRotations(float,float);
extern int fast_dec_word_timer(void *);
extern int flag_set_first_pending(void *);
extern void SpawnEffectParticleRing(void *);
extern void enemy_tick_timers_age(void *);

/* Updates a path-walking enemy (moby class 4076): it waits, shoots at the hero in bursts, walks its route and comes back to its start spot. */
void path_shooter_update(Moby *obj) {
    PathEnemyVars *vars=obj->pvars;
    int anim_index;
    if(g_robot_kill_counter==13) {
        if(g_hero_l12_control_mode!=2) {
            obj->flags=(obj->flags&0xFFBE)|0x1000;
            obj->collision=obj->pclass->collision;
        } else {
            obj->collision=0;
            obj->flags=(obj->flags|0x41)&0xEFFF;
        }
        return;
    }
    path_enemy_init_scale(obj);
    switch(obj->behavior) {
    case 1:
        { int flags=moby_dispatch_action_by_kind(obj,&vars->reaction.fade.timer);
        if(flags&1) {DeleteMoby(obj);return;}
        if(flags&2) moby_set_state(obj,4,0); }
        break;
    case 0: break;
    }
    switch(obj->state) {
    case 2:
        if((obj->anim_flags&2) && enemy_claim_attack_turn(obj,vars->slot)) {
            moby_set_state(obj,8,-1);
            anim_index=math_random_int_below(4);
            if(anim_index==vars->anim_index) {if(anim_index!=3) anim_index++; else anim_index=0;}
            goto set_attack_animation;
        }
        break;
    case 8:
        moby_step_at_own_position_factor(obj,vars->back_heading);
        if(g_path_shooter_state.f72==3 && g_path_shooter_state.f6C<6000) {
            snd_resume_music_stream(); moby_set_state(obj,5,-1);
        }
        break;
    case 5:
        if(!g_path_shooter_state.f68 && g_path_shooter_state.f24==-1) {
            tourist_increment_counters(vars->group_id);
            moby_set_state(obj,6,-1);
            if(obj->next_seq) anim_start_blended(obj,0,0,20);
            vars->stop_point=path_find_next_stop_point(obj,vars->cursor);
        } else if(obj->anim_flags&2) {
            anim_index=math_random_int_below(4);
            if(anim_index==vars->anim_index) {if(anim_index!=3)anim_index++;else anim_index=0;}
            if(obj->next_seq!=anim_index+1) anim_start_blended(obj,anim_index+1,0,20);
            vars->anim_index=anim_index;
        }
        break;
    case 6:
        if(AimAtPathCursorAndAdvance(obj)) {
            if(vars->stop_point==*(int *)((u8 *)(g_path_zone_table[vars->zone]) + 0)-1) {
                moby_set_state(obj,3,-1);
                if(obj->next_seq!=9)anim_start_blended(obj,9,0,20);
            } else {
                moby_set_state(obj,7,-1);
                if(obj->next_seq)anim_start_blended(obj,0,0,20);
                vars->attack_delay=120;
                vars->back_heading=FastAddRotations(obj->rot[2],3.141590118408203f);
            }
        }
        break;
    case 7:
        moby_step_at_own_position_factor(obj,vars->back_heading);
        if(fast_dec_word_timer(&vars->attack_delay) && enemy_claim_attack_turn(obj,vars->slot)) {
            moby_set_state(obj,8,-1);
            anim_index=math_random_int_below(4);
            if(anim_index==vars->anim_index){if(anim_index!=3)anim_index++;else anim_index=0;}
set_attack_animation:
            if(obj->next_seq!=anim_index+1)anim_start_blended(obj,anim_index+1,0,20);
            vars->anim_index=anim_index;
            (vars->slot)++;
        }
        break;
    case 3:
        if(obj->anim_flags&2) {
            vars->stop_point=0; vars->cursor=0; vars->slot=0;
            moby_set_state(obj,10,-1);
        }
        break;
    case 10:
        if(flag_set_first_pending(obj)) {
            vars->fall_delay=25; obj->collision=0;
            obj->flags=(obj->flags|0x41)&0xEFFF;
        }
        if(fast_dec_word_timer(&vars->fall_delay)) {
            moby_set_state(obj,1,-1);
            qcopy(obj->position,vars->last_position);
        }
        SpawnEffectParticleRing(obj);
        break;
    case 1:
        obj->collision=0; obj->flags=(obj->flags|0x41)&0xEFFF;
        break;
    }
    enemy_tick_timers_age(obj);
}
