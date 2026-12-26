#include "common.h"
#include "structs/moby.h"
#include "pvars/todano_guard.h"
extern s32 g_guard_attack_sequence_value __attribute__((sda));

extern s32 path_is_entry_reachable(void *, s32);
extern s32 enemy_select_path(void *, s32, s32);
extern s32 math_random_int_range(s32, s32);
extern void guard_switch_animation(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 path_toggle_handle_cache(void *);
extern s32 func_001163B0(void);
extern void anim_start_blended(void *, s32, s32, s32);
/* Runs the guard's attack animation sequence. When one animation finishes it picks the next,
   and it keeps the held partner object in the right pose. */
void guard_update_attack_sequence(Moby *moby)
{
    TodanoGuardVars *vars=moby->pvars;
    s32 ready=1;
    if (vars->unk_2DC!=-1) ready=path_is_entry_reachable(moby,vars->unk_2DC)!=0;
    if (ready) {
        switch(moby->behavior) {
        case 3:
            vars->unk_138&=~4;
            if (((u8 *)vars)[0x302]&2) ((u8 *)vars)[0x302]=0;
            enemy_select_path(moby,vars->path_index_2BC,-1);
            if (((u8 *)vars)[0x30E]) {
                guard_switch_animation(moby,4,0,math_random_int_range(7,12));
                moby_set_state(moby,4,5);
            } else {
                guard_switch_animation(moby,12,0,math_random_int_range(7,12));
                moby_set_state(moby,8,5);
            }
            break;
        case 4:
            enemy_select_path(moby,vars->path_index_2B4,-1);
            moby_set_state(moby,5,1);
            break;
        case 5: {
            s32 grab_done=path_toggle_handle_cache(moby);
            if (!((u8 *)vars)[0x303] || grab_done) {
                guard_switch_animation(moby,12,0,math_random_int_range(7,12));
                moby_set_state(moby,8,5);
                vars->guard_attack_sequence=g_guard_attack_sequence_value;
            }
            break;
        }
        case 1:
        case 6:
            path_toggle_handle_cache(moby);
            if(moby->anim_flags&MOBY_ANIM_ENDED) {
                s32 side=func_001163B0()&1;
                guard_switch_animation(moby,side,0,math_random_int_range(10,20));
                moby_set_state(moby,5,-1);
            }
            break;
        }
    } else if(((u8 *)vars)[0x303] && moby->behavior==5) {
        Moby *partner=vars->target;
        if(partner && partner->oclass==0x114B /* moby class 4427 */ && partner->state!=MOBY_FREE && partner->state!=MOBY_DELETED) {
            ((u8 *)vars)[0x30C]=0;
            vars->unk_30D=1;
            if(partner->seq==10) guard_aim_hand_helper_at_target(moby);
            else if(partner->next_seq!=10) anim_start_blended(partner,10,0,10);
        }
    }
}
