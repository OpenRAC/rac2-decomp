#include "common.h"
#include "structs/moby.h"
extern s32 g_guard_attack_sequence_value __attribute__((sda));

typedef struct { char pad[0x2F0]; u8 *slots[2]; } SlotVars;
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
    u8 *vars=moby->pvars;
    s32 ready=1;
    if (*(s32 *)(vars+0x2DC)!=-1) ready=path_is_entry_reachable(moby,*(s32 *)(vars+0x2DC))!=0;
    if (ready) {
        switch(moby->behavior) {
        case 3:
            *(s32 *)(vars+0x138)&=~4;
            if (vars[0x302]&2) vars[0x302]=0;
            enemy_select_path(moby,*(s32 *)(vars+0x2BC),-1);
            if (vars[0x30E]) {
                guard_switch_animation(moby,4,0,math_random_int_range(7,12));
                moby_set_state(moby,4,5);
            } else {
                guard_switch_animation(moby,12,0,math_random_int_range(7,12));
                moby_set_state(moby,8,5);
            }
            break;
        case 4:
            enemy_select_path(moby,*(s32 *)(vars+0x2B4),-1);
            moby_set_state(moby,5,1);
            break;
        case 5: {
            s32 grab_done=path_toggle_handle_cache(moby);
            if (!vars[0x303] || grab_done) {
                guard_switch_animation(moby,12,0,math_random_int_range(7,12));
                moby_set_state(moby,8,5);
                *(u16 *)(vars+0x2E4)=g_guard_attack_sequence_value;
            }
            break;
        }
        case 1:
        case 6:
            path_toggle_handle_cache(moby);
            if(moby->anim_flags&2) {
                s32 side=func_001163B0()&1;
                guard_switch_animation(moby,side,0,math_random_int_range(10,20));
                moby_set_state(moby,5,-1);
            }
            break;
        }
    } else if(vars[0x303] && moby->behavior==5) {
        Moby *partner=*(u8 **)(vars+0x2F8);
        if(partner && partner->oclass==0x114B /* moby class 4427 */ && partner->state!=0xFE && partner->state!=0xFD) {
            vars[0x30C]=0;
            vars[0x30D]=1;
            if(partner->seq==10) guard_aim_hand_helper_at_target(moby);
            else if(partner->next_seq!=10) anim_start_blended(partner,10,0,10);
        }
    }
}
