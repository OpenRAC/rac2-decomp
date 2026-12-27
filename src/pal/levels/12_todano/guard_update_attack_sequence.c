#include "common.h"
#include "pal_frames.h"
#include "game/gameplay.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"

#include "moby_classes.h"
#include "pvars/trooper.h"
#include "structs/moby.h"
#include "game/enemies.h"
extern s32 g_guard_attack_sequence_value __attribute__((sda));
extern s32 path_is_entry_reachable_pal(void *, s32);
extern void guard_switch_animation_pal(void *, s32, s32, s32);
extern void anim_start_blended_pal(void *, s32, s32, s32);

/* Runs the guard's attack animation sequence. When one animation finishes it picks the next,
   and it keeps the held partner object in the right pose (PAL: 50 Hz timings). */
void guard_update_attack_sequence_pal(Moby *moby)
{
    TrooperVars *vars=moby->pvars;
    s32 ready=1;
    if (vars->path!=-1) ready=path_is_entry_reachable_pal(moby,vars->path)!=0;
    if (ready) {
        switch(moby->behavior) {
        case TROOPER_COMES:
            vars->move.flags&=~4;
            if (vars->wake_flags&2) vars->wake_flags=0;
            enemy_select_path(moby,vars->after_entry_path,-1);
            if (vars->leaves_entry) {
                guard_switch_animation_pal(moby,4,0,math_random_int_range(7,12));
                moby_set_state(moby, TROOPER_TURNS_TO_PATH, TROOPER_FIGHTS);
            } else {
                guard_switch_animation_pal(moby,12,0,math_random_int_range(7,12));
                moby_set_state(moby, TROOPER_TURNS_TO_HERO, TROOPER_FIGHTS);
            }
            break;
        case TROOPER_GOES_HOME:
            enemy_select_path(moby,vars->start_path,-1);
            moby_set_state(moby, TROOPER_STANDS, TROOPER_SLEEPS);
            break;
        case TROOPER_FIGHTS: {
            s32 grab_done=path_toggle_handle_cache(moby);
            if (!vars->keeps_moving || grab_done) {
                guard_switch_animation_pal(moby,12,0,math_random_int_range(7,12));
                moby_set_state(moby, TROOPER_TURNS_TO_HERO, TROOPER_FIGHTS);
                vars->shot_timer=PAL_FRAMES(g_guard_attack_sequence_value);
            }
            break;
        }
        case TROOPER_SLEEPS:
        case TROOPER_LOOKS_AROUND:
            path_toggle_handle_cache(moby);
            if(moby->anim_flags&MOBY_ANIM_ENDED) {
                s32 side=rand()&1;
                guard_switch_animation_pal(moby,side,0,math_random_int_range(10,20));
                moby_set_state(moby, TROOPER_STANDS, -1);
            }
            break;
        }
    } else if(vars->keeps_moving && moby->behavior==TROOPER_FIGHTS) {
        Moby *partner=vars->torso;
        if(partner && partner->oclass==MOBY_CLASS_TROOPER_TORSO && partner->state!=MOBY_FREE && partner->state!=MOBY_DELETED) {
            vars->checks_other_arm=0;
            vars->shoots_up=1;
            if(partner->seq==10) guard_aim_hand_helper_at_target_pal(moby);
            else if(partner->next_seq!=10) anim_start_blended_pal(partner,10,0,10);
        }
    }
}
