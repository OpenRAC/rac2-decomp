#include "names.h"
/* UpdateHeroAimAndTransitions_pal, the PAL copy of UpdateHeroAimAndTransitions: the same C, where rename hero_get_camera_params becomes hero_get_camera_params_pal; rename hero_update_camera_block becomes hero_update_camera_block_pal; rename UpdateHeroHeldObject becomes UpdateHeroHeldObject_pal; scale g_hero_aim_min_timer. */
#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/pad.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/camera.h"
#include "game/hero.h"
#include "structs/camera.h"
#include "structs/collision.h"
extern CollisionHit g_collision_hit_l00;
extern CameraSystem g_camera_l00;
extern int g_invert_aim_option, g_spherical_world_l00;
extern int g_hero_aim_min_timer __attribute__((sda));
extern float g_look_sensitivity_a __attribute__((sda)), g_look_sensitivity_b __attribute__((sda));
extern float g_look_rate_scale_a __attribute__((sda)), g_look_rate_scale_b __attribute__((sda));
extern float g_aim_rate_scale_a __attribute__((sda)), g_aim_rate_scale_b __attribute__((sda));
extern float g_aim_correction_scale __attribute__((sda)), g_aim_damping_scale __attribute__((sda));
extern int hero_get_camera_params_pal(float *, float *, float *);
extern void hero_update_camera_block_pal(void), UpdateHeroHeldObject_pal(void);
extern float fast_subtract_rotations(float,float);
/* EE argument banks are independent: target is $f12, output is $a0,
 * followed by the three $f13-$f15 rates/limit arguments. */
