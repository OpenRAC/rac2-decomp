#include "common.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/camera.h"
#include "game/math.h"
#include "game/hero.h"

typedef union { u8 b[0x2600]; s8 c[0x2600]; s16 h[0x1300]; u16 uh[0x1300]; s32 i[0x980]; u32 u[0x980]; f32 f[0x980]; void *ptr[0x980]; s64 d[0x4C0]; VecQuad q[0x260]; } HeroView;
extern HeroEase g_hero_joint_eases[];

/* hero_apply_mode_pose_offsets_pal, the PAL copy of hero_apply_mode_pose_offsets: the same C, where 40 becomes 33, 10.526316f becomes
   8.771929f (x5/6), and the pose constants 0.27f, 0.037f, 0.025f, 0.055f, 0.3f and 0.07f are scaled by 36/25. */
/* HeroView pose tweaks by movement mode: per-mode joint offsets written to the level pose table, clamped (modes 2, 8, 0x82, and the 2/4 substates). */
void hero_apply_mode_pose_offsets_pal(void)
{
    float x, nx, s, a, ang, mag, yaw, x8, x82, xs;
    int mode;
    int left, right;

    if (g_hero.locked_on != 0 && g_hero.stick_magnitude > 0.15f && g_hero.state.current != HERO_STATE_HIGH_JUMP
        && g_hero.lock_no_strafe == 0) {
        g_hero_joint_eases[HERO_JOINT_BASE].max_speed = 0.38880002f;
        g_hero_joint_eases[HERO_JOINT_BASE].accel = 0.053280003f;
        g_hero_joint_eases[HERO_JOINT_NECK].accel = 0.036000002f;
        g_hero_joint_eases[HERO_JOINT_NECK].max_speed = 0.38880002f;
        if (g_hero.gravity_mode != HERO_GRAVITY_WORLD_DOWN) {
            yaw = hero_get_direction_angle_delta(((HeroView *)&g_hero)->b + 0x1440, 0);
        } else {
            yaw = fast_subtract_rotations(g_hero.lock_yaw, g_hero.motion.rot[2]);
        }
        g_hero_joint_eases[HERO_JOINT_BASE].rot_target.f[2] = yaw;
        g_hero_joint_eases[HERO_JOINT_NECK].rot_target.f[2] = -yaw;
        return;
    }
    mode = g_hero.state.current;
    if (mode == HERO_STATE_RUN) {
        cam_set_limits_first(0.04f, 0.2f);
        cam_set_limits_second(0.04f, 0.2f);
        cam_set_limits_third(0.04f, 0.2f);
        cam_set_limits_fourth(0.02f, 0.2f);
        if (g_hero.state.step == 1) {
            x = g_hero.motion.yaw_rate * 17.0f;
            if (x > 1.4f) x = 1.4f;
            else if (x < -1.4f) x = -1.4f;
            if (math_fabs(g_hero.motion.yaw_error) * 3.0f < x) x = math_fabs(g_hero.motion.yaw_error) * 3.0f;
            else if (x < -math_fabs(g_hero.motion.yaw_error) * 3.0f) x = -math_fabs(g_hero.motion.yaw_error) * 3.0f;
            if (g_hero.run_quick_turn != 0) {
                if (x > 1.1f) x = 1.1f;
                else if (x < -1.1f) x = -1.1f;
                cam_set_limits_second(0.0792f, 0.43200004f);
                cam_set_limits_fourth(0.10080001f, 0.43200004f);
                if (math_fabs(g_hero.motion.yaw_error) < x) x = math_fabs(g_hero.motion.yaw_error);
                else if (x < -math_fabs(g_hero.motion.yaw_error)) x = -math_fabs(g_hero.motion.yaw_error);
            }
            nx = -x;
            g_hero_joint_eases[HERO_JOINT_BASE].rot_target.f[0] = nx * 0.11f;
            if (g_hero.run_quick_turn != 0) g_hero_joint_eases[HERO_JOINT_BASE].rot_target.f[0] = g_hero_joint_eases[HERO_JOINT_BASE].rot_target.f[0] * 0.25f;
            s = g_hero.motion.flat_speed * 8.771929f;
            if (s > 1.0f) s = 1.0f;
            if (s < 0.0f) s = 0.0f;
            g_hero_joint_eases[HERO_JOINT_BASE].rot_target.f[0] = g_hero_joint_eases[HERO_JOINT_BASE].rot_target.f[0] * s;
            g_hero_joint_eases[HERO_JOINT_NECK].rot_target.f[2] = x * 0.31f;
            if (g_hero.run_quick_turn != 0) g_hero_joint_eases[HERO_JOINT_NECK].rot_target.f[2] = 0.0f;
            g_hero_joint_eases[HERO_JOINT_HEAD_BASE].rot_target.f[0] = x * -0.15f;
            g_hero_joint_eases[HERO_JOINT_HEAD].rot_target.f[2] = x * 0.7f;
            g_hero_joint_eases[HERO_JOINT_HEAD].rot_target.f[1] = math_fabs(x) * -0.15f;
            g_hero_joint_eases[HERO_JOINT_HEAD].rot_target.f[0] = math_fabs(x) * 0.16f;
            g_hero_joint_eases[HERO_JOINT_TAIL_1].rot_target.f[2] = nx * 0.35f;
            g_hero_joint_eases[HERO_JOINT_TAIL_4].rot_target.f[2] = g_hero_joint_eases[HERO_JOINT_TAIL_3].rot_target.f[2] = g_hero_joint_eases[HERO_JOINT_TAIL_2].rot_target.f[2] = nx * 0.3f;
            g_hero_joint_eases[HERO_JOINT_TAIL_1].rot_target.f[1] = math_fabs(x) * 0.35f;
            g_hero_joint_eases[HERO_JOINT_TAIL_2].rot_target.f[1] = math_fabs(x) * 0.2f;
        } else {
            float v = g_hero.motion.yaw_error;
            float y, ny, d, e;
            if (g_hero.stick_magnitude < 0.8f && g_hero.state_timer < 33) {
                ApproachValue(&v, 0.0f, (float)(33 - g_hero.state_timer) * 0.087266475f);
            }
            y = v * 0.5f;
            if (y > 0.8f) y = 0.8f;
            else if (y < -0.8f) y = -0.8f;
            y = y * math_fabs(y) * 1.25f;
            g_hero_joint_eases[HERO_JOINT_NECK].rot_target.f[2] = y;
            g_hero_joint_eases[HERO_JOINT_HEAD].rot_target.f[2] = y;
            d = math_fabs(y);
            ny = -y;
            g_hero_joint_eases[HERO_JOINT_HEAD].rot_target.f[1] = d * 0.25f;
            g_hero_joint_eases[HERO_JOINT_TAIL_1].rot_target.f[2] = ny * 0.35f;
            g_hero_joint_eases[HERO_JOINT_TAIL_4].rot_target.f[2] = g_hero_joint_eases[HERO_JOINT_TAIL_3].rot_target.f[2] = g_hero_joint_eases[HERO_JOINT_TAIL_2].rot_target.f[2] = ny * 0.3f;
        }
    } else if (mode == HERO_STATE_PACK_GLIDE) {
        cam_set_limits_first(0.008f, 0.08f);
        cam_set_limits_second(0.015f, 0.08f);
        cam_set_limits_third(0.015f, 0.08f);
        cam_set_limits_fourth(0.008f, 0.1f);
        x8 = g_hero.motion.yaw_error * 1.6f;
        if (x8 > 1.25f) x8 = 1.25f;
        else if (x8 < -1.25f) x8 = -1.25f;
        g_hero_joint_eases[HERO_JOINT_BASE].rot_target.f[0] = -x8 * 0.52f;
        if (g_hero_joint_eases[HERO_JOINT_BASE].rot_target.f[0] > 0.28f) g_hero_joint_eases[HERO_JOINT_BASE].rot_target.f[0] = 0.28f;
        else if (g_hero_joint_eases[HERO_JOINT_BASE].rot_target.f[0] < -0.28f) g_hero_joint_eases[HERO_JOINT_BASE].rot_target.f[0] = -0.28f;
        g_hero_joint_eases[HERO_JOINT_HEAD].rot_target.f[2] = x8 * 1.2f;
        g_hero_joint_eases[HERO_JOINT_NECK].rot_target.f[2] = x8 * 0.58f;
        g_hero_joint_eases[HERO_JOINT_HEAD_BASE].rot_target.f[0] = x8 * -0.28f;
        if (g_hero_joint_eases[HERO_JOINT_HEAD].rot_target.f[2] > 0.6f) g_hero_joint_eases[HERO_JOINT_HEAD].rot_target.f[2] = 0.6f;
        else if (g_hero_joint_eases[HERO_JOINT_HEAD].rot_target.f[2] < -0.6f) g_hero_joint_eases[HERO_JOINT_HEAD].rot_target.f[2] = -0.6f;
        g_hero_joint_eases[HERO_JOINT_HEAD].rot_target.f[1] = math_fabs(x8) * 0.2f;
        if (g_hero_joint_eases[HERO_JOINT_HEAD].rot_target.f[1] > 0.2f) g_hero_joint_eases[HERO_JOINT_HEAD].rot_target.f[1] = 0.2f;
        else if (g_hero_joint_eases[HERO_JOINT_HEAD].rot_target.f[1] < -0.2f) g_hero_joint_eases[HERO_JOINT_HEAD].rot_target.f[1] = -0.2f;
        g_hero_joint_eases[HERO_JOINT_HEAD].rot_target.f[0] = math_fabs(x8) * 0.16f;
        g_hero_joint_eases[HERO_JOINT_TAIL_1].rot_target.f[2] = -x8 * 0.35f;
        g_hero_joint_eases[HERO_JOINT_TAIL_4].rot_target.f[2] = g_hero_joint_eases[HERO_JOINT_TAIL_3].rot_target.f[2] = g_hero_joint_eases[HERO_JOINT_TAIL_2].rot_target.f[2] = -x8 * 0.3f;
    } else if (mode == HERO_STATE_LEVITATOR) {
        cam_set_limits_first(0.017f, 0.33f);
        cam_set_limits_second(0.015f, 0.25f);
        cam_set_limits_third(0.015f, 0.25f);
        cam_set_limits_fourth(0.008f, 0.25f);
        x82 = g_hero.motion.yaw_error * 0.7f;
        if (x82 > 1.2f) x82 = 1.2f;
        else if (x82 < -1.2f) x82 = -1.2f;
        g_hero_joint_eases[HERO_JOINT_BASE].rot_target.f[0] = -x82 * 0.52f;
        if (g_hero_joint_eases[HERO_JOINT_BASE].rot_target.f[0] > 0.28f) g_hero_joint_eases[HERO_JOINT_BASE].rot_target.f[0] = 0.28f;
        else if (g_hero_joint_eases[HERO_JOINT_BASE].rot_target.f[0] < -0.28f) g_hero_joint_eases[HERO_JOINT_BASE].rot_target.f[0] = -0.28f;
        g_hero_joint_eases[HERO_JOINT_HEAD].rot_target.f[2] = x82 * 1.2f;
        g_hero_joint_eases[HERO_JOINT_NECK].rot_target.f[2] = x82 * 0.58f;
        g_hero_joint_eases[HERO_JOINT_HEAD_BASE].rot_target.f[0] = x82 * -0.28f;
        if (g_hero_joint_eases[HERO_JOINT_HEAD].rot_target.f[2] > 0.6f) g_hero_joint_eases[HERO_JOINT_HEAD].rot_target.f[2] = 0.6f;
        else if (g_hero_joint_eases[HERO_JOINT_HEAD].rot_target.f[2] < -0.6f) g_hero_joint_eases[HERO_JOINT_HEAD].rot_target.f[2] = -0.6f;
        g_hero_joint_eases[HERO_JOINT_HEAD].rot_target.f[0] = math_fabs(x82) * 0.16f;
        g_hero_joint_eases[HERO_JOINT_BASE].rot_target.f[1] = FastAddRotations(g_hero_joint_eases[HERO_JOINT_BASE].rot_target.f[1], -0.122173056f);
        if (g_hero.stick_magnitude > 0.1f) {
            ang = fast_subtract_rotations(g_hero.motion.move_yaw, g_hero.motion.rot[2]);
            mag = g_hero.stick_magnitude * 0.6108653f;
            g_hero_joint_eases[HERO_JOINT_BASE].rot_target.f[0] = -FastSin(ang) * mag;
            g_hero_joint_eases[HERO_JOINT_BASE].rot_target.f[1] = FastAddRotations(g_hero_joint_eases[HERO_JOINT_BASE].rot_target.f[1], FastCos(ang) * mag);
            if (g_hero_joint_eases[HERO_JOINT_BASE].rot_target.f[0] > 0.47123894f) g_hero_joint_eases[HERO_JOINT_BASE].rot_target.f[0] = 0.47123894f;
            else if (g_hero_joint_eases[HERO_JOINT_BASE].rot_target.f[0] < -0.47123894f) g_hero_joint_eases[HERO_JOINT_BASE].rot_target.f[0] = -0.47123894f;
            if (g_hero_joint_eases[HERO_JOINT_BASE].rot_target.f[1] > 0.47123894f) g_hero_joint_eases[HERO_JOINT_BASE].rot_target.f[1] = 0.47123894f;
            else if (g_hero_joint_eases[HERO_JOINT_BASE].rot_target.f[1] < -0.47123894f) g_hero_joint_eases[HERO_JOINT_BASE].rot_target.f[1] = -0.47123894f;
        }
        g_hero_joint_eases[HERO_JOINT_ARM_2].accel = g_hero_joint_eases[HERO_JOINT_ARM_1].accel = 0.025f;
        g_hero_joint_eases[HERO_JOINT_ARM_2].max_speed = g_hero_joint_eases[HERO_JOINT_ARM_1].max_speed = 0.37f;
        left = 1;
        right = 1;
        if (g_hero.item_hands == 1) {
            right = 0;
        } else if (g_hero.item_hands == 2) {
            left = 0;
            right = 0;
        }
        a = FastAddRotations(g_hero.motion.displacement[2] * 5.0f, 0.296706f);
        if (left) {
            g_hero_joint_eases[HERO_JOINT_ARM_1].rot_target.f[2] = -0.3490659f;
            g_hero_joint_eases[HERO_JOINT_ARM_1].rot_target.f[0] = -a;
            if (g_hero_joint_eases[HERO_JOINT_ARM_1].rot_target.f[0] > 0.6108653f) g_hero_joint_eases[HERO_JOINT_ARM_1].rot_target.f[0] = 0.6108653f;
            else if (g_hero_joint_eases[HERO_JOINT_ARM_1].rot_target.f[0] < -0.6108653f) g_hero_joint_eases[HERO_JOINT_ARM_1].rot_target.f[0] = -0.6108653f;
        }
        if (right) {
            g_hero_joint_eases[HERO_JOINT_ARM_2].rot_target.f[0] = a;
            g_hero_joint_eases[HERO_JOINT_ARM_2].rot_target.f[2] = 0.3490659f;
            if (g_hero_joint_eases[HERO_JOINT_ARM_2].rot_target.f[0] > 0.6108653f) g_hero_joint_eases[HERO_JOINT_ARM_2].rot_target.f[0] = 0.6108653f;
            else if (g_hero_joint_eases[HERO_JOINT_ARM_2].rot_target.f[0] < -0.6108653f) g_hero_joint_eases[HERO_JOINT_ARM_2].rot_target.f[0] = -0.6108653f;
        }
        g_hero_joint_eases[HERO_JOINT_HEAD].rot_target.f[1] = -g_hero.motion.displacement[2] * 7.7f;
        if (g_hero_joint_eases[HERO_JOINT_HEAD].rot_target.f[1] > 0.64577186f) g_hero_joint_eases[HERO_JOINT_HEAD].rot_target.f[1] = 0.64577186f;
        else if (g_hero_joint_eases[HERO_JOINT_HEAD].rot_target.f[1] < -0.64577186f) g_hero_joint_eases[HERO_JOINT_HEAD].rot_target.f[1] = -0.64577186f;
        g_hero_joint_eases[HERO_JOINT_TAIL_1].rot_target.f[2] = -x82 * 0.35f;
        g_hero_joint_eases[HERO_JOINT_TAIL_4].rot_target.f[2] = g_hero_joint_eases[HERO_JOINT_TAIL_3].rot_target.f[2] = g_hero_joint_eases[HERO_JOINT_TAIL_2].rot_target.f[2] = -x82 * 0.3f;
    } else if (g_hero.state.control_mode == HERO_MODE_FALL || g_hero.state.control_mode == HERO_MODE_JUMP) {
        cam_set_limits_first(0.04f, 0.2f);
        cam_set_limits_second(0.04f, 0.2f);
        cam_set_limits_third(0.04f, 0.2f);
        cam_set_limits_fourth(0.02f, 0.2f);
        xs = g_hero.motion.yaw_error;
        if (xs > 1.4f) xs = 1.4f;
        else if (xs < -1.4f) xs = -1.4f;
        g_hero_joint_eases[HERO_JOINT_NECK].rot_target.f[2] = xs * 0.29f;
        g_hero_joint_eases[HERO_JOINT_HEAD_BASE].rot_target.f[0] = xs * -0.27f;
        g_hero_joint_eases[HERO_JOINT_HEAD].rot_target.f[2] = xs * 0.87f;
        g_hero_joint_eases[HERO_JOINT_TAIL_1].rot_target.f[2] = -xs * 0.35f;
        g_hero_joint_eases[HERO_JOINT_TAIL_4].rot_target.f[2] = g_hero_joint_eases[HERO_JOINT_TAIL_3].rot_target.f[2] = g_hero_joint_eases[HERO_JOINT_TAIL_2].rot_target.f[2] = -xs * 0.3f;
    }
}

