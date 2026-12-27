#include "common.h"
#include "pal_frames.h"
#include "game/gameplay.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"

#include "moby_classes.h"
#include "pvars/trooper.h"
#include "structs/moby.h"
extern s32 g_guard_attack_sequence_value __attribute__((sda));
extern s32 path_is_entry_reachable_pal(void *, s32);
extern void guard_switch_animation_pal(void *, s32, s32, s32);
extern s32 path_toggle_handle_cache(void *);
extern void anim_start_blended_pal(void *, s32, s32, s32);

/* Runs the guard's attack animation sequence. When one animation finishes it picks the next,
   and it keeps the held partner object in the right pose (PAL: 50 Hz timings). */
void guard_update_attack_sequence_pal(Moby *self)
{
    TrooperVars *vars=self->pvars;
    s32 ready=1;
    if (vars->path!=-1) ready=path_is_entry_reachable_pal(self,vars->path)!=0;
    if (ready) {
        switch(self->behavior) {
        case 3:
            vars->move.flags&=~4;
            if (vars->wake_flags&2) vars->wake_flags=0;
            enemy_select_path(self,vars->after_entry_path,-1);
            if (vars->leaves_entry) {
                guard_switch_animation_pal(self,4,0,math_random_int_range(7,12));
                moby_set_state(self, TROOPER_TURNS_TO_PATH, TROOPER_FIGHTS);
            } else {
                guard_switch_animation_pal(self,12,0,math_random_int_range(7,12));
                moby_set_state(self, TROOPER_TURNS_TO_HERO, TROOPER_FIGHTS);
            }
            break;
        case 4:
            enemy_select_path(self,vars->start_path,-1);
            moby_set_state(self, TROOPER_STANDS, TROOPER_SLEEPS);
            break;
        case 5: {
            s32 grab_done=path_toggle_handle_cache(self);
            if (!vars->keeps_moving || grab_done) {
                guard_switch_animation_pal(self,12,0,math_random_int_range(7,12));
                moby_set_state(self, TROOPER_TURNS_TO_HERO, TROOPER_FIGHTS);
                vars->shot_timer=PAL_FRAMES(g_guard_attack_sequence_value);
            }
            break;
        }
        case 1:
        case 6:
            path_toggle_handle_cache(self);
            if(self->anim_flags&MOBY_ANIM_ENDED) {
                s32 side=rand()&1;
                guard_switch_animation_pal(self,side,0,math_random_int_range(10,20));
                moby_set_state(self, TROOPER_STANDS, -1);
            }
            break;
        }
    } else if(vars->keeps_moving && self->behavior==TROOPER_FIGHTS) {
        Moby *helper=vars->torso;
        if(helper && helper->oclass==MOBY_CLASS_TROOPER_TORSO && helper->state!=MOBY_FREE && helper->state!=MOBY_DELETED) {
            vars->checks_other_arm=0;
            vars->shoots_up=1;
            if(helper->seq==10) guard_aim_hand_helper_at_target_pal(self);
            else if(helper->next_seq!=10) anim_start_blended_pal(helper,10,0,10);
        }
    }
}
