#include "common.h"
#include "pal_units.h"
#include "enums/hero_state.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/camera.h"
#include "game/math.h"
#include "game/moby.h"

extern void hero_apply_mode_transform_reversed(int, int, float);

#include "structs/hero.h"
#include "structs/moby_blocks.h"
extern int g_level_frame_count_alt;
extern Moby *g_target_list_l00[];
extern HeroEase g_hero_joint_eases[];
extern void hero_build_relative_point(float, float, float, void *, int);

/* Select an unobstructed target and update the clamped pitch/yaw aim angles. */
void UpdateHeroAutoAimAngles_pal(void)
{
    float a[4], b[4];
    int special = 0;
    int mode;
    TargetInfo *info;
    Moby *best;
    Moby *obj;
    int i;
    float distance, angle, score, priority, bestScore, bestPriority;
    float yaw, pitch;

    if (g_hero.aim_target)
        special = g_hero.lock_target == 0;
    mode = g_hero.state.control_mode;
    if (mode != HERO_MODE_RUN && mode != HERO_MODE_JUMP && mode != HERO_MODE_FALL && mode != HERO_MODE_HURT && mode != HERO_MODE_IDLE) {
        g_hero.aim_target = 0;
        g_hero.look_target = 0;
        return;
    }
    if (!special) {
        if ((unsigned char)(((char *)g_hero.moby))[0x43] == 81)
            return;
        if (g_level_frame_count_alt % 7 == 0) {
            bestScore = 100000000.0f;
            bestPriority = 0.0f;
            obj = g_target_list_l00[0];
            best = 0;
            for (i = 0; obj != 0; obj = g_target_list_l00[++i]) {
                info = moby_get_target_info(obj);
                if (!info)
                    continue;
                distance = vec_distance_xy(g_hero.motion.pos, obj->position);
                if ((unsigned char)info->look_range < distance)
                    continue;
                angle = fast_arc_tan(obj->position[0] - g_hero.motion.pos[0],
                                     obj->position[1] - g_hero.motion.pos[1]);
                angle = FastDiffRots(angle, g_hero.motion.rot[2]);
                if (angle > DEG(110))
                    continue;
                pitch = vec_distance_xy(obj->position, g_hero.motion.pos);
                pitch = fast_arc_tan(pitch, g_hero.motion.pos[2] - obj->position[2]);
                pitch = math_fabs(pitch);
                if (pitch > DEG(60))
                    continue;
                score = angle * distance + distance;
                if (obj == g_hero.look_target) {
                    score -= 1.5f;
                    if (score < 0.0f)
                        score = 0.0f;
                }
                priority = (unsigned char)info->look_priority;
                if (priority > bestPriority || score < bestScore) {
                    if (bestPriority < priority)
                        bestPriority = priority;
                    bestScore = score;
                    best = obj;
                }
            }
            g_hero.look_target = best;
        }
        if (g_hero.look_target) {
            hero_build_relative_point(0, 0, 1.2f, a, 1);
            qcopy(b, g_hero.look_target->position);
            hero_apply_mode_transform_reversed(b, b, 0.5f);
            if (CollLine(a, b, 2, 0, 0))
                g_hero.look_target = 0;
        }
    }
    if (g_hero.look_target || special) {
        TargetInfo *targetInfo;
        Moby *target;

        target = g_hero.look_target;
        if (special)
            target = g_hero.aim_target;
        qcopy(a, target->position);
        targetInfo = moby_get_target_info(target);
        if (targetInfo) {
            if (special)
                a[2] += targetInfo->aim_height;
            else
                a[2] += (unsigned char)targetInfo->look_height * 0.125f;
        }
        if (special)
            hero_build_relative_point(0.5f, 0, 0.55f, b, 1);
        else
            hero_build_relative_point(0.3f, 0, 0.85f, b, 1);
        yaw = fast_arc_tan(a[0] - b[0], a[1] - b[1]);
        yaw = fast_subtract_rotations(yaw, g_hero.motion.rot[2]);
        pitch = vec_distance_xy(a, b);
        pitch = fast_arc_tan(pitch, b[2] - a[2]);
        if (yaw > DEG(59))
            yaw = DEG(59);
        else if (yaw < -DEG(59))
            yaw = -DEG(59);
        if (pitch > DEG(35))
            pitch = DEG(35);
        if (pitch < -DEG(25))
            pitch = -DEG(25);
        if (g_hero.invulnerable_frames >= 23) {
            if (yaw > DEG(17))
                yaw = DEG(17);
            else if (yaw < -DEG(17))
                yaw = -DEG(17);
            pitch = 0;
        }
        if (special) {
            hero_set_head_base_joint_limits(PAL_ACCEL(0.037f), PAL_ACCEL(0.3f));
            g_hero_joint_eases[HERO_JOINT_HEAD_BASE].rot_target.f[2] = yaw;
            hero_set_neck_joint_limits(PAL_ACCEL(0.037f), PAL_ACCEL(0.3f));
            g_hero_joint_eases[HERO_JOINT_NECK].rot_target.f[1] = pitch;
        } else {
            hero_set_head_joint_limits(PAL_ACCEL(0.021f), PAL_ACCEL(0.27f));
            g_hero_joint_eases[HERO_JOINT_HEAD].rot_target.f[1] = pitch;
            g_hero_joint_eases[HERO_JOINT_HEAD].rot_target.f[2] = yaw * 0.7f;
            hero_set_head_base_joint_limits(PAL_ACCEL(0.014f), PAL_ACCEL(0.3f));
            g_hero_joint_eases[HERO_JOINT_HEAD_BASE].rot_target.f[2] = g_hero_joint_eases[HERO_JOINT_HEAD].rot_target.f[2] * 0.55f;
        }
    }
    g_hero.aim_target = 0;
}
