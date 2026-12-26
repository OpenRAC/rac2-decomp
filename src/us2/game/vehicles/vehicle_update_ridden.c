#include "include_asm.h"

#include "common.h"
#include "structs/ui_us2.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/collision.h"
typedef struct {
    Vec4f start, end, velocity;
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
        Vec4f angles, adjusted, transform[4];
    } attachment;
} UpdateWorkspace;
extern char g_vehicle_gravity_direction[] MACRO_ADDR;
extern CollisionHit g_collision_hit;
extern char g_coll_hit_normal[];
extern char *g_camera_state_ptr __attribute__((nosda));
extern UiState *g_ui[] MACRO_ADDR;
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
extern void gravity_get_dir_at_object(void *, void *, int);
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
extern int hud_draw_timer_b(void *);
extern void cam_call_helper(void);
extern void object_set_root_data_active(void);
extern void part_steer_effect_direction(int, void *, int);
extern void vec_transform_or_copy(void *, void *);
extern void shop_trigger_current_state_effect(void *, void *);
extern void vec_add_object_direction_scaled(void *, void *, float);
extern unsigned int stub_empty_8(int, int);
extern void cam_switch_to_camera_27(void *, void *, void *);
extern void anim_start_blended(void *, int, int, int);
extern int PlayMobySound(int, int, void *);
extern void pad_read_clamped_stick_us2(void *), moby_steer_heading_to_aim(void *), vehicle_update_speed_and_move(void *);
extern void moby_push_nearby_away(void *), snd_play_on_threshold_crossing(void);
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

