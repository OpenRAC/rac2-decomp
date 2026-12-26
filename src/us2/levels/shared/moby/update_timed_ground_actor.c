#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/collision.h"
typedef struct {
    Vec4f start, end, velocity;
    void *object;
    void *ignore;
    int ignore_count;
    float radius, friction, bounce;
    int flags, mask, response, surface, gravity;
    float max_turn;
} UpdateQuery;
typedef union {
    UpdateQuery query;
    struct {
        Vec4f angles, adjusted, transform[4];
    } attachment;
} UpdateWorkspace;
extern char g_vehicle_gravity_direction[] MACRO_ADDR;
extern CollisionHit g_collision_hit;
extern char g_coll_hit_normal[];
extern char *g_camera_state_ptr __attribute__((nosda));
extern int g_resident_data_base[] MACRO_ADDR;
extern int g_pad_held_flags __attribute__((nosda));
extern int g_current_game_mode __attribute__((sda));
extern float g_ridden_vehicle_rate __attribute__((sda));
extern char *g_hud_timer_b_state __attribute__((sda));
extern int g_ridden_vehicle_value __attribute__((sda));
extern float g_ridden_vehicle_probe_lift __attribute__((sda));
extern float g_ridden_vehicle_probe_radius __attribute__((sda));
extern int g_hud_timer_b[] MACRO_ADDR;
extern int update_timer SDATA(D_001B2840);
extern int g_vehicle_align_override[] MACRO_ADDR;
extern int update_collision SDATA(D_001B2844);
extern int g_vehicle_probe_skip[] MACRO_ADDR;
extern int update_water SDATA(D_001B2848);
extern int g_vehicle_part_steer_effects[] MACRO_ADDR;
extern int update_handle SDATA(D_001B2858);
extern char *g_turret_target_moby[] MACRO_ADDR;
extern float g_ring_angle_table[][2];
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
extern void level_store_value_pair_us2(int, void (*)(void *));
extern int spider_bot_draw_timer(void *);
extern void moby_call_setup_b(void);
extern void linked_object_activate_data(void);
extern void part_steer_effect_direction(int, void *, int);
extern void vec_transform_or_copy(void *, void *);
extern void shop_trigger_current_state_effect(void *, void *);
extern void vec_add_object_direction_scaled(void *, void *, float);
extern s32 hero_l00_set_move_state_us2(int, int);
extern void cam_switch_to_camera_27(void *, void *, void *);
extern void anim_start_blended(void *, int, int, int);
extern int PlayMobySound(int, int, void *);
extern void pad_read_clamped_stick_us2(void *), moby_steer_heading_to_aim(void *), vehicle_update_speed_and_move(void *);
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
extern void euler_rotation_basis(void *, void *), vehicle_update_gun_aiming_us2(void *);
extern void gfx_register_final_draw_callback(void (*)(void *), void *);
extern void part_draw_ring_effect_and_trail(void *);
extern void part_queue_ground_shadow(void *, float);
#define STATE(p) (*(unsigned char *)((p) + 0x20))
extern void ref_US2_L00_004010A0_00(void);

