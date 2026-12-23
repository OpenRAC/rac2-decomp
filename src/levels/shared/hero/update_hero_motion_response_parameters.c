#include "common.h"
extern char g_hero_state[];
extern char g_hero_item_attach_records[];
typedef struct {
    char reserved000[0x174];
    float weight;
    char reserved178[0x2C];
    float x, y;
    char reserved1AC[0x20E8];
    int mode;
    int reserved2298;
    int submode;
} CameraPlayerPrefix;

#define PLAYER (*(CameraPlayerPrefix *)D_00189E20)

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
    if (PLAYER.mode == 64) {
        float turn, scaled;
        turn = PLAYER.x * 9.0f;
        if (turn > 0.7f) turn = 0.7f;
        else if (turn < -0.7f) turn = -0.7f;
        turn = turn * math_fabs(turn) * 1.25f;
        weight = PLAYER.weight * 19.999998f;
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
    } else if (PLAYER.mode == 75) {
        float turn, sway, bend, twist, twist_limit;
        turn = PLAYER.y * 1.6f;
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
    } else if (PLAYER.submode == 2 || PLAYER.submode == 4) {
        float turn;
        turn = PLAYER.y;
        if (turn > 1.4f) turn = 1.4f;
        else if (turn < -1.4f) turn = -1.4f;
        ((MotionPose *)g_hero_item_attach_records)->f10E8 = turn * 0.29f;
        ((MotionPose *)g_hero_item_attach_records)->f1198 = turn * 0.87f;
    }
}