/* Updates hero motion response pose terms for modes 64, 75 and substates 2/4. */
void UpdateHeroMotionResponseParameters_pal(void)
{
    float negative, weight;
    if (g_hero.state.current == HERO_STATE_CLANK_RUN) {
        float turn, scaled;
        turn = g_hero.motion.yaw_rate * 9.0f;
        if (turn > 0.7f) turn = 0.7f;
        else if (turn < -0.7f) turn = -0.7f;
        turn = turn * math_fabs(turn) * 1.25f;
        weight = g_hero.motion.flat_speed * 16.666666f;
        negative = -turn;
        scaled = negative * 0.2f;
        g_hero_joint_eases[CLANK_JOINT_BASE].rot_target.f[0] = scaled;
        if (weight > 1.0f) weight = 1.0f;
        if (weight < 0.0f) weight = 0.0f;
        g_hero_joint_eases[CLANK_JOINT_NECK].rot_target.f[2] = turn;
        g_hero_joint_eases[CLANK_JOINT_BASE].rot_target.f[0] = scaled * weight;
        g_hero_joint_eases[CLANK_JOINT_NECK].rot_target.f[0] = negative * 0.35f;
        g_hero_joint_eases[CLANK_JOINT_HEAD].rot_target.f[2] = turn * 1.35f;
        g_hero_joint_eases[CLANK_JOINT_HEAD].rot_target.f[1] = math_fabs(turn) * 0.25f;
    } else if (g_hero.state.current == HERO_STATE_CLANK_GLIDE) {
        float turn, a, b, d, c;
        turn = g_hero.motion.yaw_error * 1.6f;
        if (turn > 1.25f) turn = 1.25f;
        else if (turn < -1.25f) turn = -1.25f;
        a = -turn * 0.52f;
        g_hero_joint_eases[CLANK_JOINT_BASE].rot_target.f[0] = a;
        if (a > 0.28f) g_hero_joint_eases[CLANK_JOINT_BASE].rot_target.f[0] = 0.28f;
        else if (a < -0.28f) g_hero_joint_eases[CLANK_JOINT_BASE].rot_target.f[0] = -0.28f;
        b = turn * 1.7f;
        g_hero_joint_eases[CLANK_JOINT_HEAD].rot_target.f[2] = b;
        g_hero_joint_eases[CLANK_JOINT_NECK].rot_target.f[2] = turn * 0.58f;
        if (b > 0.7f) g_hero_joint_eases[CLANK_JOINT_HEAD].rot_target.f[2] = 0.7f;
        else if (b < -0.7f) g_hero_joint_eases[CLANK_JOINT_HEAD].rot_target.f[2] = -0.7f;
        d = math_fabs(turn) * 0.2f;
        g_hero_joint_eases[CLANK_JOINT_HEAD].rot_target.f[1] = d;
        c = 0.2f;
        if (c < d) goto store_clamp;
        c = -0.2f;
        if (d < c) {
        store_clamp:
            g_hero_joint_eases[CLANK_JOINT_HEAD].rot_target.f[1] = c;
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