/* Advances launch, grounded movement, falling and teardown states of a timed actor. */
void UpdateTimedGroundActor_us2(char *actor)
{
    /* The query and attachment transform use the same workspace in separate phases. */
    struct {
        Vec4f previous, ahead, behind;
        UpdateWorkspace workspace;
        Vec4f rotation;
    } scratch;
    char *vars = ((Moby *)actor)->pvars;
    int i, hit, action;
    float (*particles)[2];
    Hero *hero;

    if (STATE(actor) >= 2)
    moby_forward_position_call(actor, g_vehicle_gravity_direction, 1);
    else
    moby_get_facing_direction(((Moby *)actor)->position, g_vehicle_gravity_direction);
    FastVecScale(g_vehicle_gravity_direction, g_vehicle_gravity_direction, -1.0f);
    FastVecScale(&scratch.ahead, ((Moby *)actor)->rot_rows[2], g_ridden_vehicle_probe_lift);
    FastVecAdd(&scratch.ahead, ((Moby *)actor)->position, &scratch.ahead);
    FastVecScale(&scratch.behind, ((Moby *)actor)->rot_rows[2], -1.0f);
    FastVecAdd(&scratch.behind, ((Moby *)actor)->position, &scratch.behind);
    if (CollLine(&scratch.ahead, &scratch.behind, 2, actor, 0)) {
        if (GetCollHitMaterial() == 2) {
            FastVecScale(g_vehicle_gravity_direction, g_coll_hit_normal, 0.0009765625f);
            vec_scale_to_length(g_vehicle_gravity_direction, g_vehicle_gravity_direction, -1.0f);
            g_vehicle_align_override[0] = 1;
        } else {
            update_collision = 0;
        }
        if (GetCollHitMaterial() == 6)
        update_water = 1;
        else
        update_water = 0;
    } else {
        update_collision = 0;
        g_vehicle_probe_skip[0] = 0;
    }
    ForceClaimNotice(6, 0, 1);
    switch (STATE(actor)) {
    case 0:
        STATE(actor) = 1;
        *(int *)((u8 *)vars + 0x58) = 0;
        ((Moby *)actor)->scale = 0.00025f;
        ((Moby *)actor)->collision = 0;
        particles = g_ring_angle_table;
        for (i = 97; i >= 0; i--) {
            (*particles)[0] = math_random_angle();
            (*particles)[1] = math_random_signed_float_range(720.0f, 2160.0f) * 0.00029088825f;
            particles++;
        }
        update_timer = 1800;
        if (g_resident_data_base[0])
            level_store_value_pair_us2(0, spider_bot_draw_timer);
        /* fall through */
    case 1:
        hero = &g_hero;
        action = hero->state.current;
        if (action == HERO_STATE_APPROACH_TARGET_POSE || g_current_game_mode == 2 || action == HERO_STATE_STAND_STILL || action == HERO_STATE_AT_TARGET_POSE ||
            action == HERO_STATE_BRAKE_AT_TARGET_POSITION || action == HERO_STATE_LEDGE_HANG_ENTRY || action == HERO_STATE_LEDGE_HANG || action == HERO_STATE_BOUNCE_JUMP || action == HERO_STATE_GRIND) {
            ref_US2_L00_004010A0_00();
            STATE(actor) = 7;
            linked_object_activate_data();
            *(int *)((u8 *)vars + 0x60) = 0;
            break;
        }
        ((Moby *)actor)->scale += 0.01f;
        if (((Moby *)actor)->scale > 0.023f)
            ((Moby *)actor)->scale = 0.023f;
        qcopy(&scratch.previous, ((Moby *)actor)->position);
        FastVecAdd(((Moby *)actor)->position, ((Moby *)actor)->position, vars);
        part_steer_effect_direction(g_vehicle_part_steer_effects[0], vars, 0);
        vec_transform_or_copy(((Moby *)actor)->position, ((Moby *)actor)->position);
        shop_trigger_current_state_effect(vars, vars);
        vec_add_object_direction_scaled(((Moby *)actor)->position, vars, 0.0030555557f);
        if (CollLine(&scratch.previous, ((Moby *)actor)->position, 0, actor, 0)) {
            CollisionHit *collision = &g_collision_hit;
            Moby *other = (char *)collision->moby;
            if (other && (other == hero->moby || other->oclass == 0x907))
                break;
            qcopy(((Moby *)actor)->position, (Vec4f *)&collision->point);
            ForceClaimNotice(6, 0, 1);
            hero_l00_set_move_state_us2(HERO_STATE_VISIBOMB, 1);
            cam_switch_to_camera_27(((Moby *)actor)->position, ((Moby *)actor)->rot, actor);
            STATE(actor) = 2;
            anim_start_blended(actor, 1, 0, 10);
            *(int *)&((Moby *)actor)->anim_speed = 0;
        }
        break;
    case 2:
        STATE(actor) = 3;
        PlayMobySound(2, 0, actor);
        if (g_hero.state.current != HERO_STATE_VISIBOMB || g_current_game_mode == 2) {
            ref_US2_L00_004010A0_00();
            STATE(actor) = 9;
            *(int *)((u8 *)vars + 0x60) = 0;
        }
        break;
    case 3:
        pad_read_clamped_stick_us2(actor);
        moby_steer_heading_to_aim(actor);
        vehicle_update_speed_and_move(actor);
        nearby_typed_objects_notify(actor);
        snd_play_on_threshold_crossing();
        if (fast_dec_word_timer(g_hud_timer_b)) {
            STATE(actor) = 9;
            *(int *)((u8 *)vars + 0x60) = 10;
        }
        if (g_pad_held_flags & 32) {
            STATE(actor) = 9;
            *(int *)((u8 *)vars + 0x60) = 10;
        }
        if (g_hero.state.current != HERO_STATE_VISIBOMB || g_current_game_mode == 2) {
            ref_US2_L00_004010A0_00();
            STATE(actor) = 9;
            *(int *)((u8 *)vars + 0x60) = 0;
        }
        break;
    case 4:
        qcopy(&scratch.previous, ((Moby *)actor)->position);
        FastVecAdd(((Moby *)actor)->position, ((Moby *)actor)->position, vars);
        vec_add_object_direction_scaled(((Moby *)actor)->position, vars, 0.0061111115f);
        vec_transform_or_copy(((Moby *)actor)->position, ((Moby *)actor)->position);
        shop_trigger_current_state_effect(vars, vars);
        qcopy(&scratch.workspace.query.start, &scratch.previous);
        qcopy(&scratch.workspace.query.end, ((Moby *)actor)->position);
        qcopy(&scratch.workspace.query.velocity, vars);
        scratch.workspace.query.radius = 0.2f;
        scratch.workspace.query.friction = 0.85f;
        scratch.workspace.query.bounce = 0.75f;
        scratch.workspace.query.response = 1;
        scratch.workspace.query.object = actor;
        scratch.workspace.query.ignore = 0;
        scratch.workspace.query.ignore_count = 0;
        scratch.workspace.query.flags = 0;
        scratch.workspace.query.mask = 0;
        scratch.workspace.query.gravity = 0;
        hit = CollideSweptSphere(&scratch.workspace.query);
        qcopy(((Moby *)actor)->position, &scratch.workspace.query.end);
        qcopy(vars, &scratch.workspace.query.velocity);
        if (hit == 2) {
            if (weapon_get_group(scratch.workspace.query.surface) || scratch.workspace.query.surface == 12) {
                STATE(actor) = 9;
                *(int *)((u8 *)vars + 0x60) = 10;
            } else {
                STATE(actor) = 2;
                vec_clear_128(vars);
            }
        } else if (FastVecLength(vars) > 0.4f) {
            STATE(actor) = 9;
            *(int *)((u8 *)vars + 0x60) = 10;
        }
        break;
    case 9:
        STATE(actor) = 5;
        linked_object_activate_data();
        /* fall through */
    case 5:
        if (fast_dec_word_timer(vars + 0x60)) {
            PlayMobySound(1, 0, actor);
            vec_scale_to_length(&scratch.rotation, ((Moby *)actor)->rot_rows, 1.0f);
            part_spawn_blast_effect_moby(actor, ((Moby *)actor)->position, &scratch.rotation, ((Moby *)actor)->position[2]);
            STATE(actor) = 6;
            ((Moby *)actor)->flags |= 0x41;
            if (g_hero.state.current != HERO_STATE_VISIBOMB || g_current_game_mode == 2) {
                ref_US2_L00_004010A0_00();
                *(int *)((u8 *)vars + 0x60) = 0;
            } else
                *(int *)((u8 *)vars + 0x60) = g_ridden_vehicle_value;
            *(int *)((u8 *)vars + 0x64) = 0;
        }
        break;
    case 6:
        QueueRadialMobyImpacts(actor);
        *(float *)((u8 *)vars + 0x64) += g_ridden_vehicle_rate * 0.016666668f;
        if (fast_dec_word_timer(vars + 0x60) && !*(int *)((u8 *)vars + 0x68))
            STATE(actor) = 8;
        break;
    case 7:
        if (fast_dec_word_timer(vars + 0x60))
            STATE(actor) = 8;
        break;
    case 8:
        if (g_hero.state.current == HERO_STATE_VISIBOMB)
            hero_l00_set_move_state_us2(HERO_STATE_IDLE, 1);
        if (*(short *)(g_camera_state_ptr + 0x86) == 27)
            ref_US2_L00_004010A0_00();
        table_clear_entry_flag(update_handle);
        slot_free(*(int *)((u8 *)vars + 0x6C));
        slot_free(*(int *)((u8 *)vars + 0x70));
        slot_free(*(int *)((u8 *)vars + 0x74));
        g_hud_timer_b_state = 0;
        level_store_value_pair_us2(0, 0);
        DeleteMoby(actor);
        return;
    }
    if (STATE(actor) >= 2 && g_turret_target_moby[0]) {
        copy_matrix_rotation(scratch.workspace.attachment.transform, ((Moby *)actor)->rot_rows);
        mat_get_euler_angles(scratch.workspace.attachment.transform, &scratch.workspace.attachment.angles);
        moby_transform_point_and_rotation_by_parent(actor, g_turret_target_moby[0], ((Moby *)actor)->position,
                     &scratch.workspace.attachment.angles, ((Moby *)actor)->position,
                     &scratch.workspace.attachment.adjusted);
        euler_rotation_basis(((Moby *)actor)->rot_rows, &scratch.workspace.attachment.adjusted);
    }
    if ((unsigned int)(STATE(actor) - 2) < 2)
        vehicle_update_gun_aiming_us2(actor);
    gfx_register_final_draw_callback(part_draw_ring_effect_and_trail, actor);
    part_queue_ground_shadow(actor, g_ridden_vehicle_probe_radius);
}
