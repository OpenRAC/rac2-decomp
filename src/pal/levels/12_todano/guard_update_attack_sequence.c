#include "include_asm.h"

#include "common.h"
#include "pvars/guard.h"
#include "structs/moby.h"
extern s32 g_guard_attack_sequence_value __attribute__((sda));
extern s32 path_is_entry_reachable_pal(void *, s32);
extern s32 enemy_select_path(void *, s32, s32);
extern s32 math_random_int_range(s32, s32);
extern void guard_switch_animation_pal(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 path_toggle_handle_cache(void *);
extern s32 func_001163B0(void);
extern void anim_start_blended_pal(void *, s32, s32, s32);

/* Runs the guard's attack animation sequence. When one animation finishes it picks the next,
   and it keeps the held partner object in the right pose (PAL: 50 Hz timings). */
void guard_update_attack_sequence_pal(Moby *self)
{
    GuardVars *vars=self->pvars;
    s32 ready=1;
    if (*(s32 *)&vars->charge_angle!=-1) ready=path_is_entry_reachable_pal(self,*(s32 *)&vars->charge_angle)!=0;
    if (ready) {
        switch(self->behavior) {
        case 3:
            *(s32 *)&vars->move.walk_anim&=~4;
            if (*(u8 *)((u8 *)vars + 0x302)&2) *(u8 *)((u8 *)vars + 0x302)=0;
            enemy_select_path(self,vars->follows_shield,-1);
            if (*(u8 *)((u8 *)vars + 0x30E)) {
                guard_switch_animation_pal(self,4,0,math_random_int_range(7,12));
                moby_set_state(self,4,5);
            } else {
                guard_switch_animation_pal(self,12,0,math_random_int_range(7,12));
                moby_set_state(self,8,5);
            }
            break;
        case 4:
            enemy_select_path(self,vars->leave_area,-1);
            moby_set_state(self,5,1);
            break;
        case 5: {
            s32 grab_done=path_toggle_handle_cache(self);
            if (!*(u8 *)((u8 *)vars + 0x303) || grab_done) {
                guard_switch_animation_pal(self,12,0,math_random_int_range(7,12));
                moby_set_state(self,8,5);
                *(u16 *)&vars->head_turn.manip.joint_id=((s32)(g_guard_attack_sequence_value) * 5 + 2) / 6;
            }
            break;
        }
        case 1:
        case 6:
            path_toggle_handle_cache(self);
            if(self->anim_flags&MOBY_ANIM_ENDED) {
                s32 side=func_001163B0()&1;
                guard_switch_animation_pal(self,side,0,math_random_int_range(10,20));
                moby_set_state(self,5,-1);
            }
            break;
        }
    } else if(*(u8 *)((u8 *)vars + 0x303) && self->behavior==5) {
        Moby *helper=*(void **)&vars->head_turn.manip.quat[2];
        if(helper && helper->oclass==0x114B /* moby class 4427 */ && helper->state!=MOBY_FREE && helper->state!=MOBY_DELETED) {
            *(u8 *)&vars->head_turn.manip.scale[3]=0;
            *(u8 *)((u8 *)vars + 0x30D)=1;
            if(helper->seq==10) guard_aim_hand_helper_at_target_pal(self);
            else if(helper->next_seq!=10) anim_start_blended_pal(helper,10,0,10);
        }
    }
}
