#include "common.h"
#include "enums/item_id.h"
#include "pal_units.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/hero.h"
#include "game/camera.h"

extern Hero g_hero_state_base;
extern HeroEase g_hero_joint_eases[];
extern unsigned char g_cheat_big_head_clank,  g_cheat_big_head_ratchet;
extern float g_big_head_scale_l00 __attribute__((sda));
extern float g_hero_float_param_l00 __attribute__((sda));

/* Picks new random head and body turn targets while the hero stands idle, and eases toward them (PAL). */
void UpdateHeroPitchAndYawEasingTargets_pal(void)
{
    float lookAngle;
    int applyBlend, status;
    int kind;

    if (g_cheat_big_head_clank && (int)g_hero_state_base.items[3].moby2)
        g_hero_joint_eases[HERO_JOINT_PACK].scale = g_hero_float_param_l00;
    g_hero_joint_eases[HERO_JOINT_BIG_HEAD].scale = g_big_head_scale_l00;
    if (g_cheat_big_head_ratchet)
        ApproachValue(&g_big_head_scale_l00, 1.57f, 0.05f);
    else
        ApproachValue(&g_big_head_scale_l00, 0.875f, 0.05f);

    if (g_hero_state_base.not_locked_on_frames < 17)
        return;
    if (g_hero_state_base.item_anim_active || (int)g_hero_state_base.aim_target) {
        hero_reset_idle_look();
        hero_set_head_joint_limits(PAL_ACCEL(0.03f), PAL_ACCEL(0.2f));
        hero_set_neck_joint_limits(PAL_ACCEL(0.03f), PAL_ACCEL(0.2f));
        g_hero_state_base.idle_look_timer = math_random_int_range(75, 100);
        g_hero_state_base.fidget_cooldown = math_random_int_range(75, 100);
        return;
    }
    if (g_hero_state_base.edge_ahead && g_hero_state_base.edge_drop_depth > 1.4f &&
        g_hero_state_base.wall_probe_distance > 1.0f) {
        hero_set_head_joint_limits(PAL_ACCEL(0.015f), PAL_ACCEL(0.3f));
        lookAngle = g_hero_state_base.edge_drop_depth * (1.5f * DEG(1)) + DEG(11);
        if (lookAngle > DEG(27))
            lookAngle = DEG(27);
        {
            float ratio = (1.0f - g_hero_state_base.edge_probe_offset) * (35.0f * DEG(1));
            if (ratio < lookAngle)
                lookAngle = ratio;
        }
        g_hero_joint_eases[HERO_JOINT_HEAD].rot_target.f[1] = lookAngle;
        hero_set_neck_joint_limits(PAL_ACCEL(0.008f), PAL_ACCEL(0.3f));
        g_hero_joint_eases[HERO_JOINT_NECK].rot_target.f[1] = g_hero_joint_eases[HERO_JOINT_HEAD].rot_target.f[1] * 0.7f;
        return;
    }

    status = hero_slot_item_id(0);
    applyBlend = 1;
    if (status == ITEM_LANCER || status == ITEM_SEEKER_GUN)
        applyBlend = 0;
    if (g_hero_state_base.state.current)
        return;
    kind = ((unsigned char *)g_hero_state_base.moby)[0x43];
    if ((unsigned char)kind >= 3 && (unsigned char)kind != 58)
        return;
    if ((int)g_hero_state_base.look_target)
        return;
    if ((unsigned)(kind - 1) < 2)
        g_hero_state_base.idle_look_timer = math_random_int_range(33, 58);
    if (fast_dec_word_timer(&g_hero_state_base.idle_look_timer)) {
        g_hero_state_base.idle_look_pitch = -math_random_float_range((-9.0f * DEG(1)),
                                         (25.0f * DEG(1)));
        if (g_hero_state_base.wall_probe_distance < 1.5f)
            g_hero_state_base.idle_look_yaw = math_random_signed_float_range((50.0f * DEG(1)),
                                             (70.0f * DEG(1)));
        else
            g_hero_state_base.idle_look_yaw = math_random_signed_float_range((20.0f * DEG(1)),
                                             (57.0f * DEG(1)));
        {
            float ratio = math_random_float_range(0.0f, 1.0f);
            g_hero_state_base.idle_look_ease_rate = math_lerp_float(0.015f, 0.007f, ratio);
            g_hero_state_base.idle_look_damping = math_lerp_float(0.29f, 0.3f, ratio);
            g_hero_state_base.idle_look_timer = math_random_int_range(75, 167);
            g_hero_state_base.idle_look_timer += FloatToInt(ratio * 67.0f);
        }
    }
    if ((unsigned)(((unsigned char *)g_hero_state_base.moby)[0x43] - 1) < 2) {
        if (g_hero_state_base.idle_look_yaw > (20.0f * DEG(1)))
            g_hero_state_base.idle_look_yaw = (20.0f * DEG(1));
        else if (g_hero_state_base.idle_look_yaw < -(20.0f * DEG(1)))
            g_hero_state_base.idle_look_yaw = -(20.0f * DEG(1));
        if (g_hero_state_base.idle_look_pitch > (15.0f * DEG(1)))
            g_hero_state_base.idle_look_pitch = (15.0f * DEG(1));
        if (g_hero_state_base.idle_look_pitch < 0.0f)
            g_hero_state_base.idle_look_pitch = 0.0f;
    }
    hero_set_head_joint_limits(g_hero_state_base.idle_look_ease_rate, g_hero_state_base.idle_look_damping);
    g_hero_joint_eases[HERO_JOINT_HEAD].rot_target.f[2] = g_hero_state_base.idle_look_yaw;
    g_hero_joint_eases[HERO_JOINT_HEAD].rot_target.f[1] = g_hero_state_base.idle_look_pitch;
    if (applyBlend) {
        hero_set_neck_joint_limits(PAL_ACCEL(0.008f), PAL_ACCEL(0.3f));
        g_hero_joint_eases[HERO_JOINT_NECK].rot_target.f[2] = g_hero_joint_eases[HERO_JOINT_HEAD].rot_target.f[2] * 0.52f;
        g_hero_joint_eases[HERO_JOINT_NECK].rot_target.f[1] = g_hero_joint_eases[HERO_JOINT_HEAD].rot_target.f[1] * 0.55f;
    }
}