extern void math_approach_target_with_braking(float target, float *output, float rate, float acceleration, float limit);
extern f32 ApproachValue(float *,float,float);
extern void mat_build_rotation_from_angles(void *,void *);
/* Update the hero aim direction, collision-sensitive turn rates, and aim transitions. */
void UpdateHeroAimAndTransitions_pal(void)
{
    Hero *hero;
    char *aim;
    float direction[4], local[4];
    float target, probe_rate, probe_limit, rate, limit, yaw, pitch, yaw_scale, pitch_scale, distance;
    float value, pitch_bound;
    int hit;
    Moby *object;
    if (hero_is_action_allowed()) {
        aim = g_hero.view_dir;
        if (FastVecLength(aim) == 0.0f)
            vec_scale_to_length(aim, aim - 0x14E0, 1.0f);
        hero = aim - 0x14E0;
        if (hero->gravity_dir[2] > -0.99f)
            matrix_mul_vec3(aim, aim, aim - 0x14A0);
        yaw = fast_arc_tan(hero->view_dir[0], hero->view_dir[1]);
        pitch = fast_arc_tan(vec_length_xy(aim), hero->view_dir[2]);
        if (hero_get_camera_params_pal(&target, &probe_rate, &probe_limit)) {
            math_approach_target_with_braking(-pitch, (float *)(aim + 0x10), probe_rate, probe_rate, probe_limit);
            value = fast_subtract_rotations(target, yaw);
            math_approach_target_with_braking(value, (float *)(aim + 0x14), probe_rate, probe_rate, probe_limit);
        } else {
            distance = 0.0f;
            vec_scale_to_length(direction, g_camera_l00.matrix[0], 30.0f);
            hit = 0;
            FastVecAdd(direction, direction, g_camera_l00.pos);
            if (CollLine((char *)g_camera_l00.pos, direction, 1, ((int)hero->moby), 0)) {
                char *probe_object = g_collision_hit_l00.moby;
                if (probe_object && *(short *)(*(char **)(probe_object + 0x24) + 0x46) == 5) {
                    distance = fast_vec_dist((char *)g_camera_l00.pos, g_collision_hit_l00.point.f);
                    hit = 1;
                }
            }
            yaw_scale = math_fabs(g_pad_state.analog[1]) < 1.0f ? 0.3f : 1.0f;
            pitch_scale = math_fabs(g_pad_state.analog[0]) < 1.0f ? 0.3f : 1.0f;
            if (hit) {
                if (yaw_scale > 0.6f) yaw_scale = 0.6f;
                if (pitch_scale > 0.6f) pitch_scale = 0.6f;
            }
            limit = -g_pad_state.analog[0] * PAL_SPEED(DEG_PER_SEC(1)) * g_look_sensitivity_a * pitch_scale;
            rate = g_pad_state.analog[1] * PAL_SPEED(DEG_PER_SEC(1)) * g_look_sensitivity_b * yaw_scale;
            if (g_invert_aim_option) rate = -rate;
            if (hit) {
                float cap = g_look_sensitivity_b * PAL_SPEED(DEG_PER_SEC(1));
                cam_set_view_space_height(local, g_hero.motion.resolved_velocity, 0.0f);
                if (math_fabs(g_pad_state.analog[0]) < 1.0f) {
                    float correction = FastVecDot(local, g_camera_l00.matrix[1]);
                    correction = -(correction / distance) * g_aim_correction_scale;
                    if (correction > cap) correction = cap;
                    else if (correction < -cap) correction = -cap;
                    if (g_pad_state.analog[0] == 0.0f) limit = correction;
                    else { limit -= correction; limit *= g_aim_damping_scale; limit += correction; }
                }
                if (math_fabs(g_pad_state.analog[1]) < 1.0f) {
                    float correction = FastVecDot(local, g_camera_l00.matrix[2]);
                    correction = (correction / distance) * g_aim_correction_scale;
                    if (correction > cap) correction = cap;
                    else if (correction < -cap) correction = -cap;
                    if (g_pad_state.analog[1] == 0.0f) rate = correction;
                    else { rate -= correction; rate *= g_aim_damping_scale; rate += correction; }
                }
            }
            value = math_fabs(g_hero.view_pitch_rate);
            if (math_fabs(rate) < value || g_hero.view_pitch_rate * rate < 0.0f)
                ApproachValue(&g_hero.view_pitch_rate, rate, g_aim_rate_scale_b * PAL_ACCEL(DEG_PER_SEC_SQ(1)));
            else
                ApproachValue(&g_hero.view_pitch_rate, rate, g_look_rate_scale_b * (yaw_scale * PAL_ACCEL(DEG_PER_SEC_SQ(1))));
            value = math_fabs(g_hero.view_yaw_rate);
            if (math_fabs(limit) < value || g_hero.view_yaw_rate * limit < 0.0f)
                ApproachValue(&g_hero.view_yaw_rate, limit, g_aim_rate_scale_a * PAL_ACCEL(DEG_PER_SEC_SQ(1)));
            else
                ApproachValue(&g_hero.view_yaw_rate, limit, g_look_rate_scale_a * (pitch_scale * PAL_ACCEL(DEG_PER_SEC_SQ(1))));
        }
        yaw = FastAddRotations(yaw, g_hero.view_yaw_rate);
        pitch = FastAddRotations(pitch, g_hero.view_pitch_rate);
        if (!g_spherical_world_l00) yaw = FastAddRotations(yaw, g_hero.motion.platform_carry[3]);
        pitch_bound = DEG(85);
        if (pitch > pitch_bound) { pitch = pitch_bound; g_hero.view_pitch_rate = 0; }
        else if (pitch < -pitch_bound) { g_hero.view_pitch_rate = 0; pitch = -pitch_bound; }
        aim = g_hero.view_dir;
        vec_build_spherical_offset(aim, 1.0f, yaw, pitch);
        hero = aim - 0x14E0;
        if (g_hero.gravity_dir[2] > -0.99f) matrix_mul_vec3(aim, aim, hero);
        hero_update_camera_block_pal();
        if (!hero_get_camera_params_pal(0, 0, 0)) {
            CameraSystem *camera = (CameraSystem *)&g_camera_l00;
            hero->locked_on = 2;
            hero->motion.move_yaw = camera->rot[2];
            camera = (CameraSystem *)camera->matrix[0];
            qcopy(aim - 0x1350, camera);
            hero->motion.yaw_rate = hero->saved_yaw_rate;
            hero_steer_heading(0, PAL_ACCEL(0.037f), PAL_ACCEL(0.25f), PAL_SPEED(DEG_PER_SEC(700)));
        }
    }
    if (hero_is_action_allowed() || ((g_hero.state.current == HERO_STATE_LOOK || g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON) && g_hero.state_timer >= PAL_FRAMES(g_hero_aim_min_timer))) {
        if (!g_hero.item_mode) {
            object = g_hero.items[0].moby;
            if (object && object->oclass != MOBY_CLASS_WRENCH) {
                FastVecSub(g_hero.view_offset, object->position, g_hero.motion.pos);
                matrix_mul_vec3(g_hero.view_offset, g_hero.view_offset, g_hero.inv_rot_matrix);
                mat_build_rotation_from_angles(g_hero.view_start_quat, object->rot);
            }
            g_hero.item_mode = 1;
            g_hero.item_mode_blend = 0;
            g_hero.item_mode_blend_vel = 0;
            g_hero.held_offset_goal = 0;
        }
    } else if (g_hero.state.current != HERO_STATE_LOOK && g_hero.state.current != HERO_STATE_LOOK_WITH_WEAPON) {
        Moby *old_object;
        if (!g_hero.item_mode) return;
        UpdateHeroHeldObject_pal();
        old_object = g_hero.items[0].moby;
        if (old_object && old_object->oclass != MOBY_CLASS_WRENCH) {
            FastVecSub(g_hero.view_offset, old_object->position, g_hero.motion.pos);
            matrix_mul_vec3(g_hero.view_offset, g_hero.view_offset, g_hero.inv_rot_matrix);
            g_hero.item_mode_blend_vel = 0;
            g_hero.item_mode_blend = 1.0f;
        }
        g_hero.item_mode = 0;
    }
    if (g_hero.item_mode) UpdateHeroHeldObject_pal();
}
