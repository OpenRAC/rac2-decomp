#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "pvars/trooper.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/math.h"

/* guard_aim_hand_helper_at_target_pal, the PAL copy of guard_aim_hand_helper_at_target: the same C, with the timer
   period scaled to 50 Hz and the per-frame steps at 0.02 and 0.04. */

extern f32 g_guard_hand_aim_speed __attribute__((sda));
extern s32 g_guard_attack_sequence_value __attribute__((sda));
extern f32 g_guard_near_distance __attribute__((sda));
extern s32 guard_is_line_of_sight_blocked(void *, s32, s32, s32);
extern char *moby_spawn_aimed_effect(void *, void *, f32, void *);

typedef struct { char pad[0x2F0]; u8 *slots[2]; } SlotVars;

/* Fires the helper object held in the guard's hand toward the target, while limiting how
   steeply it can aim up or down (PAL: 50 Hz timings). */
void guard_aim_hand_helper_at_target_pal(Moby *self)
{
    TrooperVars *vars = self->pvars;
    s32 near = 1;
    s32 side, shift;
    u8 *hand;
    f32 hand_pos[4] __attribute__((aligned(16)));
    f32 aim_vec[4] __attribute__((aligned(16)));
    if (!(vec_distance_xy(self->position, vars->aim.moby->position) < g_guard_near_distance)) near=0;
    if (vars->torso == 0) return;
    if (!FastDecTimer(&vars->shot_timer)) return;
    side = (self->state_time / PAL_FRAMES(g_guard_attack_sequence_value)) & 1;
    shift = side ? 5 : 4;
    if ((*(u16 *)(((u8 *)vars->torso)+0x7C) >> shift) & 1) {
        if (!guard_is_line_of_sight_blocked(self,1,0,vars->shoots_up!=0)) return;
        hand = ((SlotVars *)vars)->slots[side];
        if (hand && *(s16 *)(hand+0xAA)==0xD66 /* moby class 3430 */ && hand[0x20]!=0xFE && hand[0x20]!=0xFD) {
            vars->shot_timer=PAL_FRAMES(g_guard_attack_sequence_value);
            moby_transform_joint_to_world(((SlotVars *)vars)->slots[side],0,hand_pos);
            FastVecSub(aim_vec,vars->aim.position,hand_pos);
            vec_scale_to_length(aim_vec,aim_vec,g_guard_hand_aim_speed * PAL_SPEED(PER_SEC(1)));
            if (!near && !vars->shoots_up) {
                if (aim_vec[2] > PAL_SPEED(PER_SEC(2))) aim_vec[2]=PAL_SPEED(PER_SEC(2));
                else if (aim_vec[2] < -PAL_SPEED(PER_SEC(2))) aim_vec[2]=-PAL_SPEED(PER_SEC(2));
            }
            vec_scale_to_length(aim_vec,aim_vec,g_guard_hand_aim_speed * PAL_SPEED(PER_SEC(1)));
            moby_spawn_aimed_effect(self,aim_vec,(f32)vars->info.damage,hand_pos);
        }
    } else vars->shot_timer=PAL_FRAMES(g_guard_attack_sequence_value);
}
