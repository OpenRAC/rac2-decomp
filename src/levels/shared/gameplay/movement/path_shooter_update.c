#include "common.h"
#include "structs/path.h"
#include "structs/music.h"
#include "pvars/path_enemy.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/animation.h"
#include "game/audio.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/enemies.h"
#include "globals/path_shooter_state.h"
extern int g_robot_kill_counter MACRO_ADDR;
extern int g_current_game_mode_l12 MACRO_ADDR;
extern LevelPath *g_paths_l12[];
/* The wrapper leaves moby_step_controller's integer status in the return register. */

/* Updates a path-walking enemy (moby class 4076): it waits, shoots at the hero in bursts, walks its route and comes back to its start spot. */
void path_shooter_update(Moby *obj) {
    PathEnemyVars *vars=obj->pvars;
    int anim_index;
    if(g_robot_kill_counter==13) {
        if(g_current_game_mode_l12!=2) {
            obj->flags=(obj->flags&~(MOBY_HIDDEN | MOBY_NO_ANIM))|0x1000;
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
        { int flags=moby_update_hit_reaction(obj,&vars->reaction.fade.timer);
        if(flags&1) {DeleteMoby(obj);return;}
        if(flags&2) moby_set_state(obj,4,0); }
        break;
    case 0: break;
    }
    switch(obj->state) {
    case PATH_ENEMY_STARTS:
        if((obj->anim_flags&2) && enemy_claim_attack_turn(obj,vars->slot)) {
            moby_set_state(obj,PATH_ENEMY_HITS,-1);
            anim_index=math_random_int_below(4);
            if(anim_index==vars->anim_index) {if(anim_index!=3) anim_index++; else anim_index=0;}
            goto set_attack_animation;
        }
        break;
    case PATH_ENEMY_HITS:
        moby_step_at_own_position_factor(obj,vars->back_heading);
        if(g_music_state.secondary.state==3 && g_music_state.secondary.track<6000) {
            snd_resume_music_stream(); moby_set_state(obj,PATH_ENEMY_PICKS_STOP,-1);
        }
        break;
    case PATH_ENEMY_PICKS_STOP:
        if(!(s32)g_music_state.secondary.handle && g_music_state.queued_secondary_track==-1) {
            tourist_increment_counters(vars->group_id);
            moby_set_state(obj,PATH_ENEMY_FOLLOWS_PATH,-1);
            if(obj->next_seq) anim_start_blended(obj,0,0,20);
            vars->stop_point=path_find_next_stop_point(obj,vars->cursor);
        } else if(obj->anim_flags&2) {
            anim_index=math_random_int_below(4);
            if(anim_index==vars->anim_index) {if(anim_index!=3)anim_index++;else anim_index=0;}
            if(obj->next_seq!=anim_index+1) anim_start_blended(obj,anim_index+1,0,20);
            vars->anim_index=anim_index;
        }
        break;
    case PATH_ENEMY_FOLLOWS_PATH:
        if(AimAtPathCursorAndAdvance(obj)) {
            if(vars->stop_point==g_paths_l12[vars->zone]->count-1) {
                moby_set_state(obj,PATH_ENEMY_IS_HIT,-1);
                if(obj->next_seq!=9)anim_start_blended(obj,9,0,20);
            } else {
                moby_set_state(obj,PATH_ENEMY_WAITS_AT_STOP,-1);
                if(obj->next_seq)anim_start_blended(obj,0,0,20);
                vars->attack_delay=120;
                vars->back_heading=FastAddRotations(obj->rot[2],3.14159f);
            }
        }
        break;
    case PATH_ENEMY_WAITS_AT_STOP:
        moby_step_at_own_position_factor(obj,vars->back_heading);
        if(fast_dec_word_timer(&vars->attack_delay) && enemy_claim_attack_turn(obj,vars->slot)) {
            moby_set_state(obj,PATH_ENEMY_HITS,-1);
            anim_index=math_random_int_below(4);
            if(anim_index==vars->anim_index){if(anim_index!=3)anim_index++;else anim_index=0;}
set_attack_animation:
            if(obj->next_seq!=anim_index+1)anim_start_blended(obj,anim_index+1,0,20);
            vars->anim_index=anim_index;
            vars->slot++;
        }
        break;
    case PATH_ENEMY_IS_HIT:
        if(obj->anim_flags&2) {
            vars->stop_point=0; vars->cursor=0; vars->slot=0;
            moby_set_state(obj,PATH_ENEMY_DISSOLVES,-1);
        }
        break;
    case PATH_ENEMY_DISSOLVES:
        if(moby_enters_state(obj)) {
            vars->fall_delay=25; obj->collision=0;
            obj->flags=(obj->flags|0x41)&0xEFFF;
        }
        if(fast_dec_word_timer(&vars->fall_delay)) {
            moby_set_state(obj,PATH_ENEMY_IS_GONE,-1);
            qcopy(obj->position,vars->last_position);
        }
        SpawnEffectParticleRing(obj);
        break;
    case PATH_ENEMY_IS_GONE:
        obj->collision=0; obj->flags=(obj->flags|0x41)&0xEFFF;
        break;
    }
    enemy_tick_timers_age(obj);
}
