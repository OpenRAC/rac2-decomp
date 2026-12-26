/* Applies state-dependent clamps to hero pose rotation components. */
#include "common.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/camera.h"
extern HeroEase g_hero_joint_eases[];
extern int g_hero_tilt_spot_check_enabled __attribute__((sda));
extern int g_hero_action_blocked_flag;

/* Tilts the hero's head, spine and arms toward where the stick or aim points, with limits that depend on what the hero is doing. */
void UpdateHeroTiltPoseTargets(void)
{
    union { VecQuad q; float f[4]; } vector;
    float limit, x, y, z;
    int flag;

    if (g_hero.magnet_mode && !g_hero.item_anim_held) {
        vector.q = 0;
        vector.f[2] = -1.0f;
        transform_vector(&vector, &vector, g_hero.inv_rot_matrix);
        cam_set_limits_second(0.013f, 0.3f);
        limit = 0.36651918292045593f;
        if (g_hero.state.current == HERO_STATE_MAGNET_ATTACK)
            limit = 0.087266475f;
        else if (g_hero.state.current == HERO_STATE_MAGNET_JUMP || g_hero.state.current == HERO_STATE_CROUCH)
            limit = 0.19198623299598694f;
        if (g_hero.item_hands && limit > 0.12217305600643158f)
            limit = 0.12217305600643158f;
        if ((int)g_hero.ground_moby && limit > 0.15707965195178986f)
            limit = 0.15707965195178986f;
        if (!g_hero.item_near_wall) {
            x = vector.f[0] * 0.6981318f;
            if (x > limit) x = limit;
            else if (x < -limit) x = -limit;
            g_hero_joint_eases[HERO_JOINT_NECK].rot_target.f[1] = x;
            g_hero_joint_eases[HERO_JOINT_HEAD].rot_target.f[1] = -x * 0.5f;
            if (g_hero.item_hands) {
                g_hero_joint_eases[HERO_JOINT_ARM_1].rot_target.f[1] = -x;
                g_hero_joint_eases[HERO_JOINT_ARM_2].rot_target.f[1] = -x;
            }
        }
        y = -vector.f[1] * 0.6981318f;
        if (y > limit) y = limit;
        else if (y < -limit) y = -limit;
        z = -vector.f[0] * 1.2217305898666382f;
        g_hero_joint_eases[HERO_JOINT_NECK].rot_target.f[0] = y;
        g_hero_joint_eases[HERO_JOINT_HEAD].rot_target.f[0] = -y * 0.25f;
        if (z > 0.994837760925293f) z = 0.994837760925293f;
        if (z < -0.12217305600643158f) z = -0.12217305600643158f;
        if (vector.f[2] > 0.85f) {
            if (z < 1.396263599395752f) z = 1.396263599395752f;
        } else if (vector.f[2] > 0.5f) {
            if (z < 1.2217305898666382f) z = 1.2217305898666382f;
        }
        y = vector.f[1] * 1.2217305898666382f;
        g_hero_joint_eases[HERO_JOINT_TAIL_1].rot_target.f[1] = z * 0.57f;
        g_hero_joint_eases[HERO_JOINT_TAIL_2].rot_target.f[1] = z * 0.5f;
        g_hero_joint_eases[HERO_JOINT_TAIL_4].rot_target.f[1] = z * 0.35f;
        g_hero_joint_eases[HERO_JOINT_TAIL_3].rot_target.f[1] = z * 0.5f;
        if (y > 1.2217305898666382f) y = 1.2217305898666382f;
        else if (y < -1.2217305898666382f) y = -1.2217305898666382f;
        g_hero_joint_eases[HERO_JOINT_TAIL_4].rot_target.f[0] = y;
        g_hero_joint_eases[HERO_JOINT_TAIL_1].rot_target.f[0] = y * 0.7f;
        g_hero_joint_eases[HERO_JOINT_TAIL_2].rot_target.f[0] = y * 0.7f;
        g_hero_joint_eases[HERO_JOINT_TAIL_3].rot_target.f[0] = y * 0.7f;
    }
    if (g_hero.gravity_mode == HERO_GRAVITY_OPPOSITE_GROUND_NORMAL || g_hero_tilt_spot_check_enabled) {
        vector.q = 0;
        vector.f[0] = 330.0f;
        vector.f[1] = 245.0f;
        vector.f[2] = 138.0f;
        flag = 0;
        if (fast_vec_dist(g_hero.motion.pos, &vector) < 35.0f)
            flag = 1;
        if (g_hero_action_blocked_flag) flag = 1;
        if (g_hero.item_hands && flag) {
            g_hero_joint_eases[HERO_JOINT_ARM_2].accel = 0.05f;
            g_hero_joint_eases[HERO_JOINT_ARM_2].max_speed = 0.3f;
            g_hero_joint_eases[HERO_JOINT_ARM_2].rot_target.f[1] = -0.22689282894134521f;
            g_hero_joint_eases[HERO_JOINT_ARM_1].rot_target.f[1] = -0.22689282894134521f;
            g_hero_joint_eases[HERO_JOINT_ARM_1].max_speed = 0.3f;
            g_hero_joint_eases[HERO_JOINT_ARM_1].accel = 0.05f;
        }
    }
}
