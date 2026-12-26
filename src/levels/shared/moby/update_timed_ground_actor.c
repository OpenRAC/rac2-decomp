#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct UpdateTimedGroundActorVars {
    /* 0x00 */ u8 pad_00[0x58];
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ u8 pad_5C[0x4];
    /* 0x60 */ s32 timer;
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ s32 unk_70;
    /* 0x74 */ s32 unk_74;
} UpdateTimedGroundActorVars;

typedef struct {
    float x, y, z, w;
} UpdateVec;
typedef struct {
    UpdateVec start, end, velocity;
    void *object;
    void *ignore;
    int ignoreCount;
    float radius, friction, bounce;
    int flags, mask, response, surface, gravity;
    float maxTurn;
} UpdateQuery;
typedef union {
    UpdateQuery query;
    struct {
        UpdateVec angles, adjusted, transform[4];
    } attachment;
} UpdateWorkspace;
typedef struct {
    char pad[0x18];
    char *hit;
    int count;
    UpdateVec point, extra, normal;
} UpdateCollision;

extern char g_global_object_vector[] MACRO_ADDR;
extern UpdateCollision g_collision_result;
extern char g_hero_l00_velocity[];

extern char *g_follow_camera_object __attribute__((nosda));
extern int g_bolt_counter_base[] MACRO_ADDR;
extern int g_pad_held_flags __attribute__((nosda));
extern int g_game_l00_mode __attribute__((sda));
extern float g_global_object_timer_rate __attribute__((sda));
extern char *g_global_object_data __attribute__((sda));
extern int g_global_object_initial_state __attribute__((sda));
extern float g_spider_bot_probe_distance __attribute__((sda));
extern float g_spider_bot_shadow_size __attribute__((sda));
extern int g_global_object_timer[] MACRO_ADDR;
extern int update_timer SDATA(D_L00_001B2C10);
extern int g_global_object_flag[] MACRO_ADDR;
extern int update_collision SDATA(D_L00_001B2C14);
extern int g_global_object_state[] MACRO_ADDR;
extern int update_water SDATA(D_L00_001B2C18);
extern int g_object_effect_slot[] MACRO_ADDR;
extern int update_handle SDATA(D_L00_001B2C28);

