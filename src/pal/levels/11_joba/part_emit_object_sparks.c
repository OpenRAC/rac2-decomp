#include "common.h"
#include "pvars/security_robot.h"
#include "structs/impact.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/collision.h"
#include "vector_math.h"

#include "structs/moby.h"
typedef float V4_L11_447018[4] __attribute__((aligned(16)));
typedef struct {
    float head[2];
    s32 flag;
    s32 pad;
    V4_L11_447018 pos;
} Spark;
extern char *arena_get_center_point(char *);
extern s32 g_object_spark_chance __attribute__((sda));
extern s32 g_object_spark_type_min __attribute__((sda));
extern s32 g_object_spark_type_max __attribute__((sda));
extern float g_object_spark_speed_min __attribute__((sda));
extern float g_object_spark_speed_max __attribute__((sda));
extern float g_object_spark_pos_jitter __attribute__((sda));
extern float g_object_spark_height_offset __attribute__((sda));
extern char g_object_spark_record_name[8] __attribute__((sda));

/* Emits count sparks at the object, then one more unless the chance roll says no. */
void part_emit_object_sparks_pal(char *obj, s32 count)
{
    Spark spark;
    s32 i;

    for (i = 0; i < count; i++) {
        qcopy(spark.pos, arena_get_center_point(obj));
        vec_add_random_offset(spark.pos, g_object_spark_pos_jitter);
        spark.pos[2] += g_object_spark_height_offset;
        vec_clear_128(&spark);
        vec_add_random_offset(&spark, math_random_float_range(g_object_spark_speed_min, g_object_spark_speed_max) * PAL_SPEED(PER_SEC(1)));
        spark.flag = 0;
        enemy_spawn_record(spark.pos, &spark, g_object_spark_record_name, math_random_int_below(2), math_random_int_range(g_object_spark_type_min, g_object_spark_type_max));
    }
    if (math_random_int_below(g_object_spark_chance) == 0) {
        qcopy(spark.pos, arena_get_center_point(obj));
        vec_add_random_offset(spark.pos, g_object_spark_pos_jitter);
        spark.pos[2] += g_object_spark_height_offset;
        vec_clear_128(&spark);
        vec_add_random_offset(&spark, math_random_float_range(g_object_spark_speed_min, g_object_spark_speed_max) * PAL_SPEED(PER_SEC(1)));
        spark.flag = 0;
        enemy_spawn_record(spark.pos, &spark, g_object_spark_record_name, math_random_int_below(2), math_random_int_range(g_object_spark_type_min, g_object_spark_type_max));
    }
}

extern s32 moby_apply_damage_to_object_pal(void *, void *, s32);
extern s32 arena_is_point_in_inner_zone(Moby *, void *);
extern CameraSystem g_camera_l11;
extern s32 g_hollow_world_alt;
extern void security_robot_deactivate(void *);
extern void security_robot_update_pairing(void *);
extern s32 security_robot_is_holding_item_attacking(void *, void *);
extern void part_spawn_dust_pairs_pal(void *, s32);
extern void security_robot_kill_pal(void *, s32, s32);

/* Per-frame update of a turret-like enemy: on its first frame it seeds its parameter block
   (including a random-sign turn rate of 10 to 30 degrees), then handles hits, firing, damage
   and the death sequence. The turn rate's sign is chosen in the store's own expression so the
   stored value does not cross the coin-flip call. */
void turret_enemy_update_pal(Moby *object)
{
    SecurityRobotVars *state = object->pvars;
    Impact *hit;
    float speed;

    if (object->state == 0) {
        state->blocks.move = &state->move;
        state->info.look_range = FloatToInt(15.0f);
        state->info.look_height = FloatToInt(16.0f);
        speed = math_random_float_range(10.0f, 30.0f) * DEG(1);
        state->turn_speed = math_random_int_below(2) ? -speed : speed;
        state->reaction.radius = 1.3f;
        state->reaction.height = 1.3f;
        state->reaction.burn_particles = 2;
        state->move.run_anim = 3;
        state->move.max_anim_speed = 0.5f;
        state->move.clearance = 0.5f;
        state->move.max_step_up = 0.5f;
        state->reaction.state = 16;
        state->reaction.behavior = 7;
        state->reaction.bounce = 0.4f;
        state->move.turn_left_anim = 5;
        state->move.walk_anim = 2;
        state->move.radius = 1.3f;
        state->move.max_step_down = 0.5f;
        state->move.max_slope = DEG(90);
        state->move.walk_angle = DEG(30);
        state->move.arrive_distance = 0.01f;
        state->move.gravity = PAL_ACCEL(PER_SEC_SQ(20));
        state->info.weight = 3;
        state->info.is_living = 1;
        state->info.aim_height = 0.75f;
        state->fire_timer = 0;
        if (!math_random_int_below(2))
            object->flags |= MOBY_MIRRORED;
        state->child = 0;
        security_robot_deactivate(object);
    }
    if (state->active == 0 && object->state != 18 && !g_hollow_world_alt) {
        object->flags |= MOBY_HAS_SHADOW;
        if (object->in_view && fast_vec_dist(object->position, g_camera_l11.pos) < 24.0f) {
            moby_update_ground_check(object);
            object->shadow_range = 22;
        }
    } else {
        object->flags &= ~MOBY_HAS_SHADOW;
    }
    if (object->state >= SECURITY_ROBOT_STANDS) {
        state->reaction.special_damage = 1.0f;
        hit = moby_get_hit(object, 0x10000, 1);
        if (hit) {
            state->reaction.special_damage = 1.0f;
            if (security_robot_is_holding_item_attacking(object, hit)) {
                state->reaction.state = 15;
                moby_apply_damage_to_object_pal(object, &state->reaction.fade, 1);
                state->reaction.state = 16;
                if (state->child && state->fire_timer == 0 && object->in_view) {
                    part_spawn_dust_pairs_pal(state->child->position, 2);
                    state->fire_timer = 50;
                }
            } else {
                moby_apply_damage_to_object_pal(object, &state->reaction.fade, 0);
            }
        } else {
            moby_apply_damage_to_object_pal(object, &state->reaction.fade, 0);
        }
        if (state->info.health <= 0.0f && object->behavior != SECURITY_ROBOT_IS_HIT && object->behavior != 8)
            security_robot_kill_pal(object, 1, 0);
        if (state->active) {
            matrix_from_basis_rows(state->last_target, ((float *)object->rot_rows[0]));
            gravity_get_up_direction(object->position, state->anchor, 0);
            if (!arena_is_point_in_inner_zone(object->parent, object->position) && object->behavior != 8) {
                state->info.health = 0;
                moby_set_state(object, 18, 8);
            }
        }
        if (object->state >= 2 && state->info.morph == 2)
            security_robot_kill_pal(object, 1, 1);
        security_robot_update_pairing(object);
    }
}
