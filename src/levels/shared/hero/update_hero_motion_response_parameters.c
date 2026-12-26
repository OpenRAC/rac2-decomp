#include "common.h"
#include "structs/hero.h"
extern char g_hero_item_attach_records[];


extern float math_fabs(float);

/* Prefix views; the storage declarations above keep the owners' extents unknown. */
typedef struct {
    char pad[0x10E0];
    float f10E0;
    char p10E4[4];
    float f10E8;
    char p10EC[0x1190 - 0x10EC];
    float f1190, f1194, f1198;
    char p119C[0x1240 - 0x119C];
    float f1240;
} MotionPose;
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
        ((MotionPose *)g_hero_item_attach_records)->f1240 = scaled;
        if (weight > 1.0f) weight = 1.0f;
        if (weight < 0.0f) weight = 0.0f;
        ((MotionPose *)g_hero_item_attach_records)->f10E8 = turn;
        ((MotionPose *)g_hero_item_attach_records)->f1240 = scaled * weight;
        ((MotionPose *)g_hero_item_attach_records)->f10E0 = opposite_turn * 0.35f;
        ((MotionPose *)g_hero_item_attach_records)->f1198 = turn * 1.35f;
        ((MotionPose *)g_hero_item_attach_records)->f1194 = math_fabs(turn) * 0.25f;
    } else if (g_hero.state.current == HERO_STATE_CLANK_GLIDE) {
        float turn, sway, bend, twist, twist_limit;
        turn = g_hero.motion.yaw_error * 1.6f;
        if (turn > 1.25f) turn = 1.25f;
        else if (turn < -1.25f) turn = -1.25f;
        sway = -turn * 0.52f;
        ((MotionPose *)g_hero_item_attach_records)->f1240 = sway;
        if (sway > 0.28f) ((MotionPose *)g_hero_item_attach_records)->f1240 = 0.28f;
        else if (sway < -0.28f) ((MotionPose *)g_hero_item_attach_records)->f1240 = -0.28f;
        bend = turn * 1.7f;
        ((MotionPose *)g_hero_item_attach_records)->f1198 = bend;
        ((MotionPose *)g_hero_item_attach_records)->f10E8 = turn * 0.58f;
        if (bend > 0.7f) ((MotionPose *)g_hero_item_attach_records)->f1198 = 0.7f;
        else if (bend < -0.7f) ((MotionPose *)g_hero_item_attach_records)->f1198 = -0.7f;
        twist = math_fabs(turn) * 0.2f;
        ((MotionPose *)g_hero_item_attach_records)->f1194 = twist;
        twist_limit = 0.2f;
        if (twist_limit < twist) goto store_clamp;
        twist_limit = -0.2f;
        if (twist < twist_limit) {
        store_clamp:
            ((MotionPose *)g_hero_item_attach_records)->f1194 = twist_limit;
        }
        ((MotionPose *)g_hero_item_attach_records)->f1190 = math_fabs(turn) * 0.16f;
    } else if (g_hero.state.control_mode == HERO_MODE_FALL || g_hero.state.control_mode == HERO_MODE_JUMP) {
        float turn;
        turn = g_hero.motion.yaw_error;
        if (turn > 1.4f) turn = 1.4f;
        else if (turn < -1.4f) turn = -1.4f;
        ((MotionPose *)g_hero_item_attach_records)->f10E8 = turn * 0.29f;
        ((MotionPose *)g_hero_item_attach_records)->f1198 = turn * 0.87f;
    }
}

