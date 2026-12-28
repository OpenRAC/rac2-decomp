#include "common.h"
#include "structs/ui.h"
#include "structs/camera.h"
#include "units.h"
#include "structs/pad.h"
#include "enums/game_mode.h"
#include "structs/move_query.h"
#include "pvars/timed_ground_actor.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/collision.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/particles.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/hero.h"
#include "game/ui.h"
#include "game/animation.h"
#include "game/audio.h"
#include "game/collision.h"
#include "game/render.h"
#include "game/camera.h"
#include "game/save.h"
#include "game/vehicles.h"

extern void level_store_value_pair_jp(int, void *);
extern int hero_set_move_state_l13_jp(int action, int animate);
extern void vehicle_update_gun_aiming_jp(struct Moby *moby);

typedef union {
    MoveQuery query;
    struct {
        Vec4f angles, adjusted, transform[4];
    } attachment;
} UpdateWorkspace;

extern char g_vehicle_gravity_direction_l00[] MACRO_ADDR;
extern CollisionHit g_collision_hit_l00;

extern CameraSystem g_camera_l00 __attribute__((nosda));
extern UiState *g_ui_l00[] MACRO_ADDR;
extern int g_current_game_mode_l00 __attribute__((sda));
extern float g_global_object_timer_rate __attribute__((sda));
extern char *g_spider_bot_moby __attribute__((sda));
extern int g_spider_bot_start_state __attribute__((sda));
extern float g_ridden_vehicle_probe_lift_l00 __attribute__((sda));
extern float g_ridden_vehicle_probe_radius_l00 __attribute__((sda));
extern int g_global_object_timer[] MACRO_ADDR;
extern int update_timer SDATA(D_L00_001B2C10);
extern int g_spider_bot_flag[] MACRO_ADDR;
extern int update_collision SDATA(D_L00_001B2C14);
extern int g_vehicle_probe_skip_l00[] MACRO_ADDR;
extern int update_water SDATA(D_L00_001B2C18);
extern int g_object_effect_slot[] MACRO_ADDR;
extern int update_handle SDATA(D_L00_001B2C28);

extern char *g_turret_target_moby_l00[] MACRO_ADDR;
extern float g_ring_effect_angles[][2];
extern int spider_bot_draw_timer(void *);
extern void lancer_call_setup_any_2(void);
extern void linked_object_activate_data(void);
extern void pad_read_clamped_stick_jp(void *), moby_steer_heading_to_aim(void *), vehicle_update_speed_and_move(void *);
extern void nearby_typed_objects_notify(void *), snd_play_on_threshold_crossing(void);
extern void gfx_register_final_draw_callback(void (*)(void *), void *);