extern char *g_active_tether_object[] MACRO_ADDR;
extern float g_ring_effect_angles[][2];
extern void moby_forward_position_call(void *, void *, int);
extern void moby_get_facing_direction(void *, void *);
extern void FastVecScale(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern int CollLine(void *, void *, int, void *, int);
extern int GetCollHitMaterial(void);
extern void vec_scale_to_length(void *, void *, float);
extern int ForceClaimNotice(int, int, int);
extern float math_random_angle(void);
extern float math_random_signed_float_range(float, float);
extern void level_store_value_pair(int, void (*)(void *));
extern int spider_bot_draw_timer(void *);
extern void ref_L00_003FFBA0_00(void);
extern void linked_object_activate_data(void);
extern void part_steer_effect_direction(int, void *, int);
extern void vec_transform_or_copy(void *, void *);
extern void shop_trigger_current_state_effect(void *, void *);
extern void vec_add_object_direction_scaled(void *, void *, float);
extern s32 hero_l00_set_move_state(int, int);
extern void cam_switch_to_camera_27(void *, void *, void *);
extern void anim_start_blended(void *, int, int, int);
extern int PlayMobySound(int, int, void *);
extern void pad_read_clamped_stick(void *), moby_steer_heading_to_aim(void *), vehicle_update_speed_and_move(void *);
extern void nearby_typed_objects_notify(void *), snd_play_on_threshold_crossing(void);
extern int fast_dec_word_timer(void *);
extern int CollideSweptSphere(UpdateQuery *);
extern int weapon_get_group(int);
extern void vec_clear_128(void *);
extern float FastVecLength(void *);
extern char *part_spawn_blast_effect_moby(void *, void *, void *, float);
extern void QueueRadialMobyImpacts(void *);
extern void table_clear_entry_flag(int), slot_free(int), DeleteMoby(void *);
extern void copy_matrix_rotation(void *, void *), mat_get_euler_angles(void *, void *);
extern int moby_transform_point_and_rotation_by_parent(void *, void *, void *, void *, void *, void *);
extern void euler_rotation_basis(void *, void *), vehicle_update_gun_aiming(void *);
extern void gfx_register_final_draw_callback(void (*)(void *), void *);
extern void func_L00_00401FF0(void *);
extern void part_queue_ground_shadow(void *, float);

#define STATE(p) (*(unsigned char *)((p) + 0x20))

/* Advances launch, grounded movement, falling and teardown states of a timed actor. */
/* Updates the Turret Spider Bot (moby class 3705): it is launched, moves along the ground, falls, and is removed when its time runs out. */
void UpdateTimedGroundActor(Moby *obj)
{
    /* The query and attachment transform use the same workspace in separate phases. */
    struct {
        UpdateVec previous, ahead, behind;
        UpdateWorkspace workspace;
        UpdateVec rotation;
    } scratch;
    UpdateTimedGroundActorVars *vars = obj->pvars;
    int i, hit, action;
    float (*particles)[2];
    Hero *hero;

    if (STATE((char *)obj) >= 2)
    moby_forward_position_call(obj, g_global_object_vector, 1);
    else
    moby_get_facing_direction(obj->position, g_global_object_vector);
    FastVecScale(g_global_object_vector, g_global_object_vector, -1.0f);
    FastVecScale(&scratch.ahead, obj->rot_rows[2], g_spider_bot_probe_distance);
    FastVecAdd(&scratch.ahead, obj->position, &scratch.ahead);
    FastVecScale(&scratch.behind, obj->rot_rows[2], -1.0f);
    FastVecAdd(&scratch.behind, obj->position, &scratch.behind);
    if (CollLine(&scratch.ahead, &scratch.behind, 2, obj, 0)) {
        if (GetCollHitMaterial() == 2) {
            FastVecScale(g_global_object_vector, g_hero_l00_velocity, 0.0009765625f);
            vec_scale_to_length(g_global_object_vector, g_global_object_vector, -1.0f);
            g_global_object_flag[0] = 1;
        } else {
            update_collision = 0;
        }
        if (GetCollHitMaterial() == 6)
        update_water = 1;
        else
        update_water = 0;
    } else {
        update_collision = 0;
        g_global_object_state[0] = 0;
    }
    ForceClaimNotice(6, 0, 1);
    switch (STATE((char *)obj)) {
    case 0:
        STATE((char *)obj) = 1;
        vars->unk_58 = 0;
        obj->scale = 0.00025f;
        obj->collision = 0;
        particles = g_ring_effect_angles;
        for (i = 97; i >= 0; i--) {
            (*particles)[0] = math_random_angle();
            (*particles)[1] = math_random_signed_float_range(720.0f, 2160.0f) * 0.00029088825f;
            particles++;
        }
        update_timer = 1800;
        if (g_bolt_counter_base[0])
            level_store_value_pair(0, spider_bot_draw_timer);
        /* fall through */
    case 1:
        hero = &g_hero;
        action = hero->state.current;
        if (action == HERO_STATE_APPROACH_TARGET_POSE || g_game_l00_mode == 2 || action == HERO_STATE_STAND_STILL || action == HERO_STATE_AT_TARGET_POSE ||
            action == HERO_STATE_BRAKE_AT_TARGET_POSITION || action == HERO_STATE_LEDGE_HANG_ENTRY || action == HERO_STATE_LEDGE_HANG || action == HERO_STATE_BOUNCE_JUMP || action == HERO_STATE_GRIND) {
            ref_L00_003FFBA0_00();
            STATE((char *)obj) = 7;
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
        vec_add_object_direction_scaled(obj->position, vars, 0.0030555557f);
        if (CollLine(&scratch.previous, obj->position, 0, obj, 0)) {
            UpdateCollision *collision = &g_collision_result;
            Moby *other = collision->hit;
            if (other && (other == hero->moby || other->oclass == MOBY_CLASS_SPIDERBOT_GLOVE))
                break;
            qcopy(obj->position, &collision->point);
            ForceClaimNotice(6, 0, 1);
            hero_l00_set_move_state(HERO_STATE_VISIBOMB, 1);
            cam_switch_to_camera_27(obj->position, obj->rot, obj);
            STATE((char *)obj) = 2;
            anim_start_blended(obj, 1, 0, 10);
            obj->anim_speed = 0;
        }
        break;
    case 2:
        STATE((char *)obj) = 3;
        PlayMobySound(2, 0, obj);
        if (g_hero.state.current != HERO_STATE_VISIBOMB || g_game_l00_mode == 2) {
            ref_L00_003FFBA0_00();
            STATE((char *)obj) = 9;
            vars->timer = 0;
        }
        break;
    case 3:
        pad_read_clamped_stick(obj);
        moby_steer_heading_to_aim(obj);
        vehicle_update_speed_and_move(obj);
        nearby_typed_objects_notify(obj);
        snd_play_on_threshold_crossing();
        if (fast_dec_word_timer(g_global_object_timer)) {
            STATE((char *)obj) = 9;
            vars->timer = 10;
        }
        if (g_pad_held_flags & 32) {
            STATE((char *)obj) = 9;
            vars->timer = 10;
        }
        if (g_hero.state.current != HERO_STATE_VISIBOMB || g_game_l00_mode == 2) {
            ref_L00_003FFBA0_00();
            STATE((char *)obj) = 9;
            vars->timer = 0;
        }
        break;
    case 4:
        qcopy(&scratch.previous, obj->position);
        FastVecAdd(obj->position, obj->position, vars);
        vec_add_object_direction_scaled(obj->position, vars, 0.0061111115f);
        vec_transform_or_copy(obj->position, obj->position);
        shop_trigger_current_state_effect(vars, vars);
        qcopy(&scratch.workspace.query.start, &scratch.previous);
        qcopy(&scratch.workspace.query.end, obj->position);
        qcopy(&scratch.workspace.query.velocity, vars);
        scratch.workspace.query.radius = 0.2f;
        scratch.workspace.query.friction = 0.85f;
        scratch.workspace.query.bounce = 0.75f;
        scratch.workspace.query.response = 1;
        scratch.workspace.query.object = obj;
        scratch.workspace.query.ignore = 0;
        scratch.workspace.query.ignoreCount = 0;
        scratch.workspace.query.flags = 0;
        scratch.workspace.query.mask = 0;
        scratch.workspace.query.gravity = 0;
        hit = CollideSweptSphere(&scratch.workspace.query);
        qcopy(obj->position, &scratch.workspace.query.end);
        qcopy(vars, &scratch.workspace.query.velocity);
        if (hit == 2) {
            if (weapon_get_group(scratch.workspace.query.surface) || scratch.workspace.query.surface == 12) {
                STATE((char *)obj) = 9;
                vars->timer = 10;
            } else {
                STATE((char *)obj) = 2;
                vec_clear_128(vars);
            }
        } else if (FastVecLength(vars) > 0.4f) {
            STATE((char *)obj) = 9;
            vars->timer = 10;
        }
        break;
    case 9:
        STATE((char *)obj) = 5;
        linked_object_activate_data();
        /* fall through */
    case 5:
        if (fast_dec_word_timer(&vars->timer)) {
            PlayMobySound(1, 0, obj);
            vec_scale_to_length(&scratch.rotation, obj->rot_rows, 1.0f);
            part_spawn_blast_effect_moby(obj, obj->position, &scratch.rotation, obj->position[2]);
            STATE((char *)obj) = 6;
            obj->flags |= 0x41;
            if (g_hero.state.current != HERO_STATE_VISIBOMB || g_game_l00_mode == 2) {
                ref_L00_003FFBA0_00();
                vars->timer = 0;
            } else
                vars->timer = g_global_object_initial_state;
            vars->unk_64 = 0;
        }
        break;
    case 6:
        QueueRadialMobyImpacts(obj);
        *(float *)&vars->unk_64 += g_global_object_timer_rate * 0.016666668f;
        if (fast_dec_word_timer((char *)vars + 0x60) && !vars->unk_68)
            STATE((char *)obj) = 8;
        break;
    case 7:
        if (fast_dec_word_timer(&vars->timer))
            STATE((char *)obj) = 8;
        break;
    case 8:
        if (g_hero.state.current == HERO_STATE_VISIBOMB)
            hero_l00_set_move_state(HERO_STATE_IDLE, 1);
        if (*(short *)(g_follow_camera_object + 0x86) == 27)
            ref_L00_003FFBA0_00();
        table_clear_entry_flag(update_handle);
        slot_free(vars->unk_6C);
        slot_free(vars->unk_70);
        slot_free(vars->unk_74);
        g_global_object_data = 0;
        level_store_value_pair(0, 0);
        DeleteMoby(obj);
        return;
    }
    if (STATE((char *)obj) >= 2 && g_active_tether_object[0]) {
        copy_matrix_rotation(scratch.workspace.attachment.transform, obj->rot_rows);
        mat_get_euler_angles(scratch.workspace.attachment.transform, &scratch.workspace.attachment.angles);
        moby_transform_point_and_rotation_by_parent(obj, g_active_tether_object[0], obj->position,
                     &scratch.workspace.attachment.angles, obj->position,
                     &scratch.workspace.attachment.adjusted);
        euler_rotation_basis(obj->rot_rows, &scratch.workspace.attachment.adjusted);
    }
    if ((unsigned int)(STATE((char *)obj) - 2) < 2)
        vehicle_update_gun_aiming(obj);
    gfx_register_final_draw_callback(func_L00_00401FF0, obj);
    part_queue_ground_shadow(obj, g_spider_bot_shadow_size);
}
