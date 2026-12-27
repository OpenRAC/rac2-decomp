/* UpdateHeroHeldObject_pal, the PAL copy of UpdateHeroHeldObject: the same C. */
#include "common.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "moby_classes.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/moby.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/hero.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/moby.h"

extern char g_camera_basis_vectors_l00[], g_camera_eye_l00[], g_coll_hit_position_l00[];
extern CameraSystem g_camera_l00;
/* Incomplete sda arrays are read with the assembler's lui/load macro, as in retail. */
extern unsigned char g_cheat_mirrored_levels[] __attribute__((sda));
extern int g_level_frame_count_l00[] __attribute__((sda));
extern float g_turn_rate_table[] __attribute__((sda));
extern const float g_turn_rate_scale __attribute__((sda));
extern float g_hero_item_time_scale __attribute__((sda)), g_hero_item_step_scale __attribute__((sda));

/* Places the hero's held object (g_hero.object): from the weapon's mount offset and
   rotation, a turning bob angle, the blend from the transition pose while blend < 1, and a
   ground probe that limits the vertical offset to [-1.5, 0]. */
void UpdateHeroHeldObject_pal(void) {
    Moby *obj = g_hero.items[0].moby;
    char *mount_data;
    float base_matrix[16], mount_rotation[16], offset[4], point[4], a[4], blended_quat[4];
    float turn, height, scale, target;
    int allowed;

    if (!obj)
        return;
    if (obj->oclass == MOBY_CLASS_WRENCH) {
        if (!g_hero.items[0].switch_lock && !obj->state) {
            obj->in_view = 0;
            obj->flags |= MOBY_HIDDEN;
        } else {
            obj->in_view = 1;
            obj->flags &= ~MOBY_HIDDEN;
        }
        return;
    }
    if (hero_is_slot_item_wrench(0)) {
        obj->flags |= MOBY_HIDDEN;
        obj->in_view = 0;
        if (obj->update)
            obj->update(obj);
        refresh_moby_spatial_bounds(obj);
        return;
    }

    mount_data = level_get_table_entry_address(g_hero.items[0].item_id);
    copy_matrix_rotation(base_matrix, g_camera_l00.matrix[0]);
    qcopy_nc(&base_matrix[12], g_camera_l00.pos);
    base_matrix[15] = 1.0f;
    qcopy_nc(offset, mount_data);
    offset[0] += g_hero.held_offset;
    if (g_cheat_mirrored_levels[0] && !hero_is_action_allowed())
        offset[1] = -offset[1];

    /* Turn rate in degrees per second (FE4 while moving, FE0 otherwise) to radians per frame. */
    if (g_hero.motion.flat_speed > 0.02f)
        turn = g_turn_rate_table[0] * PAL_SPEED(DEG_PER_SEC(1));
    else
        turn = g_turn_rate_scale * PAL_SPEED(DEG_PER_SEC(1));
    ApproachValue(&g_hero.held_bob_speed, turn, PAL_ACCEL(DEG(0.4f)));
    g_hero.held_bob_phase = FastAddRotations(g_hero.held_bob_phase, g_hero.held_bob_speed);
    offset[2] += FastSin(g_hero.held_bob_phase) * 0.02f;

    transform_vector(obj->position, offset, base_matrix);
    if (!hero_is_action_allowed())
        FastVecAdd(obj->position, obj->position, g_hero.motion.platform_carry);
    euler_to_matrix(mount_rotation, mount_data + 0x10);
    multiply_matrix3x3(obj->rot_rows, base_matrix, mount_rotation);
    mat_get_euler_angles(obj->rot_rows, obj->rot);
    mat_build_rotation_from_angles(((float *)g_hero.view_quat), obj->rot);

    if (g_hero.item_mode_blend < 1.0f) {
        math_step_value_toward_target(&g_hero.item_mode_blend, &g_hero.item_mode_blend_vel, 1.0f,
                      g_hero_item_time_scale * PAL_SPEED(PER_SEC(1)), g_hero_item_step_scale * PAL_ACCEL(PER_SEC_SQ(1)),
                      g_hero_item_time_scale * PAL_SPEED(PER_SEC(1)));
        matrix_mul_vec3(point, ((float *)g_hero.view_offset), ((Hero *)&g_hero));
        FastVecAdd(point, point, g_hero.motion.pos);
        lerp_vector(obj->position, point, obj->position, g_hero.item_mode_blend);
        mat_build_rotation_from_angles(a, obj->rot);
        quaternion_nlerp(blended_quat, ((float *)g_hero.view_start_quat), a, g_hero.item_mode_blend);
        quaternion_to_rotation_basis(blended_quat, obj->rot_rows);
    }

    obj->in_view = 1;
    obj->flags &= ~MOBY_HIDDEN;
    refresh_moby_spatial_bounds(obj);

    if ((g_level_frame_count_l00[0] ^ 1) & 1) {
        scale = 0.0009765625f;
        height = obj->bsphere[3] * scale;
        FastVecScale(point, obj->bsphere, scale);
        vec_scale_to_length(a, obj->rot_rows[1], height * -1.2f);
        FastVecAdd(a, a, point);
        if (CollLine((char *)g_camera_l00.pos, a, 0, g_hero.moby, 0)) {
            target = (g_hero.held_offset - height) + fast_vec_dist(g_coll_hit_position_l00, point);
            g_hero.held_offset_goal = target;
            if (target > 0.0f)
                g_hero.held_offset_goal = 0.0f;
            else if (target < -1.5f)
                g_hero.held_offset_goal = -1.5f;
        } else {
            g_hero.held_offset_goal = 0;
        }
    }

    math_step_value_toward_target(&g_hero.held_offset, &g_hero.held_offset_vel, g_hero.held_offset_goal,
                  0.006f, 0.006f, PAL_SPEED(PER_SEC(5)));
    copy_matrix3x4(g_hero.basis, base_matrix);
    qcopy_nc((VecQuad *)g_hero.facing, base_matrix);
    qcopy_nc((VecQuad *)g_hero.held_pose_rot, g_camera_l00.rot);

    allowed = hero_is_action_allowed();
    if (allowed)
        g_hero.items[0].button_mask |= 5;
    if (obj->update)
        obj->update(obj);
    if (allowed)
        (int)g_hero.items[0].button_mask &= ~5;
}