/* Advances launch, grounded movement, falling and teardown states of a timed actor. */
/* Updates the Turret Spider Bot (moby class 3705): it is launched, moves along the ground, falls, and is removed when its time runs out. */
void UpdateTimedGroundActor_jp(Moby *obj)
{
    /* The query and attachment transform use the same workspace in separate phases. */
    struct {
        Vec4f previous, ahead, behind;
        UpdateWorkspace workspace;
        Vec4f rotation;
    } scratch;
    TimedGroundActorVars *vars = obj->pvars;
    int i, hit, action;
    float (*particles)[2];

    if (obj->state >= TIMED_GROUND_ACTOR_LANDS)
    moby_forward_position_call(obj, g_vehicle_gravity_direction_l00, 1);
    else
    moby_get_facing_direction(obj->position, g_vehicle_gravity_direction_l00);
    FastVecScale(g_vehicle_gravity_direction_l00, g_vehicle_gravity_direction_l00, -1.0f);
    FastVecScale(&scratch.ahead, obj->rot_rows[2], g_ridden_vehicle_probe_lift_l00);
    FastVecAdd(&scratch.ahead, obj->position, &scratch.ahead);
    FastVecScale(&scratch.behind, obj->rot_rows[2], -1.0f);
    FastVecAdd(&scratch.behind, obj->position, &scratch.behind);
    if (CollLine(&scratch.ahead, &scratch.behind, 2, obj, 0)) {
        if (GetCollHitMaterial() == 2) {
            FastVecScale(g_vehicle_gravity_direction_l00, g_collision_hit_l00.normal.i, 0.0009765625f);
            vec_scale_to_length(g_vehicle_gravity_direction_l00, g_vehicle_gravity_direction_l00, -1.0f);
            g_spider_bot_flag[0] = 1;
        } else {
            update_collision = 0;
        }
        if (GetCollHitMaterial() == 6)
        update_water = 1;
        else
        update_water = 0;
    } else {
        update_collision = 0;
        g_vehicle_probe_skip_l00[0] = 0;
    }
    ForceClaimNotice(6, 0, 1);
    switch (obj->state) {
    case 0:
        obj->state = TIMED_GROUND_ACTOR_IS_THROWN;
        vars->radius_58 = 0;
        obj->scale = 0.00025f;
        obj->collision = 0;
        particles = g_ring_effect_angles;
        for (i = 97; i >= 0; i--) {
            (*particles)[0] = math_random_angle();
            (*particles)[1] = math_random_signed_float_range(720.0f, 2160.0f) * DEG_PER_SEC(1);
            particles++;
        }
        update_timer = 1800;
        if (g_ui_l00[0])
            level_store_value_pair_jp(0, spider_bot_draw_timer);
        /* fall through */
    case TIMED_GROUND_ACTOR_IS_THROWN:
        action = g_hero.state.current;
        if (action == HERO_STATE_APPROACH_TARGET_POSE || g_current_game_mode_l00 == GAME_MODE_CUTSCENE || action == HERO_STATE_STAND_STILL || action == HERO_STATE_AT_TARGET_POSE ||
            action == HERO_STATE_BRAKE_AT_TARGET_POSITION || action == HERO_STATE_LEDGE_HANG_ENTRY || action == HERO_STATE_LEDGE_HANG || action == HERO_STATE_BOUNCE_JUMP || action == HERO_STATE_GRIND) {
            lancer_call_setup_any_2();
            obj->state = TIMED_GROUND_ACTOR_IS_STOPPED;
            linked_object_activate_data();
            vars->timer = 0;
            break;
        }
        obj->scale += 0.01f;
        if (obj->scale > 0.023f)
            obj->scale = 0.023f;
        qcopy(&scratch.previous, obj->position);
        FastVecAdd(obj->position, obj->position, vars);
        part_steer_effect_direction(g_object_effect_slot[0], vars, 0);
        vec_transform_or_copy(obj->position, obj->position);
        shop_trigger_current_state_effect(vars, vars);
        vec_add_object_direction_scaled(obj->position, vars, PER_SEC_SQ(11));
        if (CollLine(&scratch.previous, obj->position, 0, obj, 0)) {
            Moby *other = g_collision_hit_l00.moby;
            if (other && (other == g_hero.moby || other->oclass == MOBY_CLASS_SPIDERBOT_GLOVE))
                break;
            qcopy(obj->position, g_collision_hit_l00.point.i);
            ForceClaimNotice(6, 0, 1);
            hero_set_move_state_l13_jp(HERO_STATE_VISIBOMB, 1);
            cam_switch_to_camera_27(obj->position, obj->rot, obj);
            obj->state = TIMED_GROUND_ACTOR_LANDS;
            anim_start_blended(obj, 1, 0, 10);
            obj->anim_speed = 0;
        }
        break;
    case TIMED_GROUND_ACTOR_LANDS:
        obj->state = TIMED_GROUND_ACTOR_WALKS;
        PlayMobySound(2, 0, obj);
        if (g_hero.state.current != HERO_STATE_VISIBOMB || g_current_game_mode_l00 == GAME_MODE_CUTSCENE) {
            lancer_call_setup_any_2();
            obj->state = TIMED_GROUND_ACTOR_STARTS_TO_EXPLODE;
            vars->timer = 0;
        }
        break;
    case TIMED_GROUND_ACTOR_WALKS:
        pad_read_clamped_stick_jp(obj);
        moby_steer_heading_to_aim(obj);
        vehicle_update_speed_and_move(obj);
        nearby_typed_objects_notify(obj);
        snd_play_on_threshold_crossing();
        if (fast_dec_word_timer(g_global_object_timer)) {
            obj->state = TIMED_GROUND_ACTOR_STARTS_TO_EXPLODE;
            vars->timer = 10;
        }
        if (g_pad_state.pressed & PAD_CIRCLE) {
            obj->state = TIMED_GROUND_ACTOR_STARTS_TO_EXPLODE;
            vars->timer = 10;
        }
        if (g_hero.state.current != HERO_STATE_VISIBOMB || g_current_game_mode_l00 == GAME_MODE_CUTSCENE) {
            lancer_call_setup_any_2();
            obj->state = TIMED_GROUND_ACTOR_STARTS_TO_EXPLODE;
            vars->timer = 0;
        }
        break;
    case TIMED_GROUND_ACTOR_FALLS:
        qcopy(&scratch.previous, obj->position);
        FastVecAdd(obj->position, obj->position, vars);
        vec_add_object_direction_scaled(obj->position, vars, PER_SEC_SQ(22));
        vec_transform_or_copy(obj->position, obj->position);
        shop_trigger_current_state_effect(vars, vars);
        qcopy(&scratch.workspace.query.start, &scratch.previous);
        qcopy(&scratch.workspace.query.end, obj->position);
        qcopy(&scratch.workspace.query.velocity, vars);
        scratch.workspace.query.radius = 0.2f;
        scratch.workspace.query.friction = 0.85f;
        scratch.workspace.query.bounce = 0.75f;
        scratch.workspace.query.response = 1;
        scratch.workspace.query.moby = obj;
        scratch.workspace.query.ignored = 0;
        scratch.workspace.query.ignored_count = 0;
        scratch.workspace.query.flags = 0;
        scratch.workspace.query.mask = 0;
        scratch.workspace.query.gravity = 0;
        hit = CollideSweptSphere(&scratch.workspace.query);
        qcopy(obj->position, &scratch.workspace.query.end);
        qcopy(vars, &scratch.workspace.query.velocity);
        if (hit == 2) {
            if (weapon_get_group(scratch.workspace.query.surface) || scratch.workspace.query.surface == 12) {
                obj->state = TIMED_GROUND_ACTOR_STARTS_TO_EXPLODE;
                vars->timer = 10;
            } else {
                obj->state = TIMED_GROUND_ACTOR_LANDS;
                vec_clear_128(vars);
            }
        } else if (FastVecLength(vars) > 0.4f) {
            obj->state = TIMED_GROUND_ACTOR_STARTS_TO_EXPLODE;
            vars->timer = 10;
        }
        break;
    case TIMED_GROUND_ACTOR_STARTS_TO_EXPLODE:
        obj->state = TIMED_GROUND_ACTOR_EXPLODES;
        linked_object_activate_data();
        /* fall through */
    case TIMED_GROUND_ACTOR_EXPLODES:
        if (fast_dec_word_timer(&vars->timer)) {
            PlayMobySound(1, 0, obj);
            vec_scale_to_length(&scratch.rotation, obj->rot_rows, 1.0f);
            part_spawn_blast_effect_moby(obj, obj->position, &scratch.rotation, obj->position[2]);
            obj->state = TIMED_GROUND_ACTOR_HAS_EXPLODED;
            obj->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
            if (g_hero.state.current != HERO_STATE_VISIBOMB || g_current_game_mode_l00 == GAME_MODE_CUTSCENE) {
                lancer_call_setup_any_2();
                vars->timer = 0;
            } else
                vars->timer = g_spider_bot_start_state;
            vars->radius_64 = 0;
        }
        break;
    case TIMED_GROUND_ACTOR_HAS_EXPLODED:
        QueueRadialMobyImpacts(obj);
        vars->radius_64 += g_global_object_timer_rate * PER_SEC(1);
        if (fast_dec_word_timer(&vars->timer) && !vars->keeps_alive)
            obj->state = TIMED_GROUND_ACTOR_IS_REMOVED;
        break;
    case TIMED_GROUND_ACTOR_IS_STOPPED:
        if (fast_dec_word_timer(&vars->timer))
            obj->state = TIMED_GROUND_ACTOR_IS_REMOVED;
        break;
    case TIMED_GROUND_ACTOR_IS_REMOVED:
        if (g_hero.state.current == HERO_STATE_VISIBOMB)
            hero_set_move_state_l13_jp(HERO_STATE_IDLE, 1);
        if (g_camera_l00.current->id == 27)
            lancer_call_setup_any_2();
        effect_slot_free(update_handle);
        manipulator_free(vars->first_light);
        manipulator_free(vars->second_light);
        manipulator_free(vars->third_light);
        g_spider_bot_moby = 0;
        level_store_value_pair_jp(0, 0);
        DeleteMoby(obj);
        return;
    }
    if (obj->state >= TIMED_GROUND_ACTOR_LANDS && g_turret_target_moby_l00[0]) {
        copy_matrix_rotation(scratch.workspace.attachment.transform, obj->rot_rows);
        mat_get_euler_angles(scratch.workspace.attachment.transform, &scratch.workspace.attachment.angles);
        moby_transform_point_and_rotation_by_parent(obj, g_turret_target_moby_l00[0], obj->position,
                     &scratch.workspace.attachment.angles, obj->position,
                     &scratch.workspace.attachment.adjusted);
        euler_rotation_basis(obj->rot_rows, &scratch.workspace.attachment.adjusted);
    }
    if ((unsigned int)((obj->state) - 2) < 2)
        vehicle_update_gun_aiming_jp(obj);
    gfx_register_final_draw_callback(part_draw_ring_effect_and_trail, obj);
    part_queue_ground_shadow(obj, g_ridden_vehicle_probe_radius_l00);
}
