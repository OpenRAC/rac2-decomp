#include "common.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/collision.h"
/* turret_enemy_update_b_pal, the PAL copy of turret_enemy_update_b: the same C, where 0.0055555557f
   becomes 0.008f; 0.0044444446f becomes 0.0064000003f; 0.13333334f becomes
   0.16000001f; 0.001163553f becomes 0.0016755164f; 0.10471977f becomes
   0.12566373f; flamethrower_robot_deactivate becomes flamethrower_robot_deactivate_pal; moby_apply_damage_to_object becomes
   moby_apply_damage_to_object_pal; 0.8377582f becomes 1.0053098f. */
#include "moby_classes.h"
#include "pvars/joba_turret_enemy.h"
#include "structs/moby.h"
#include "structs/impact.h"

extern s32 moby_apply_damage_to_object_pal(void *, void *, s32);
extern s32 arena_is_point_in_inner_zone(Moby *, void *);
extern CameraSystem g_camera_l11;
extern s32 g_hollow_world_alt;

extern void flamethrower_robot_deactivate_pal(void *);
extern s32 weapon_select_aim_target(void *, s32, s32, s32, float, float);

/* Per-frame update of an L11 object: on its first frame it seeds its state block (a random-sign
   turn rate of 15 to 40 degrees, the 0.5/0.4 constant set) and runs its setup; then it sets the
   proximity flag, rebuilds the frame at state + 0x290 and, from stage 3 on, runs its hit, death
   and tracking checks. */
void turret_enemy_update_b_pal(Moby *object)
{
    JobaTurretEnemyVars *state = object->pvars;
    char *aim;
    Impact *hit;
    Moby *source;
    float matrix[16];
    float turnRate;
    s16 kind;

    if (object->state == 0) {
        state->blocks.move = &state->move.radius;
        turnRate = math_random_float_range(15.0f, 40.0f) * DEG(1);
        if (math_random_int_below(2) != 0)
            turnRate = -turnRate;
        state->turn_direction = turnRate;
        if (math_random_int_below(2) == 1)
            object->flags |= MOBY_MIRRORED;
        state->info.look_range = FloatToInt(15.0f);
        state->info.look_height = FloatToInt(12.0f);
        state->reaction.state = 0xB;
        state->reaction.behavior = 4;
        state->move.radius = 0.8f;
        state->move.clearance = state->reaction.height = state->reaction.radius = 0.5f;
        state->move.max_step_down = state->move.max_step_up = state->reaction.bounce = 0.4f;
        state->move.max_slope = DEG(90);
        state->move.walk_angle = DEG(30);
        state->move.gravity = PAL_ACCEL(PER_SEC_SQ(20));
        state->move.arrive_distance = 2.8f;
        moby_set_controller_speed_limits(object, PAL_ACCEL(PER_SEC_SQ(16)), PAL_SPEED(PER_SEC(8)),
                      PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
        state->info.weight = 3;
        flamethrower_robot_deactivate_pal(object);
    }
    if (state->active == 0 && object->state != FLAMETHROWER_ROBOT_IS_THROWN_OUT && g_hollow_world_alt == 0) {
        object->flags |= MOBY_HAS_SHADOW;
        if (object->in_view != 0 && fast_vec_dist(object->position, g_camera_l11.pos) < 24.0f) {
            moby_update_ground_check(object);
            object->shadow_range = 0x16;
        }
    } else {
        object->flags &= ~MOBY_HAS_SHADOW;
    }
    aim = &state->glow_size;
    moby_transform_joint_to_world(object, 1, state->joint1_pos);
    moby_transform_joint_to_world(object, 2, state->joint2_pos);
    moby_transform_joint_point(object, 3, matrix);
    vec_clear_128(aim);
    state->unk_298 = 0;
    state->glow_size = 0.25f;
    transform_vector(aim, aim, matrix);
    FastVecAdd(aim, aim, matrix + 12);
    if (object->state >= FLAMETHROWER_ROBOT_STANDS) {
        hit = moby_get_hit(object, 0x10000, 1);
        if (hit != 0) {
            source = *(char **)(&hit->source);
            if (source != 0 && object->in_view == 0) {
                kind = source->oclass;
                if (kind == MOBY_CLASS_SND_EMITTER || kind == MOBY_CLASS_BEAM_HAZARD)
                    *(s32 *)(&hit->damage) = 0;
            }
        }
        if (moby_apply_damage_to_object_pal(object, &state->reaction.fade.timer, 0) == 5) {
            *(s32 *)state->reaction.spin = 0;
            state->reaction.spin[1] = PAL_SPEED(PER_SEC(DEG(2880)));
        }
        if (state->active != 0) {
            char *pos;
            matrix_from_basis_rows(state->rot_rows, object->rot_rows);
            pos = object->position;
            gravity_get_up_direction(pos, state->up, 0);
            if (arena_is_point_in_inner_zone(object->parent, pos) == 0) {
                state->info.health = 0;
                moby_set_state(object, FLAMETHROWER_ROBOT_IS_THROWN_OUT, 4);
            }
        }
        if (object->state >= 2 && state->info.morph == 2)
            flamethrower_robot_deactivate_pal(object);
        state->sees_target = weapon_select_aim_target(object, state->aim_target, 0, 0, 100.0f, 100.0f);
        state->target = state->aim.moby;
    }
}
