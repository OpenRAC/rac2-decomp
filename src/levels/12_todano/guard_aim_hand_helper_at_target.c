#include "common.h"
#include "pvars/guard.h"
#include "structs/moby.h"
extern f32 g_guard_hand_aim_speed __attribute__((sda));
extern s32 g_guard_attack_sequence_value __attribute__((sda));
extern f32 g_guard_near_distance __attribute__((sda));
extern f32 vec_distance_xy(void *, void *);
extern s32 FastDecTimer(void *);
extern s32 guard_is_line_of_sight_blocked(void *, s32, s32, s32);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, f32);
extern char *moby_spawn_aimed_effect(void *, void *, f32, void *);

typedef struct { char pad[0x2F0]; u8 *slots[2]; } SlotVars;

/* Fires the helper object held in the guard's hand toward the target, while limiting how
   steeply it can aim up or down. */
void guard_aim_hand_helper_at_target(Moby *moby)
{
    GuardVars *vars = moby->pvars;
    s32 near = 1;
    s32 side, shift;
    u8 *hand;
    f32 hand_pos[4] __attribute__((aligned(16)));
    f32 delta[4] __attribute__((aligned(16)));
    if (!(vec_distance_xy(moby->position, ((u8 *)(void *)vars->aim.moby)+0x10) < g_guard_near_distance)) near=0;
    if (*(void **)&vars->head_turn.manip.quat[2] == 0) return;
    if (!FastDecTimer((u16 *)&vars->head_turn.manip.joint_id)) return;
    side = (moby->state_time / g_guard_attack_sequence_value) & 1;
    shift = side ? 5 : 4;
    if ((*(u16 *)(((u8 *)*(void **)&vars->head_turn.manip.quat[2])+0x7C) >> shift) & 1) {
        if (!guard_is_line_of_sight_blocked(moby,1,0,*(u8 *)((u8 *)vars + 0x30D)!=0)) return;
        hand = ((SlotVars *)vars)->slots[side];
        if (hand && *(s16 *)(hand+0xAA)==0xD66 /* moby class 3430 */ && hand[0x20]!=0xFE && hand[0x20]!=0xFD) {
            *(u16 *)&vars->head_turn.manip.joint_id=g_guard_attack_sequence_value;
            moby_transform_joint_to_world(((SlotVars *)vars)->slots[side],0,hand_pos);
            FastVecSub(delta,vars->aim.position,hand_pos);
            vec_scale_to_length(delta,delta,g_guard_hand_aim_speed * 0.016666668f);
            if (!near && !*(u8 *)((u8 *)vars + 0x30D)) {
                if (delta[2] > 0.033333335f) delta[2]=0.033333335f;
                else if (delta[2] < -0.033333335f) delta[2]=-0.033333335f;
            }
            vec_scale_to_length(delta,delta,g_guard_hand_aim_speed * 0.016666668f);
            moby_spawn_aimed_effect(moby,delta,(f32)vars->info.damage,hand_pos);
        }
    } else *(u16 *)&vars->head_turn.manip.joint_id=g_guard_attack_sequence_value;
}
