#include "common.h"
#include "structs/vector.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/collision.h"
#include "vector_math.h"

#include "moby_classes.h"
#include "structs/moby.h"
#include "pvars/smasher_robot.h"
#include "structs/impact.h"
extern void enemy_attach_turn_child_parts_pal(char *, char *, s32, void *, float);
extern s32 moby_apply_damage_to_object_pal(char *, char *, s32);
extern s32 arena_is_point_in_inner_zone(Moby *, char *);
extern CameraSystem g_camera_l11;
extern Vec4 g_zero_vector_l11 __attribute__((sda));
extern s32 g_hollow_world_alt;
extern void smasher_robot_deactivate_pal(char *);
extern void smasher_robot_update_pairing(char *);

/* Initializes the object and its child rig, then updates aim, damage and activation. */
void smasher_robot_update_aim_and_init_pal(Moby *object)
{
    SmasherRobotVars *state = object->pvars;
    Impact *hit;
    Moby *other;
    float speed, angle;
    if (object->state == 0) {
        state->blocks.move = &state->move.radius;
        speed = math_random_float_range(15.0f, 40.0f) * DEG(1);
        if (math_random_int_below(2)) speed = -speed;
        state->speed = speed;
        if (math_random_int_below(2) == 1) object->flags |= MOBY_MIRRORED;
        state->info.look_range = FloatToInt(15.0f);
        state->info.look_height = FloatToInt(12.0f);
        state->reaction.radius = 0.8f;
        state->reaction.bounce = 0.4f;
        state->reaction.small_top_time = -1;
        state->reaction.small_land_time = -1;
        state->reaction.big_top_time = -1;
        state->reaction.big_land_time = -1;
        state->reaction.death_top_time = -1;
        state->move.max_step_up = 0.4f;
        state->turn_degrees = 8.0f;
        state->reaction.state = 10;
        state->reaction.behavior = 5;
        state->reaction.height = 0.8f;
        state->reaction.death_land_time = -1;
        state->move.radius = 0.6f;
        state->move.clearance = 0.2f;
        state->move.max_step_down = 0.4f;
        state->move.max_slope = DEG(90);
        state->move.walk_angle = DEG(30);
        state->move.gravity = PAL_ACCEL(PER_SEC_SQ(20));
        state->info.weight = 3;
        state->parts_angle = 0;
        enemy_spawn_child_parts(object, state->parts, 0, 1);
        state->has_attack_turn = 0;
        smasher_robot_deactivate_pal(object);
    }
    if (state->can_turn == 0 && object->state != SMASHER_IS_THROWN_OUT && !g_hollow_world_alt) {
        object->flags |= MOBY_HAS_SHADOW;
        if (object->in_view && fast_vec_dist(object->position, g_camera_l11.pos) < 24.0f) {
            moby_update_ground_check(object);
            object->shadow_range = 22;
        }
    } else object->flags &= ~MOBY_HAS_SHADOW;
    angle = FastAddRotations(state->parts_angle, state->turn_degrees * DEG(1));
    state->parts_angle = angle;
    enemy_attach_turn_child_parts_pal(object, state->parts, 1, &g_zero_vector_l11, angle);
    group_sync_counter(object, &state->group_glow_time);
    if (object->state >= SMASHER_STANDS) {
        hit = moby_get_hit(object, 0x10000, 1);
        if (hit && (other = *(char **)(&hit->source)) && !object->in_view) {
            if (other->oclass == MOBY_CLASS_SND_EMITTER || other->oclass == MOBY_CLASS_BEAM_HAZARD)
                *(int *)(&hit->damage) = 0;
        }
        if (moby_apply_damage_to_object_pal(object, &state->reaction.fade.timer, 0) == 5) {
            *(s32 *)state->reaction.spin = 0;
            state->reaction.spin[1] = PAL_SPEED(PER_SEC(DEG(2880)));
        }
        smasher_robot_update_pairing(object);
        if (state->can_turn) {
            matrix_from_basis_rows(state->last_target, object->rot_rows);
            gravity_get_up_direction(object->position, state->up, 0);
            if (!arena_is_point_in_inner_zone(object->parent, object->position)) {
                state->info.health = 0;
                moby_set_state(object, SMASHER_IS_THROWN_OUT, 5);
            }
        }
    }
    if (object->state >= 2 && state->info.morph == 2)
        smasher_robot_deactivate_pal(object);
}