/* Advances launch, grounded movement, falling and teardown states of a timed actor. */
/* Updates the ridden vehicle projectile: it launches, flies and lands, then runs its timed phases with guns, steering and a final blast before it is removed (v2.00 copy). */
void vehicle_update_ridden_us2(Moby *moby)
{
    /* The query and attachment transform use the same workspace in separate phases. */
    struct {
        Vec4f previous, ahead, behind;
        UpdateWorkspace workspace;
        Vec4f rotation;
    } scratch;
    char *vars = moby->pvars;
    int i, hit, action;
    float (*particles)[2];
    Hero *hero;

    if ((*(unsigned char *)((((char *)moby)) + 0x20)) >= 2)
    gravity_get_dir_at_object(moby, g_vehicle_gravity_direction, 1);
    else
    moby_get_facing_direction(((Moby *)moby)->position, g_vehicle_gravity_direction);
    FastVecScale(g_vehicle_gravity_direction, g_vehicle_gravity_direction, -1.0f);
    FastVecScale(&scratch.ahead, ((Moby *)moby)->rot_rows[2], g_ridden_vehicle_probe_lift);
    FastVecAdd(&scratch.ahead, ((Moby *)moby)->position, &scratch.ahead);
    FastVecScale(&scratch.behind, ((Moby *)moby)->rot_rows[2], -1.0f);
    FastVecAdd(&scratch.behind, ((Moby *)moby)->position, &scratch.behind);
    if (CollLine(&scratch.ahead, &scratch.behind, 2, moby, 0)) {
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
    switch ((*(unsigned char *)((((char *)moby)) + 0x20))) {
    case 0:
        (*(unsigned char *)((((char *)moby)) + 0x20)) = 1;
        *(int *)((u8 *)vars + 0x58) = 0;
        moby->scale = 0.00025f;
        moby->collision = 0;
        particles = g_ring_angle_table;
        for (i = 97; i >= 0; i--) {
            (*particles)[0] = math_random_angle();
            (*particles)[1] = math_random_signed_float_range(720.0f, 2160.0f) * 0.00029088825f;
            particles++;
        }
        update_timer = 1800;
        if (g_ui[0])
            level_store_value_pair_us2(0, hud_draw_timer_b);
        /* fall through */
    case 1:
        hero = &g_hero;
        action = hero->state.current;
        if (action == HERO_STATE_APPROACH_TARGET_POSE || g_current_game_mode == 2 || action == HERO_STATE_STAND_STILL || action == HERO_STATE_AT_TARGET_POSE ||
            action == HERO_STATE_BRAKE_AT_TARGET_POSITION || action == HERO_STATE_LEDGE_HANG_ENTRY || action == HERO_STATE_LEDGE_HANG || action == HERO_STATE_BOUNCE_JUMP || action == HERO_STATE_GRIND) {
            cam_call_helper();
            (*(unsigned char *)((((char *)moby)) + 0x20)) = 7;
            object_set_root_data_active();
            *(int *)((u8 *)vars + 0x60) = 0;
            break;
        }
        moby->scale += 0.01f;
        if (moby->scale > 0.023f)
            moby->scale = 0.023f;
        qcopy(&scratch.previous, ((Moby *)moby)->position);
        FastVecAdd(((Moby *)moby)->position, ((Moby *)moby)->position, vars);
        part_steer_effect_direction(g_vehicle_part_steer_effects[0], vars, 0);
        vec_transform_or_copy(((Moby *)moby)->position, ((Moby *)moby)->position);
        shop_trigger_current_state_effect(vars, vars);
        vec_add_object_direction_scaled(((Moby *)moby)->position, vars, 0.0030555557f);
        if (CollLine(&scratch.previous, ((Moby *)moby)->position, 0, moby, 0)) {
            CollisionHit *collision = &g_collision_hit;
            Moby *other = (char *)collision->moby;
            if (other && (other == hero->moby || other->oclass == MOBY_CLASS_SPIDERBOT_GLOVE))
                break;
            qcopy(((Moby *)moby)->position, (Vec4f *)&collision->point);
            ForceClaimNotice(6, 0, 1);
            stub_empty_8(28, 1);
            cam_switch_to_camera_27(((Moby *)moby)->position, ((Moby *)moby)->rot, moby);
            (*(unsigned char *)((((char *)moby)) + 0x20)) = 2;
            anim_start_blended(moby, 1, 0, 10);
            *(int *)&moby->anim_speed = 0;
        }
        break;
    case 2:
        (*(unsigned char *)((((char *)moby)) + 0x20)) = 3;
        PlayMobySound(2, 0, moby);
        if (g_hero.state.current != HERO_STATE_VISIBOMB || g_current_game_mode == 2) {
            cam_call_helper();
            (*(unsigned char *)((((char *)moby)) + 0x20)) = 9;
            *(int *)((u8 *)vars + 0x60) = 0;
        }
        break;
    case 3:
        pad_read_clamped_stick_us2(moby);
        moby_steer_heading_to_aim(moby);
        vehicle_update_speed_and_move(moby);
        moby_push_nearby_away(moby);
        snd_play_on_threshold_crossing();
        if (fast_dec_word_timer(g_hud_timer_b)) {
            (*(unsigned char *)((((char *)moby)) + 0x20)) = 9;
            *(int *)((u8 *)vars + 0x60) = 10;
        }
        if (g_pad_held_flags & 32) {
            (*(unsigned char *)((((char *)moby)) + 0x20)) = 9;
            *(int *)((u8 *)vars + 0x60) = 10;
        }
        if (g_hero.state.current != HERO_STATE_VISIBOMB || g_current_game_mode == 2) {
            cam_call_helper();
            (*(unsigned char *)((((char *)moby)) + 0x20)) = 9;
            *(int *)((u8 *)vars + 0x60) = 0;
        }
        break;
    case 4:
        qcopy(&scratch.previous, ((Moby *)moby)->position);
        FastVecAdd(((Moby *)moby)->position, ((Moby *)moby)->position, vars);
        vec_add_object_direction_scaled(((Moby *)moby)->position, vars, 0.0061111115f);
        vec_transform_or_copy(((Moby *)moby)->position, ((Moby *)moby)->position);
        shop_trigger_current_state_effect(vars, vars);
        qcopy(&scratch.workspace.query.start, &scratch.previous);
        qcopy(&scratch.workspace.query.end, ((Moby *)moby)->position);
        qcopy(&scratch.workspace.query.velocity, vars);
        scratch.workspace.query.radius = 0.2f;
        scratch.workspace.query.friction = 0.85f;
        scratch.workspace.query.bounce = 0.75f;
        scratch.workspace.query.response = 1;
        scratch.workspace.query.object = moby;
        scratch.workspace.query.ignore = 0;
        scratch.workspace.query.ignoreCount = 0;
        scratch.workspace.query.flags = 0;
        scratch.workspace.query.mask = 0;
        scratch.workspace.query.gravity = 0;
        hit = CollideSweptSphere(&scratch.workspace.query);
        qcopy(((Moby *)moby)->position, &scratch.workspace.query.end);
        qcopy(vars, &scratch.workspace.query.velocity);
        if (hit == 2) {
            if (weapon_get_group(scratch.workspace.query.surface) || scratch.workspace.query.surface == 12) {
                (*(unsigned char *)((((char *)moby)) + 0x20)) = 9;
                *(int *)((u8 *)vars + 0x60) = 10;
            } else {
                (*(unsigned char *)((((char *)moby)) + 0x20)) = 2;
                vec_clear_128(vars);
            }
        } else if (FastVecLength(vars) > 0.4f) {
            (*(unsigned char *)((((char *)moby)) + 0x20)) = 9;
            *(int *)((u8 *)vars + 0x60) = 10;
        }
        break;
    case 9:
        (*(unsigned char *)((((char *)moby)) + 0x20)) = 5;
        object_set_root_data_active();
        /* fall through */
    case 5:
        if (fast_dec_word_timer(vars + 0x60)) {
            PlayMobySound(1, 0, moby);
            vec_scale_to_length(&scratch.rotation, ((Moby *)moby)->rot_rows, 1.0f);
            part_spawn_blast_effect_moby(moby, ((Moby *)moby)->position, &scratch.rotation, moby->position[2]);
            (*(unsigned char *)((((char *)moby)) + 0x20)) = 6;
            moby->flags |= 0x41;
            if (g_hero.state.current != HERO_STATE_VISIBOMB || g_current_game_mode == 2) {
                cam_call_helper();
                *(int *)((u8 *)vars + 0x60) = 0;
            } else
                *(int *)((u8 *)vars + 0x60) = g_ridden_vehicle_value;
            *(int *)((u8 *)vars + 0x64) = 0;
        }
        break;
    case 6:
        QueueRadialMobyImpacts(moby);
        *(float *)((u8 *)vars + 0x64) += g_ridden_vehicle_rate * 0.016666668f;
        if (fast_dec_word_timer(vars + 0x60) && !*(int *)((u8 *)vars + 0x68))
            (*(unsigned char *)((((char *)moby)) + 0x20)) = 8;
        break;
    case 7:
        if (fast_dec_word_timer(vars + 0x60))
            (*(unsigned char *)((((char *)moby)) + 0x20)) = 8;
        break;
    case 8:
        if (g_hero.state.current == HERO_STATE_VISIBOMB)
            stub_empty_8(0, 1);
        if (*(short *)(g_camera_state_ptr + 0x86) == 27)
            cam_call_helper();
        table_clear_entry_flag(update_handle);
        slot_free(*(int *)((u8 *)vars + 0x6C));
        slot_free(*(int *)((u8 *)vars + 0x70));
        slot_free(*(int *)((u8 *)vars + 0x74));
        g_hud_timer_b_state = 0;
        level_store_value_pair_us2(0, 0);
        DeleteMoby(moby);
        return;
    }
    if ((*(unsigned char *)((((char *)moby)) + 0x20)) >= 2 && g_turret_target_moby[0]) {
        copy_matrix_rotation(scratch.workspace.attachment.transform, ((Moby *)moby)->rot_rows);
        mat_get_euler_angles(scratch.workspace.attachment.transform, &scratch.workspace.attachment.angles);
        moby_transform_point_and_rotation_by_parent(moby, g_turret_target_moby[0], ((Moby *)moby)->position,
                     &scratch.workspace.attachment.angles, ((Moby *)moby)->position,
                     &scratch.workspace.attachment.adjusted);
        euler_rotation_basis(((Moby *)moby)->rot_rows, &scratch.workspace.attachment.adjusted);
    }
    if ((unsigned int)((*(unsigned char *)((((char *)moby)) + 0x20)) - 2) < 2)
        vehicle_update_gun_aiming_us2(moby);
    gfx_register_final_draw_callback(part_draw_ring_effect_and_trail, moby);
    part_queue_ground_shadow(moby, g_ridden_vehicle_probe_radius);
}
