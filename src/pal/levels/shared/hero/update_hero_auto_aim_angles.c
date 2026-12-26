#include "common.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/camera.h"
#include "game/math.h"
#include "game/moby.h"

extern void hero_apply_mode_transform_reversed(int, int, float);

#include "structs/hero.h"
#include "structs/moby_blocks.h"
typedef struct {
    char pad[0x114];
    float pitch114;
    char gap[0x1c8 - 0x118];
    float yaw1c8;
    char gap2[0x274 - 0x1cc];
    float pitch274, yaw278;
} CameraAngles;
extern int g_hero_tick_counter;
extern char *g_target_l00_list[];
extern CameraAngles g_hero_item_attach_records;
extern void hero_build_relative_point(float, float, float, void *, int);

/* Select an unobstructed target and update the clamped pitch/yaw aim angles. */
void UpdateHeroAutoAimAngles_pal(void)
{
    float a[4], b[4];
    int special = 0;
    int mode;
    TargetInfo *info;
    char *best;
    Moby *obj;
    int i;
    float distance, angle, score, priority, bestScore, bestPriority;
    float yaw, pitch;

    if (g_hero.aim_target)
        special = (int)g_hero.lock_target == 0;
    mode = g_hero.state.control_mode;
    if (mode != 1 && mode != 4 && mode != 2 && mode != 7 && mode != 0) {
        g_hero.aim_target = 0;
        g_hero.look_target = 0;
        return;
    }
    if (!special) {
        if ((unsigned char)(((char *)g_hero.moby))[0x43] == 81)
            return;
        if (g_hero_tick_counter % 7 == 0) {
            bestScore = 100000000.0f;
            bestPriority = 0.0f;
            obj = g_target_l00_list[0];
            best = 0;
            for (i = 0; obj != 0; obj = g_target_l00_list[++i]) {
                info = moby_get_target_info(obj);
                if (!info)
                    continue;
                distance = vec_distance_xy((g_hero.motion.pos), obj->position);
                if ((unsigned char)info->look_range < distance)
                    continue;
                angle = fast_arc_tan(obj->position[0] - g_hero.motion.pos[0],
                                     obj->position[1] - g_hero.motion.pos[1]);
                angle = FastDiffRots(angle, g_hero.motion.rot[2]);
                if (angle > 1.9198623895645142f)
                    continue;
                pitch = vec_distance_xy(obj->position, (g_hero.motion.pos));
                pitch = fast_arc_tan(pitch, g_hero.motion.pos[2] - obj->position[2]);
                pitch = math_fabs(pitch);
                if (pitch > 1.047197699546814f)
                    continue;
                score = angle * distance + distance;
                if (obj == g_hero.look_target) {
                    score -= 1.5f;
                    if (score < 0.0f)
                        score = 0.0f;
                }
                priority = (unsigned char)info->unk_29;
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
        if (yaw > 1.0297443866729736f)
            yaw = 1.0297443866729736f;
        else if (yaw < -1.0297443866729736f)
            yaw = -1.0297443866729736f;
        if (pitch > 0.6108652949333191f)
            pitch = 0.6108652949333191f;
        if (pitch < -0.4363323450088501f)
            pitch = -0.4363323450088501f;
        if (g_hero.invulnerable_frames >= 23) {
            if (yaw > 0.2967059910297394f)
                yaw = 0.2967059910297394f;
            else if (yaw < -0.2967059910297394f)
                yaw = -0.2967059910297394f;
            pitch = 0;
        }
        if (special) {
            cam_set_limits_third(0.053280003f, 0.43200004f);
            g_hero_item_attach_records.yaw1c8 = yaw;
            cam_set_limits_second(0.053280003f, 0.43200004f);
            g_hero_item_attach_records.pitch114 = pitch;
        } else {
            cam_set_limits_fourth(0.030240001f, 0.38880002f);
            g_hero_item_attach_records.pitch274 = pitch;
            g_hero_item_attach_records.yaw278 = yaw * 0.7f;
            cam_set_limits_third(0.02016f, 0.43200004f);
            g_hero_item_attach_records.yaw1c8 = g_hero_item_attach_records.yaw278 * 0.55f;
        }
    }
    g_hero.aim_target = 0;
}
