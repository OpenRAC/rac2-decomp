#include "common.h"
#include "structs/hero.h"
#include "vector_math.h"
extern HeroEase g_hero_joint_eases[];

/* Updates hero motion response pose terms for modes 64, 75 and substates 2/4. */
void UpdateHeroMotionResponseParameters(void)
{
    float opposite_turn, weight;
    if (g_hero.state.current == HERO_STATE_CLANK_RUN) {
        float turn, scaled;
        turn = g_hero.motion.yaw_rate * 9.0f;
        if (turn > 0.7f) turn = 0.7f;
        else if (turn < -0.7f) turn = -0.7f;
        turn = turn * math_fabs(turn) * 1.25f;
        weight = g_hero.motion.flat_speed * 19.999998f;
        opposite_turn = -turn;
        scaled = opposite_turn * 0.2f;
        g_hero_joint_eases[CLANK_JOINT_BASE].rot_target.f[0] = scaled;
        if (weight > 1.0f) weight = 1.0f;
        if (weight < 0.0f) weight = 0.0f;
        g_hero_joint_eases[CLANK_JOINT_NECK].rot_target.f[2] = turn;
        g_hero_joint_eases[CLANK_JOINT_BASE].rot_target.f[0] = scaled * weight;
        g_hero_joint_eases[CLANK_JOINT_NECK].rot_target.f[0] = opposite_turn * 0.35f;
        g_hero_joint_eases[CLANK_JOINT_HEAD].rot_target.f[2] = turn * 1.35f;
        g_hero_joint_eases[CLANK_JOINT_HEAD].rot_target.f[1] = math_fabs(turn) * 0.25f;
    } else if (g_hero.state.current == HERO_STATE_CLANK_GLIDE) {
        float turn, sway, bend, twist, twist_limit;
        turn = g_hero.motion.yaw_error * 1.6f;
        if (turn > 1.25f) turn = 1.25f;
        else if (turn < -1.25f) turn = -1.25f;
        sway = -turn * 0.52f;
        g_hero_joint_eases[CLANK_JOINT_BASE].rot_target.f[0] = sway;
        if (sway > 0.28f) g_hero_joint_eases[CLANK_JOINT_BASE].rot_target.f[0] = 0.28f;
        else if (sway < -0.28f) g_hero_joint_eases[CLANK_JOINT_BASE].rot_target.f[0] = -0.28f;
        bend = turn * 1.7f;
        g_hero_joint_eases[CLANK_JOINT_HEAD].rot_target.f[2] = bend;
        g_hero_joint_eases[CLANK_JOINT_NECK].rot_target.f[2] = turn * 0.58f;
        if (bend > 0.7f) g_hero_joint_eases[CLANK_JOINT_HEAD].rot_target.f[2] = 0.7f;
        else if (bend < -0.7f) g_hero_joint_eases[CLANK_JOINT_HEAD].rot_target.f[2] = -0.7f;
        twist = math_fabs(turn) * 0.2f;
        g_hero_joint_eases[CLANK_JOINT_HEAD].rot_target.f[1] = twist;
        twist_limit = 0.2f;
        if (twist_limit < twist) goto store_clamp;
        twist_limit = -0.2f;
        if (twist < twist_limit) {
        store_clamp:
            g_hero_joint_eases[CLANK_JOINT_HEAD].rot_target.f[1] = twist_limit;
        }
        g_hero_joint_eases[CLANK_JOINT_HEAD].rot_target.f[0] = math_fabs(turn) * 0.16f;
    } else if (g_hero.state.control_mode == HERO_MODE_FALL || g_hero.state.control_mode == HERO_MODE_JUMP) {
        float turn;
        turn = g_hero.motion.yaw_error;
        if (turn > 1.4f) turn = 1.4f;
        else if (turn < -1.4f) turn = -1.4f;
        g_hero_joint_eases[CLANK_JOINT_NECK].rot_target.f[2] = turn * 0.29f;
        g_hero_joint_eases[CLANK_JOINT_HEAD].rot_target.f[2] = turn * 0.87f;
    }
}
