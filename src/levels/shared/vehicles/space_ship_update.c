/* func_L22_0039D708 needs its own unit: -G8 (sda reads), -frac2-qcopy with
 * -frac2-qcopy-barrier, -frac2-keep-block-order, -frac2-gcse-unsplit-edges,
 * -frac2-sticky-volatile-refs (case 3's a0 in the bc1f slot) and
 * -frac2-hazard-labels (two branches target the nop before a bc1f).
 * The one-pass `do { d = &scratch[0].q; } while (0);` before the 0x43 copy
 * keeps the addiu of sp+32 ahead of the reload, as retail's delay slot has it.
 */
#include "common.h"
#include "pvars/space_ship.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "enums/item_id.h"
typedef union { VecQuad q; float f[4]; unsigned char b[16]; unsigned short h[8]; } ScratchD708;
typedef struct { ScratchD708 rows[4]; } MatrixD708;
typedef struct { s32 count; s32 pad[3]; ScratchD708 points[1]; } PathD708;
typedef struct { s8 pad[0x2A0]; s32 paths[44]; } OwnerD708;
typedef struct {
    ScratchD708 direction;
    s32 owner, flags;
    u8 first, second;
    u16 objectId;
    float amount;
    s32 enabled;
    u32 opaque;
} QueryD708;
typedef union {
    MatrixD708 matrix;
    struct { QueryD708 query; ScratchD708 direction; } query_view;
} FirstD708;
#define NULL ((void *)0)

extern void STUB_printf(void *, ...);
extern void * cam_moby_create(void *, int, int, int, void *, void *, void *, int, float, float);
extern void FadeToBlack(int);
extern int fast_dec_word_timer(void *);
extern int FastDecTimer(int);
extern float math_fabs(float);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void FastVecScale(void *, void *, float);
extern float FastVecDot(void *, void *);
extern void FastVecCross(void *, void *, void *);
extern float FastVecLength(void *);
extern float fast_vec_dist(void *, void *);
extern float vec_distance_xy(void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void matrix_mul_vec3(void *, void *, void *);
extern float FastCos(float);
extern float FastSin(float);
extern float fast_arc_tan(float, float);
extern void euler_rotation_basis(void *, void *);
extern float FastAddRotations(float, float);
extern float fast_subtract_rotations(float, float);
extern float FastDiffRots(float, float);
extern void level_store_value_pair(int, int);
extern void level_set_dependent_value(void);
extern void DeleteMoby(void *);
extern float moby_get_anim_value(void *);
extern void func_002A05A8(void *);
extern void func_002A0F48(void *);
extern void SetDeathBits(void *, int, int);
extern void anim_start_blended(void *, int, int, int);
extern void moby_set_state(void *, int, int);
extern int math_random_int_below(int);
extern int math_random_int_range(int, int);
extern float math_random_float_range(float, float);
extern void vec_random_direction(void *, float, float);
extern float MobySpringTurn(void *, void *, float, float, float, float);
extern float moby_turn_toward_position(void *, void *, void *, float, float, float);
extern int moby_move_over_ground(void *, void *, void *, float, float, float, float, int);
extern int moby_count_group_not_in_state(int, int);
extern float coll_probe_ground_height_below(void *, int, float);
extern void part_init_effect_record(void *, int, int, float);
extern void make_hit_descriptor(int, int, int, float, int);
extern int coll_sweep_from_object(int, int, int, float, float, float, int, int, int);
extern int coll_test_hit_at_bone(void *, int, float, float, int, float, int, int, int);
extern void QueueMobyImpact(void *, void *);
extern void * moby_get_hit(void *, int, int);
extern float math_spring_float_to_goal(int, int, float, float, float, float);
extern float vec_spring_to_target(int, int, int, float, float, float);
extern float math_step_value_toward_target(void *, void *, float, float, float, float);
extern void mat_get_euler_angles(void *, void *);
extern void part_spawn_explosion_with_sparks(void *, void *, float, float, int);
extern int math_is_value_within_step(void *, float);
extern void moby_update_eased_node(void *, void *, int, float, float);
extern void vec_build_spherical_offset(int, float, float, float);
extern void moby_copy_joint_transform_to_object(void *, void *, int, int);
extern float gravity_get_center_distance(void *);
extern void value_set_entry_by_index(int, int);
extern int moby_dispatch_action_by_kind(void *, void *);
extern int flag_set_first_pending(void *);
extern int flag_set_second_pending(void *);
extern int flag_is_third_pending_set(void *);
extern int moby_turn_toward_target_and_step(void *, void *, float);
extern int moby_step_controller(void *, void *, float);
extern void moby_set_controller_speed_limits(void *, float, float, float, float);
extern int path_follow_nodes(void *, int);
extern int path_set_follower_nodes(void *, void *, int, int);
extern int CollLine(void *, void *, int, void *, void *);
extern int PlayMobySound(int, int, void *);
extern int snd_play_from_global_bank(int, int, void *);
extern int game_is_id_in_list(int);
extern void * SpawnExplosion(void *, int, int, int, int, int, int, int, float, float, int, int, int, int);
extern void object_copy_vector_to_selected(void *);
extern void cam_set_state_rotation(void *);
extern void SetCamera5Pose(void *, void *, int, int, int);
extern void cancel_hero_item_animation(void);
extern int actuator_play_pattern(int);
extern void release_moby_animation_slot(void *, void *);
extern void moby_set_flag_bit(void *, int);
extern int snd_start_in_slot(int, int, int);
extern int moby_l01_turn_toward_target(void *, void *);
extern void part_queue_moby_for_glow(void *, int, void *);
extern float moby_measure_step_angle(void *, void *, void *);
extern int moby_check_target_point_from_offset(void *, void *);
extern int moby_aim_at_target_offset(void *, void *);
extern u8 *moby_find_linked_object(void *);
extern void moby_store_position_private(void *, void *);
extern int moby_call_helper_with_blocks(void *);
extern int joba_enemy_apply_source_damage(void *);
extern int tribesman_turn_toward_point(void *, void *, float, float, float, float);
extern void tribesman_rearm_guard_nodes(void *);
extern int hero_l22_set_move_state(int, int);
extern void math_steer_along_direction(void *, void *, void *, void *, float, float, float);
extern void moby_update_timed(void *);
extern void arena_push_point_out(void *, float);
extern void table_decrement_timer(void);
extern void lane_store_nearest_point_as_current(void *, int);
extern void lane_find_nearest_point(void *, void *, void *, int);
extern void orbit_update(void *, int, int, int, int, float);
extern void space_ship_run_attached_part_effect(void *, int, int, int, int);
extern int list_has_key(int, int);
extern void lane_find_point_ahead_of_ship(void *);
extern int space_ship_is_aligned_with_target(void *);
extern void keyed_object_place(void *, void *, int);
extern void player_slot_clear_object(int);
extern void * effect_create_attached(void *, void *);
extern void space_ship_init_and_update(s8 *);
extern void WalkPathUpdate(s8 *);
extern s32 WalkPathIsClear(s8 *, s8 *, VecQuad *);
extern void WalkPathPickNext(s8 *, s32, s32, f32);
extern void pickup_update_spawned(s8 *);
extern s32 pickup_find_nearest_needed(s8 *, VecQuad *);
extern void space_ship_align_parts_at_end(s8 *);
extern void space_ship_pick_next_lane_to_check(s8 *);
extern void space_ship_tilt_attached_part(s8 *);
extern void part_spray_thruster(s8 *, s32, s32);
extern void stat_restore_random(s8 *);
extern void part_spawn_scatter(s32, s32, s32, f32);
extern s32 g_pad_held_flags __attribute__((nosda));
extern s8 g_space_ship_flag __attribute__((nosda));
extern unsigned char g_item_enabled_flags[] MACRO_ADDR;
extern s32 g_hero_l22_mode_state MACRO_ADDR;
extern s32 g_trigger_event_flag MACRO_ADDR;
extern void * g_space_ship_target_moby __attribute__((sda));
extern s32 g_space_ship_init_flag __attribute__((sda));
extern s32 g_space_ship_difficulty __attribute__((sda));
extern f32 g_space_ship_scale __attribute__((sda));
extern s32 g_space_ship_fade_time __attribute__((sda));
extern s32 g_space_ship_sound_a __attribute__((sda));
extern s32 g_space_ship_sound_b __attribute__((sda));
extern s32 g_space_ship_timer __attribute__((sda));
extern f32 g_space_ship_float_param_a __attribute__((sda));
extern f32 g_space_ship_float_param_b __attribute__((sda));
extern s32 g_space_ship_pending_flag __attribute__((sda));
extern s32 g_space_ship_state_default __attribute__((sda));
extern f32 g_space_ship_reach __attribute__((sda));
extern f32 g_space_ship_trigger_distance __attribute__((sda));
extern s32 g_space_ship_value_max __attribute__((sda));
extern s32 g_space_ship_value_min __attribute__((sda));
extern s32 g_space_ship_blended_value __attribute__((sda));
extern f32 g_space_ship_scatter_param __attribute__((sda));
extern f32 g_space_ship_random_dir_a __attribute__((sda));
extern f32 g_space_ship_random_dir_b __attribute__((sda));
extern f32 g_space_ship_z_scale __attribute__((sda));
extern s32 g_space_ship_active_flag __attribute__((sda));
extern s32 g_space_ship_saved_word __attribute__((sda));
extern f32 g_orbit_param_e __attribute__((sda));
extern f32 g_orbit_param_f __attribute__((sda));
extern f32 g_space_ship_speed_limit_a __attribute__((sda));
extern f32 g_space_ship_speed_limit_b __attribute__((sda));
extern f32 g_space_ship_orbit_arg __attribute__((sda));
extern f32 g_space_ship_threshold __attribute__((sda));
extern f32 g_space_ship_anim_max __attribute__((sda));
extern f32 g_space_ship_anim_min __attribute__((sda));
extern f32 g_space_ship_move_length __attribute__((sda));
extern f32 g_space_ship_steer_param_a __attribute__((sda));
extern f32 g_space_ship_steer_param_b __attribute__((sda));
extern void * g_trigger_event_list_head MACRO_ADDR;
extern s16 g_space_ship_mode MACRO_ADDR;
extern f32 g_space_ship_param_x MACRO_ADDR;
extern f32 g_space_ship_param_y MACRO_ADDR;
extern f32 g_space_ship_param_z MACRO_ADDR;
extern f32 g_space_ship_param_w MACRO_ADDR;
extern f32 g_planet_radius MACRO_ADDR;
extern s32 g_space_ship_max_health MACRO_ADDR;
extern f32 g_space_ship_speed_param MACRO_ADDR;
extern s32 g_space_ship_boost_timer MACRO_ADDR;
extern void * g_space_ship_pickup_slots MACRO_ADDR;
extern unsigned char g_camera_l22_position[];
extern unsigned char g_space_ship_scratch_vectors[];
extern VecQuad g_spawn_point __attribute__((nosda));
extern s8 *g_ship_path_table[];
extern s32 g_ship_model_marker __attribute__((nosda));

/* Updates the player's ship (moby class 3595) every frame in the space combat level. It handles the intro and end scenes, steering, weapons and the parts attached to the ship. */
void space_ship_update(Moby *moby) {
    /* The two matrices and the collision record reuse these eight vectors.
     * Component stores must address their vectors, not unrelated scalar locals. */
    union {
        ScratchD708 vectors[8];
        struct { FirstD708 first; MatrixD708 second; } pair;
        struct { ScratchD708 rotation; MatrixD708 basis; } shifted;
        struct { MatrixD708 basis; ScratchD708 rotation; QueryD708 query; } collision;
    } workspace;
#define scratch workspace.vectors
    ScratchD708 hero_probe_start;
    ScratchD708 side_probe_start;
    s32 eased_value;
    f32 surface_height;
    s32 turn_back;
    s32 **part_debris;
    s32 **ship_debris;
    f32 health;
    f32 flt2;
    f32 flt3;
    f32 wreck_height;
    f32 angle_to_hero;
    f32 flt6;
    f32 flt7;
    f32 range_value;
    f32 hero_distance_firing;
    f32 hero_distance_strafing;
    f32 hero_distance_attacking;
    f32 low_health_threshold;
    f32 side_offset;
    f32 negative_side_offset;
    f32 flt15;
    f32 range_error;
    f32 flt17;
    VecQuad *lane_target;
    VecQuad *hero_position;
    VecQuad *vec3;
    VecQuad *vec4;
    VecQuad *vec5;
    VecQuad *vec6;
    VecQuad offset_quad;
    u8 *base9;
    u8 *base10;
    f32 anim_frame;
    void *hit;
    s32 attack_mode_now;
    f32 velocity_length;
    s32 saved_word;
    Hero *hero_state;
    Hero *hero_state_end;
    s32 stepped_point;
    f32 point_distance;
    s16 previous_range_side;
    s16 reload_attack_mode;
    s32 val4;
    s16 val5;
    s16 val6;
    s16 val7;
    s32 *ptr3;
    s32 val8;
    s32 debris_part;
    s32 val10;
    s32 swept_part;
    s32 firing_part;
    s32 timed_part;
    s32 attack_part;
    s32 tracking_part;
    s32 health_int;
    s32 gun_count;
    s32 facing_hero;
    s32 crash_frame;
    s32 special_count;
    s32 action_flags;
    s32 half_fade_time;
    s32 byte95_low;
    s32 hidden_part;
    s32 point_count;
    s8 **paths;
    s32 val26;
    s32 val27;
    s32 val28;
    s32 val29;
    s32 val30;
    s32 val31;
    s32 val32;
    s32 val33;
    s32 pick_mode;
    s8 *approach_target;
    s32 use_gun_attack;
    s32 part_debris_index;
    s32 ship_debris_index;
    s32 use_special_attack;
    s32 previous_point;
    s32 next_point;
    s32 val41;
    s32 val42;
    s8 *ptr4;
    s8 *ship_position;
    s8 *ptr5;
    s8 *ship_up;
    u16 damage_phase;
    u16 frames_in_state;
    u16 attack_mode_raw;
    u16 val46;
    u16 val47;
    u16 late_frames;
    u16 range_side;
    u16 val50;
    u8 ship_anim;
    u8 ship_state;
    s32 byte95;
    u8 byte95_case;
    s32 attack_anim;
    u8 move_anim;
    u8 attack_part_anim;
    u8 tracking_part_anim;
    void *third_part;
    void *wreck_effect;
    void *second_part;
    void *wreck_part;
    void *falling_part;
    void *ptr12;
    void *attached_effect;
    void *lane_path;
    void *ship_surface_point;
    void *approach_point;
    void *approach_point_now;
    void *hero_surface_point;
    void *damage_hit;
    Hero *hero;
    void *probe_axis_a;
    void *probe_axis_b;
    SpaceShipVars *vars;
    void *target_vars;
    void *end_effect;
    void *exploded_part;
    void *ptr25;
    void *listed_moby;
    void *other_moby;

    /* Before the fight starts: wait for, or set off, the intro using the moby of class 3950. */
    if (g_space_ship_init_flag == 0) {
        g_pad_held_flags = 0;
        if ((g_space_ship_target_moby == NULL) && (g_hero_l22_mode_state != 2) && ((*(u8 *)((s8 *)(moby) + 0x20)) == 0)) {
            for (listed_moby = g_trigger_event_list_head; listed_moby != NULL; listed_moby = (*(void **)((s8 *)(listed_moby) + 0x28))) {
                if ((*(s16 *)((s8 *)(listed_moby) + 0xAA)) == 0xF6E /* moby class 3950 */) {
                    g_space_ship_target_moby = listed_moby;
                    (*(u8 *)((s8 *)(listed_moby) + 0x30)) = 0xFF;
                    target_vars = (*(void **)((s8 *)(g_space_ship_target_moby) + 0x68));
                    (*(s8 *)((s8 *)(target_vars) + 8)) = 0;
                    (*(s8 *)((s8 *)(target_vars) + 0xA)) = 0;
                    (*(s8 *)((s8 *)(target_vars) + 0xC)) = -1;
                }
            }
            (*(s8 *)((s8 *)((*(void **)((s8 *)(g_space_ship_target_moby) + 0x68))) + 8)) = 0;
            moby_set_flag_bit(g_space_ship_target_moby, 1);
            moby_set_state(moby, 0x27, 0xB);
            FadeToBlack(0);
            (*(u16 *)((s8 *)(moby) + 0x34)) = (u16) ((*(u16 *)((s8 *)(moby) + 0x34)) | 0x41);
            return;
        }
        if ((*(u8 *)((s8 *)(moby) + 0x20)) == 0x27) {
            for (other_moby = g_trigger_event_list_head; other_moby != NULL; other_moby = (*(void **)((s8 *)(other_moby) + 0x28))) {
                if ((*(s16 *)((s8 *)(other_moby) + 0xAA)) == 0xF6E /* moby class 3950 */) {
                    return;
                }
            }
            g_space_ship_target_moby = NULL;
            g_space_ship_init_flag = 1;
            moby_set_state(moby, 0, -1);
            (*(u16 *)((s8 *)(moby) + 0x34)) = (u16) ((*(u16 *)((s8 *)(moby) + 0x34)) & 0xFFBE);
            return;
        }
    }
    {
        vars = (*(void **)((s8 *)(moby) + 0x68));
        fast_dec_word_timer(&g_space_ship_boost_timer);
        if (g_space_ship_boost_timer != 0) {
            (*(u8 *)((s8 *)(moby) + 0xA8)) = 0xFF;
        }
        damage_hit = moby_get_hit(moby, 0x30000, 1);
        space_ship_init_and_update(moby);
        if (g_space_ship_timer >= 0xC9) {
            space_ship_align_parts_at_end(moby);
        } else {
            if (g_space_ship_timer == 0) {
                g_space_ship_difficulty += 1;
            }
            if ((*(u8 *)((s8 *)(moby) + 0x20)) != 0) {
                {
                    f32 x = (vars->unk_330);
                    f32 y = (vars->unk_334);
                    f32 z = (vars->unk_338);
                    f32 w = (vars->unk_33C);
                    g_space_ship_param_x = x;
                    g_space_ship_param_y = y;
                    g_space_ship_param_z = z;
                    g_space_ship_param_w = w;
                }
                space_ship_pick_next_lane_to_check(moby);
                if (g_space_ship_pending_flag != 0) {
                    vec_scale_to_length(&scratch[3].q, moby->rot_rows, -10.0f);
                    scratch[3].f[3] = HIT_PUSH_MARK;
                    make_hit_descriptor((s32) &workspace.pair.first.query_view.query, (s32)g_hero.moby, 0x10000, 20.0f, (s32) &scratch[3].q);
                    QueueMobyImpact(moby, &workspace.pair.first.query_view.query);
                    g_space_ship_pending_flag = 0;
                }
            }
            health_int = (s32) (vars->info.health);
            g_space_ship_active_flag = 0;
            (vars->unk_41C) = (health_int < ((s32) (g_space_ship_max_health * 2) / 3)) && (((s32) g_space_ship_max_health / 6) < health_int);
            if ((damage_hit != NULL) && ((*(s32 *)((s8 *)(damage_hit) + 0x20)) != (s32)g_hero.moby)) {
                (vars->unk_4EC) = 0;
            }
            if (((u32) ((*(u8 *)((s8 *)(moby) + 0x95)) - 4) < 2U) && (((u32) ((*(u8 *)((s8 *)(moby) + 0x43)) - 0xB) < 2U) == 0)) {
                facing_hero = moby_check_target_point_from_offset(moby, (VecQuad *)&g_hero.motion);
                (vars->facing_hero) = facing_hero;
            } else {
                FastVecSub(&scratch[0].q, (VecQuad *)g_hero.motion.pos, moby->position);
                angle_to_hero = moby_measure_step_angle(moby, &scratch[0].q, NULL);
                (vars->unk_3D4) = 0;
                (vars->facing_hero) = 0;
                if (angle_to_hero <= 0.7853982f) {
                    (vars->facing_hero) = 1;
                }
                if (angle_to_hero <= 1.0471976f) {
                    (vars->unk_3D4) = 1;
                }
            }
            if ((damage_hit != NULL) && ((vars->facing_hero) == 0)) {
                (vars->unk_350) = 0;
            }
            hero_position = (VecQuad *)&g_hero.motion;
            hero_surface_point = ((void *)vars->unk_3F0);
            (*(VecQuad *)vars->unk_3F0) = (VecQuad) (*(VecQuad *)((s8 *)(hero_position) + 0));
            ship_surface_point = ((void *)vars->unk_400);
            arena_push_point_out(hero_surface_point, 0.0f);
            (*(VecQuad *)vars->unk_400) = *(VecQuad *)moby->position;
            arena_push_point_out(ship_surface_point, 0.0f);
            (vars->unk_410) = gravity_get_center_distance(moby->position);
            (vars->unk_414) = gravity_get_center_distance((*(s32 *)((s8 *)(hero_position) + 0x2210)) + 0x10);
            (vars->flt) = fast_vec_dist(hero_position, moby->position);
            (vars->range) = fast_vec_dist(hero_surface_point, ship_surface_point);
            if ((vars->flt) < 50.0f) {
                (vars->unk_3D8) = WalkPathIsClear(moby, moby->position, hero_position);
            } else {
                (vars->unk_3D8) = 0;
            }
            if ((vars->unk_344) != 0) {
                hero_state = &g_hero;
                hero_state->invulnerable_frames = 0x7D00;
                moby_set_state(moby, 0x26, 0xA);
                hero_state->state.current = HERO_STATE_IDLE;
                cancel_hero_item_animation();
                release_moby_animation_slot(hero_state->moby, &hero_state->vehicle_hp);
                hero_state->unk_187C = 0;
                hero_l22_set_move_state(HERO_STATE_IDLE, 1);
                (vars->unk_344) = 0;
            }
            damage_phase = (*(u16 *)&vars->unk_41E);
            if (((vars->unk_41E) == 0) && ((vars->info.health) < (f32) ((s32) (g_space_ship_max_health * 2) / 3)) && ((vars->unk_468) == 0)) {
                (vars->unk_41E) = 1;
                g_space_ship_mode = 1;
                g_space_ship_active_flag = 1;
                (vars->unk_468) = 1;
            } else if (((s16) damage_phase == 1) && ((vars->info.health) < (f32) ((s32) g_space_ship_max_health / 3)) && ((vars->unk_46A) == 0)) {
                saved_word = g_space_ship_saved_word;
                (vars->unk_41E) = 2;
                g_space_ship_mode = 2;
                {
                    s32 one = (s16) damage_phase;
                    g_space_ship_active_flag = one;
                    (vars->unk_464) = saved_word;
                    (vars->unk_46A) = one;
                }
            }
            swept_part = (vars->child);
            coll_sweep_from_object(swept_part, swept_part + 0x10, 0x04000000, 5.4f, 1.0f, 1.0f, 0, 1, 0);
            /* Behaviour is chosen in two steps: first on the byte at +0x95, then on the ship's
               state. */
            byte95_case = (*(u8 *)((s8 *)(moby) + 0x95));
            switch (byte95_case) {                    /* switch 1 */
            case 0:                                 /* switch 1 */
                if (((vars->flt) < 35.0f) && ((vars->unk_3D4) != 0) && ((vars->unk_3D8) != 0)) {
                    if (((vars->unk_418) != 0) && ((*(u8 *)((s8 *)(moby) + 0x20)) != 0xF)) {
                        moby_set_state(moby, 6, 4);
                    } else if (((vars->unk_464) != 0) && ((vars->unk_41E) == 2)) {
                        moby_set_state(moby, 0x13, 9);
                    } else if ((vars->unk_41C) == 0) {
                        if (((*(s32 *)((s8 *)(g_space_ship_pickup_slots) + 0xC)) != 0) || ((*(s32 *)((s8 *)(g_space_ship_pickup_slots) + 8)) != 0)) {
                            moby_set_state(moby, 0x1D, 3);
                        } else if (math_random_int_below(2) == 0) {
                            moby_set_state(moby, 0x12, 9);
                        } else if ((vars->unk_41E) == 0) {
                            moby_set_state(moby, 0x1C, 3);
                        } else {
                            moby_set_state(moby, 0x12, 9);
                        }
                    } else if ((vars->info.health) <= (f32) ((s32) g_space_ship_max_health / 6)) {
                        moby_set_state(moby, 0x12, 9);
                    } else if (((vars->unk_32A) / 2 < (*(s32 *)((s8 *)(g_space_ship_pickup_slots) + 0xC))) || ((vars->unk_32E) / 2 < (*(s32 *)((s8 *)(g_space_ship_pickup_slots) + 8)))) {
                        moby_set_state(moby, 0x1D, 3);
                    } else if ((math_random_int_below(2) == 0) && (((*(s32 *)((s8 *)(g_space_ship_pickup_slots) + 0xC)) != 0) || ((*(s32 *)((s8 *)(g_space_ship_pickup_slots) + 8)) != 0))) {
                        moby_set_state(moby, 0x1D, 3);
                    } else if ((math_random_int_below(2) != 0) && ((vars->unk_41E) == 0)) {
                        moby_set_state(moby, 0x1C, 3);
                    } else if ((vars->flt) < 55.0f) {
                        moby_set_state(moby, 0x12, 9);
                    }
                }
                break;
            case 9:                                 /* switch 1 */
                if (((u16) (*(u16 *)((s8 *)(moby) + 0x96)) >= 0x2EU) && (space_ship_is_aligned_with_target(moby) != 0)) {
                    if (((vars->unk_41E) != 2) || ((vars->unk_464) == 0)) {
                        orbit_update(moby, 0xD, 0, 4, 3, g_space_ship_orbit_arg);
                        moby_set_state(moby, 0x1F, 4);
                    }
                }
                break;
            case 3:                                 /* switch 1 */
                if ((vars->unk_418) != 0) {
                    moby_set_state(moby, 6, 4);
                } else if ((vars->info.health) <= (f32) ((s32) g_space_ship_max_health / 6)) {
                    moby_set_state(moby, 0x12, 9);
                }
                break;
            case 4:                                 /* switch 1 */
                if ((vars->unk_418) != 0) {
                    moby_set_state(moby, 6, 4);
                } else if ((((vars->unk_464) != 0) && ((vars->unk_41E) == 2))
                        || ((vars->info.health) <= (f32) ((s32) g_space_ship_max_health / 6))
                        || ((g_hero.air_frames >= 0x15) && ((*(u8 *)((s8 *)(moby) + 0x20)) == 0x1E))) {
                    moby_set_state(moby, 0x12, 9);
                }
                break;
            case 6:                                 /* switch 1 */
                if ((vars->unk_418) == 0) {
                    moby_set_state(moby, 0x1E, 4);
                }
                break;
            case 5:                                 /* switch 1 */
                part_spray_thruster(moby, 2, 1);
                part_spray_thruster(moby, 3, 0);
                break;
            case 8:                                 /* switch 1 */
                velocity_length = FastVecLength(((VecQuad *)vars->reaction.velocity));
                if (velocity_length > 0.0f) {
                    offset_quad = 0;
                    if ((vars->unk_410) < g_planet_radius) {
                        arena_push_point_out(moby->position, 0.0f);
                        offset_quad = 0;
                    }
                    scratch[2].q = offset_quad;
                    scratch[2].f[2] = (vars->reaction.height);
                    offset_quad = scratch[2].q;
                    scratch[1].q = offset_quad;
                    matrix_mul_vec3(&scratch[1].q, &scratch[1].q, moby->rot_rows);
                    FastVecAdd(&scratch[1].q, &scratch[1].q, moby->position);
                    vec_scale_to_length(&scratch[0].q, ((VecQuad *)vars->reaction.velocity), 4.0f);
                    FastVecAdd(&scratch[1].q, &scratch[1].q, &scratch[0].q);
                    coll_sweep_from_object((s32) moby, (s32) &scratch[1].q, 0x90000, 5.0f, 100.0f, 0.0f, 0, 1, 0);
                }
                if (flag_set_second_pending(moby) != 0) {
                    (vars->info.hit_timer) = 0x1E;
                    if (damage_hit != NULL) {
                        if ((FastVecLength(((VecQuad *)vars->reaction.velocity)) > 0.0f) && (((vars->info.health) - (*(f32 *)((s8 *)(damage_hit) + 0x2C))) <= 0.0f)) {
                            vec_scale_to_length(((VecQuad *)vars->reaction.velocity), ((VecQuad *)vars->reaction.velocity), 0.6f);
                        }
                        if ((*(f32 *)((s8 *)(damage_hit) + 0x2C)) == 50.0f) {
                            snd_start_in_slot(0x13, 0, 0);
                        }
                        if (((*(u8 *)((s8 *)((s32)g_hero.moby) + 0x43)) == 4) && ((*(s32 *)((s8 *)(damage_hit) + 0x20)) == (s32)g_hero.moby)) {
                            FastVecSub(&scratch[0].q, vars->unk_400, vars->unk_3F0);
                            vec_scale_to_length(((VecQuad *)vars->reaction.velocity), &scratch[0].q, g_space_ship_move_length);
                            SpawnExplosion((vars->child) + 0x10, 1, 0xA, 0xA, 0xA, 0x14, 0x32, 0, 1.2f, 20.0f, 0, 1, 0, 0);
                        }
                    }
                    orbit_update(moby, (s32) (*(u8 *)((s8 *)(moby) + 0x43)), 0, 4, 2, 1.0f);
                    anim_start_blended(vars->wreck_part, 6, 0, 4);
                    (*(f32 *)((s8 *)((vars->child)) + 0x48)) = 0.9f;
                    (*(f32 *)((s8 *)(moby) + 0x48)) = 0.9f;
                    ship_anim = (*(u8 *)((s8 *)(moby) + 0x43));
                    if ((ship_anim == 4) || (ship_anim == 8)) {
                        player_slot_clear_object((s32) moby);
                    }
                } else if (((*(u8 *)((s8 *)(vars->wreck_part) + 0x60)) & 2) && (math_random_int_below(3) == 0)) {
                    anim_start_blended(vars->wreck_part, 7, 0, 4);
                }
                if ((vars->unk_43A) == 0) {
                    (vars->unk_350) = 0;
                }
                (vars->unk_3E4) = (vars->unk_3E8) = 0.0f;
                action_flags = moby_dispatch_action_by_kind(moby, &vars->reaction.fade.timer);
                if (action_flags & 1) {
                    (vars->unk_344) = 1;
                } else if (action_flags & 2) {
                    (vars->unk_37C) = 0xF0;
                    moby_set_state(moby, 5, 0);
                    orbit_update(moby, 0, 0, 4, 3, 1.0f);
                }
                goto block_184;
            case 10:                                /* switch 1 */
                hero_state_end = &g_hero;
                hero_state_end->move_lock_timer = 0xA;
                end_effect = (vars->end_effect);
                (*(u16 *)((s8 *)(end_effect) + 0x34)) = (u16) ((*(u16 *)((s8 *)(end_effect) + 0x34)) | 0x41);
                if (flag_set_first_pending(moby) != 0) {
                    if (((vars->unk_4EC) != 0) && (g_item_enabled_flags[ITEM_LEVITATOR] == 0)) {
                        g_item_enabled_flags[ITEM_LEVITATOR] = 1;
                        snd_play_from_global_bank(1, 0, NULL);
                        value_set_entry_by_index(0x1233, -1);
                        g_trigger_event_flag = 1;
                    }
                    FadeToBlack(g_space_ship_fade_time);
                    goto block_183;
                }
                frames_in_state = (*(u16 *)((s8 *)(moby) + 0x96));
                half_fade_time = (s32) g_space_ship_fade_time / 2;
                if (half_fade_time < (s32) frames_in_state) {
                    if ((math_is_value_within_step(moby, 27.0f) != 0) && (((*(u16 *)((s8 *)(moby) + 0x34)) ^ 1) & 1) && ((((s32) g_space_ship_fade_time / 2) - 4) < (s32) (*(u16 *)((s8 *)(moby) + 0x96)))) {
                        coll_sweep_from_object((s32) moby, (s32) moby->position, 0x90000, 25.0f, 100.0f, 0.0f, 0, 1, 0);
                        moby_aim_at_target_offset(moby, &hero_state_end->motion);

                        SetDeathBits(moby, 0, 3);
                        part_spawn_explosion_with_sparks(moby, moby->position, 2.0f, 7.0f, -1);
                        for (part_debris_index = 0; part_debris_index < 5; part_debris_index++) {
                            vec_random_direction(&scratch[0].q, g_space_ship_random_dir_a * 0.016666668f, g_space_ship_random_dir_b * 0.016666668f);
                            scratch[0].f[2] = math_fabs(scratch[0].f[2]) * g_space_ship_z_scale;
                            matrix_mul_vec3(&scratch[0].q, &scratch[0].q, (vars->child) + 0xC0);
                            debris_part = (vars->child);
                            part_debris = cam_moby_create((void *) debris_part, 1, (s32) (*(s16 *)((s8 *)(debris_part) + 0xAA)), part_debris_index, debris_part + 0x10, debris_part + 0xF0, &scratch[0].q, 0xFF, 30.0f, 15.0f);
                            *(s32 **)((s8 *)part_debris + 0x64) = &g_ship_model_marker;
                        }
                        for (ship_debris_index = 0; ship_debris_index < 2; ship_debris_index++) {
                            vec_random_direction(&scratch[0].q, g_space_ship_random_dir_a * 0.016666668f, g_space_ship_random_dir_b * 0.016666668f);
                            scratch[0].f[2] = math_fabs(scratch[0].f[2]) * g_space_ship_z_scale;
                            matrix_mul_vec3(&scratch[0].q, &scratch[0].q, ((void *) moby->rot_rows));
                            ship_debris = cam_moby_create(moby, 1, (s32) (*(s16 *)((s8 *)(moby) + 0xAA)), ship_debris_index, moby->position, ((void *) moby->rot), &scratch[0].q, 0xFF, 30.0f, 15.0f);
                            *(s32 **)((s8 *)ship_debris + 0x64) = &g_ship_model_marker;
                        }
                        SpawnExplosion((vars->child) + 0x10, 0, 0x73, 0x50, 0x46, 0x4E, 0x4B, 1, 7.5f, 20.0f, 1, 1, 0, 0);
                        SpawnExplosion(moby->position, 1, 0x2D, 0x28, 0x28, 0x28, 0x3A, 1, 3.0f, 20.0f, 1, 1, 0, 0);
                        (*(u16 *)((s8 *)(moby) + 0x34)) = (u16) ((*(u16 *)((s8 *)(moby) + 0x34)) | 0x41);
                        wreck_effect = (vars->end_effect);
                        (*(u16 *)((s8 *)(wreck_effect) + 0x34)) = (u16) ((*(u16 *)((s8 *)(wreck_effect) + 0x34)) | 0x41);
                        hidden_part = (vars->child);
                        (*(u16 *)((s8 *)(hidden_part) + 0x34)) = (u16) ((*(u16 *)((s8 *)(hidden_part) + 0x34)) | 0x41);
                        second_part = (vars->second_part);
                        (*(u16 *)((s8 *)(second_part) + 0x34)) = (u16) ((*(u16 *)((s8 *)(second_part) + 0x34)) | 0x41);
                        wreck_part = vars->wreck_part;
                        (*(VecQuad *)((s8 *)(wreck_part) + 0x10)) = *(VecQuad *)moby->position;
                        anim_start_blended(wreck_part, 6, 0, 4);
                        {
                            f32 v = g_space_ship_float_param_a;
                            (*(f32 *)((s8 *)(vars->wreck_part) + 0x48)) = 3.2f;
                            g_space_ship_speed_param = v;
                            arena_push_point_out(vars->wreck_part + 0x10, v);
                        }
                        goto block_183;
                    }
                    late_frames = (*(u16 *)((s8 *)(moby) + 0x96));
                    if (late_frames >= 0x169U) {
                        DeleteMoby((vars->end_effect));
                        (vars->end_effect) = NULL;
                        DeleteMoby((void *) (vars->child));
                        (vars->child) = 0;
                        DeleteMoby((vars->second_part));
                        (vars->second_part) = NULL;
                        DeleteMoby(vars->wreck_part);
                        vars->wreck_part = NULL;
                        level_store_value_pair(0, 0);
                        g_space_ship_flag = 1;
                        level_set_dependent_value();
                        DeleteMoby(moby);
                        return;
                    } else {
                        if ((late_frames >= 0x105U) && ((*(u16 *)((s8 *)(moby) + 0x34)) & 1) && (falling_part = vars->wreck_part, ((((*(u16 *)((s8 *)(falling_part) + 0x34)) ^ 1) & 1) != 0))) {
                            wreck_height = g_space_ship_speed_param - g_space_ship_float_param_b;
                            g_space_ship_speed_param = wreck_height;
                            if (wreck_height > 0.0f) {
                                arena_push_point_out(falling_part + 0x10, wreck_height);
                                (*(f32 *)((s8 *)(vars->wreck_part) + 0x48)) = 3.2f;
                                func_002A05A8(vars->wreck_part);
                                func_002A0F48(vars->wreck_part);
                            } else {
                                if (((*(u16 *)((s8 *)(falling_part) + 0x34)) ^ 1) & 1) {
                                    FastVecScale(&scratch[0].q, falling_part + 0xC0, 2.2f);
                                    FastVecAdd(&scratch[0].q, &scratch[0].q, vars->wreck_part + 0x10);
                                    arena_push_point_out(&scratch[0].q, 0.5f);
                                    SpawnExplosion(&scratch[0].q, 1, 0xA, 0xA, 0xA, 0xA, 0x14, 0, 0.9f, 20.0f, 0, 0, 0, 0);
                                    PlayMobySound(g_space_ship_sound_a, 0, moby);
                                    exploded_part = vars->wreck_part;
                                    (*(u16 *)((s8 *)(exploded_part) + 0x34)) = (u16) ((*(u16 *)((s8 *)(exploded_part) + 0x34)) | 0x41);
                                }
                            }
                        } else {
                            if (!((*(u16 *)((s8 *)(moby) + 0x96)) & 7) && (((*(u16 *)((s8 *)(moby) + 0x34)) ^ 1) & 1)) {
                                if (math_random_int_below(2) != 0) {
                                    moby_transform_joint_to_world((s32) moby, math_random_int_below(4), (s32) &scratch[0].q);
                                } else {
                                    moby_transform_joint_to_world((vars->child), math_random_int_below(6), (s32) &scratch[0].q);
                                }
                                SpawnExplosion(&scratch[0].q, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 0, math_random_float_range(1.0f, 1.9f), 20.0f, 0, 0, 0, 0);
                            }
                            if (!((*(u16 *)((s8 *)(moby) + 0x96)) & 0xF) && (((*(u16 *)((s8 *)(moby) + 0x34)) ^ 1) & 1)) {
                                PlayMobySound(g_space_ship_sound_b, 0, moby);
                            }
                        }
                        goto block_183;
                    }
                } else {
                    crash_frame = half_fade_time - 4;
                    if (frames_in_state == crash_frame) {
                        FadeToBlack(1);
                        arena_push_point_out(moby->position, 0.0f);
                        scratch[4].q = (*(VecQuad *)((s8 *)(g_space_ship_scratch_vectors) + 0));
                        scratch[5].q = (*(VecQuad *)((s8 *)(g_space_ship_scratch_vectors) + 0x10));
                        scratch[6].q = (*(VecQuad *)((s8 *)(g_space_ship_scratch_vectors) + 0x20));
                        qzero_nc(&scratch[7].q);
                        mat_get_euler_angles(&workspace.pair.second, &scratch[0].q);
                        ship_position = moby->position;
                        SetCamera5Pose(g_camera_l22_position, &scratch[0].q, 1, 0, 0);
                        orbit_update(moby, 0xE, 0, 4, 3, 0.6f);
                        (vars->move.max_speed) = 0.01f;
                        FastVecSub(&scratch[7].q, vars->unk_3F0, ship_position);
                        vec_scale_to_length(&scratch[6].q, &scratch[7].q, -(g_space_ship_scale * 33.0f));
                        FastVecAdd(&scratch[6].q, &scratch[6].q, ship_position);
                        arena_push_point_out(&scratch[6].q, 2.0f);
                        vec_scale_to_length(&scratch[5].q, &scratch[7].q, -(g_space_ship_scale * 55.0f));
                        FastVecAdd(&scratch[5].q, &scratch[5].q, ship_position);
                        arena_push_point_out(&scratch[5].q, g_space_ship_scale * 45.0f);
                        vec_scale_to_length(&scratch[7].q, &scratch[7].q, 1.0f);
                        scratch[0].q = scratch[7].q;
                        {
                            Hero *g = &g_hero;
                            scratch[1].q = *(VecQuad *)g->moby->rot_rows[1];
                        }

                        qzero_nc(&scratch[3].q);
                        FastVecCross(&scratch[2].q, &scratch[0].q, &scratch[1].q);
                        mat_get_euler_angles(&workspace.pair.first.matrix, &scratch[4].q);
                        cam_set_state_rotation(&scratch[4].q);
                        object_copy_vector_to_selected(&scratch[5].q);
                    } else if (crash_frame < (s32) frames_in_state) {
                        scratch[1].q = (*(VecQuad *)((s8 *)(g_space_ship_scratch_vectors) + 0));
                        scratch[2].q = (*(VecQuad *)((s8 *)(g_space_ship_scratch_vectors) + 0x10));
                        scratch[3].q = (*(VecQuad *)((s8 *)(g_space_ship_scratch_vectors) + 0x20));
                        qzero_nc(&scratch[4].q);
                        mat_get_euler_angles(&workspace.shifted.basis, &workspace.shifted.rotation);
                        SetCamera5Pose(g_camera_l22_position, &scratch[0].q, 1, 0, 0);
                        FastVecSub(&scratch[0].q, moby->position, g_camera_l22_position);
                        vec_scale_to_length(&scratch[0].q, &scratch[0].q, 1.0f);
                        scratch[2].q = (*(VecQuad *)((s8 *)(moby) + 0xE0));
                        qzero_nc(&scratch[3].q);
                        hero = &g_hero;
                        vec_scale_to_length(&scratch[0].q, &scratch[0].q, 1.0f);
                        vec_scale_to_length(&scratch[2].q, &scratch[2].q, 1.0f);
                        FastVecCross(&scratch[1].q, &scratch[0].q, &scratch[2].q);
                        vec_scale_to_length(&scratch[1].q, &scratch[1].q, 1.0f);
                        mat_get_euler_angles(&workspace.pair.first.matrix, &scratch[4].q);
                        cam_set_state_rotation(&scratch[4].q);
                        FadeToBlack(1);
                        part_init_effect_record(&workspace.collision.query, ((s32)hero->moby), 0xB0000, 50.0f);
                        scratch[6].b[8] = 7;
                        scratch[6].b[9] = 1;

                        scratch[6].h[5] = (*(u16 *)((s8 *)(((s32)hero->moby)) + 0xAA));
                        coll_sweep_from_object((s32) moby, (s32) g_camera_l22_position, 0x90000, 10.0f, 100.0f, 0.0f, 0, 1, 0);
                        probe_axis_a = g_camera_l22_position + 0x240;
                        CollLine(g_camera_l22_position, (vars->child) + 0x10, 0x10, 0, &workspace.collision.query);
                        probe_axis_b = g_camera_l22_position + 0x250;
                        FastVecScale(&hero_probe_start, ((s32)hero->moby) + 0xE0, 4.0f);
                        FastVecAdd(&hero_probe_start, &hero_probe_start, hero->motion.pos);
                        CollLine(&hero_probe_start, (vars->child) + 0x10, 0x10, 0, &workspace.collision.query);
                        side_offset = g_space_ship_scale * 6.875f;
                        negative_side_offset = -side_offset;
                        FastVecScale(&side_probe_start, probe_axis_a, side_offset);
                        FastVecAdd(&side_probe_start, &side_probe_start, g_camera_l22_position);
                        CollLine(&side_probe_start, (vars->child) + 0x10, 0x10, 0, &workspace.collision.query);
                        FastVecScale(&side_probe_start, probe_axis_a, negative_side_offset);
                        FastVecAdd(&side_probe_start, &side_probe_start, g_camera_l22_position);
                        CollLine(&side_probe_start, (vars->child) + 0x10, 0x10, 0, &workspace.collision.query);
                        FastVecScale(&side_probe_start, probe_axis_b, side_offset);
                        FastVecAdd(&side_probe_start, &side_probe_start, g_camera_l22_position);
                        CollLine(&side_probe_start, (vars->child) + 0x10, 0x10, 0, &workspace.collision.query);
                        FastVecScale(&side_probe_start, probe_axis_b, negative_side_offset);
                        FastVecAdd(&side_probe_start, &side_probe_start, g_camera_l22_position);
                        CollLine(&side_probe_start, (vars->child) + 0x10, 0x10, 0, &workspace.collision.query);
                    } else {
                        FadeToBlack(1);
                    }
block_183:
                    qzero_nc(((VecQuad *)vars->reaction.velocity));
                    moby_call_helper_with_blocks(moby);
                    goto block_184;
                }
                break;
            }
block_184:
                ship_state = (*(u8 *)((s8 *)(moby) + 0x20));
                switch (ship_state) {                /* switch 2 */
                case 5:                             /* switch 2 */
                    if (((vars->unk_464) == 0) || ((vars->unk_41E) != 2)) {
                        if ((vars->unk_380) != 0) {
                            FastDecTimer((s32)&vars->unk_380);
                        } else {
                            range_value = g_space_ship_threshold;
                            ((VecQuad *)vars->lane_target) = (VecQuad *)&g_hero.motion;
                            if (((vars->range) < range_value) && ((vars->unk_41E) == 0)) {
                                moby_set_state(moby, 6, 0);
                            } else {
                                moby_set_state(moby, 7, 0);
                            }
                        }
                        (vars->move.blocked_frames) = 0;
                        orbit_update(moby, 0xC, 0, 4, 3, 1.0f);
                    } else {
                    case 18:                        /* switch 2 */
                        if (((*(u8 *)((s8 *)(moby) + 0x94)) != 0x12) && ((*(u8 *)((s8 *)(moby) + 0x43)) != 0xB)) {
                            orbit_update(moby, 0xB, 0, 4, 3, 1.0f);
                        }
                        lane_find_point_ahead_of_ship(moby);
                        moby_set_state(moby, 0x13, 9);
                    }
                    break;
                case 19:                            /* switch 2 */
                    firing_part = (vars->child);
                    if ((*(u8 *)((s8 *)(firing_part) + 0x43)) == 3) {
                        if (((*(u8 *)((s8 *)(firing_part) + 0x60)) & 2) && (((*(s32 *)((s8 *)(g_space_ship_pickup_slots) + 8)) == 0) || ((vars->flt) > 70.0f))) {
                            orbit_update(moby, 0xB, (s32) moby_get_anim_value(moby), 4, 2, 1.0f);
                        } else if ((moby_get_anim_value((void *) (vars->child)) >= 4.0f) && ((vars->unk_44C) < 4.0f)) {
                            space_ship_run_attached_part_effect(moby, 1, (s32)g_hero.moby, 0, 0);
                        } else if ((moby_get_anim_value((void *) (vars->child)) >= 2.0f) && ((vars->unk_44C) < 2.0f)) {
                            space_ship_run_attached_part_effect(moby, 2, (s32)g_hero.moby, 0, 0);
                        }
                    } else if (((vars->flt) < 70.0f) && ((*(s32 *)((s8 *)(g_space_ship_pickup_slots) + 8)) != 0) && ((vars->unk_464) == 0)) {
                        orbit_update(moby, 3, 0, 4, 2, 1.0f);
                        anim_start_blended(vars->wreck_part, 7, 0, 4);
                    }
                    if (fast_vec_dist(moby->position, ((VecQuad *)vars->lane_target)) < 8.0f) {
                        moby_set_state(moby, 0x14, 9);
                        break;
                    }
                    WalkPathUpdate(moby);
                    if (((u16) (*(u16 *)((s8 *)(moby) + 0x96)) >= 0x1FU) && ((vars->unk_43C) <= (vars->move.walk_angle))) {
                        FastVecSub(&scratch[0].q, moby->position, (VecQuad *)g_hero.motion.pos);
                        vec_scale_to_length(&scratch[0].q, &scratch[0].q, 1.0f);
                        if ((FastVecDot(moby->rot_rows, &scratch[0].q) < -0.5f) && (FastVecLength(&scratch[0].q) < 10.0f)) {
                            moby_set_state(moby, 0x21, 9);
                            if ((*(s32 *)((s8 *)(g_space_ship_pickup_slots) + 0xC)) != 0) {
                                (vars->reload_attack_mode) = 3;
                            } else if ((*(s32 *)((s8 *)(g_space_ship_pickup_slots) + 8)) != 0) {
                                (vars->reload_attack_mode) = 3;
                            } else {
                                (vars->reload_attack_mode) = 2;
                            }
                            (vars->unk_350) = 0;
                        }
                    }
                    break;
                case 20:                            /* switch 2 */
                    if ((flag_set_first_pending(moby) != 0) && ((*(u8 *)((s8 *)(moby) + 0x43)) == 4)) {
                        orbit_update(moby, 0, 0, 0x14, 3, 1.0f);
                    } else if ((u16) (*(u16 *)((s8 *)(moby) + 0x96)) >= 0x1FU) {
                        if (pickup_find_nearest_needed(moby, &scratch[0].q) != 0) {
                            (*(VecQuad *)vars->unk_3B0) = (VecQuad) scratch[0].q;
                            ((VecQuad *)vars->lane_target) = (VecQuad *)vars->unk_3B0;
                            moby_set_state(moby, 0x15, 9);
                            orbit_update(moby, 0xB, 0, 4, 3, 1.0f);
                        } else {
                            stat_restore_random(moby);
                            if ((((f32) ((s32) (g_space_ship_max_health * 2) / 3) <= (vars->info.health)) || ((vars->info.health) <= (f32) ((s32) g_space_ship_max_health / 6))
                                    || ((math_random_int_below(2) == 0) && (((*(s32 *)((s8 *)(g_space_ship_pickup_slots) + 0xC)) != 0) || ((*(s32 *)((s8 *)(g_space_ship_pickup_slots) + 8)) != 0))))
                                && (((vars->unk_464) == 0) || ((vars->unk_41E) != 2))) {
                                if (((f32) ((s32) g_space_ship_max_health / 6) < (vars->info.health))
                                        && (((*(s32 *)((s8 *)(g_space_ship_pickup_slots) + 0xC)) != 0) || ((*(s32 *)((s8 *)(g_space_ship_pickup_slots) + 8)) != 0))
                                        && (math_random_int_below(5) == 0)) {
                                    moby_set_state(moby, 0x1D, 3);
                                } else {
                                    moby_set_state(moby, 5, 0);
                                }
                            } else if ((vars->flt) < 55.0f) {
                                moby_set_state(moby, 0x12, 9);
                            }
                        }
                    }
                    break;
                case 21:                            /* switch 2 */
                    if (fast_vec_dist(moby->position, ((VecQuad *)vars->lane_target)) < 8.0f) {
                        moby_set_state(moby, 0x16, 9);
                        orbit_update(moby, 0, 0, 0x14, 3, 1.0f);
                        break;
                    }
                    WalkPathUpdate(moby);
                    break;
                case 22:                            /* switch 2 */
                    if ((u16) (*(u16 *)((s8 *)(moby) + 0x96)) >= 0x1FU) {
                        if (((f32) ((s32) (g_space_ship_max_health * 2) / 3) <= (vars->info.health)) || ((vars->info.health) <= (f32) ((s32) g_space_ship_max_health / 6))) {
                            moby_set_state(moby, 5, 0);
                        } else if ((vars->flt) < 55.0f) {
                            moby_set_state(moby, 0x12, 9);
                        } else {
                            moby_set_state(moby, 0x14, 9);
                        }
                    }
                    break;
                case 7:                             /* switch 2 */
                    if ((vars->range) < 33.0f) {
                        moby_set_state(moby, 0x1E, 4);
                    } else {
                        WalkPathUpdate(moby);
                    }
                    break;
                case 6:                             /* switch 2 */
                    range_value = (vars->range);
                    if ((vars->unk_418) != 0) {
                        if (range_value < 20.0f) {
                            moby_set_state(moby, 0xF, 6);
                        } else {
                            WalkPathUpdate(moby);
                        }
                    } else if (range_value < g_space_ship_threshold) {
                        moby_set_state(moby, 0x1E, 4);
                    } else {
                        WalkPathUpdate(moby);
                    }
                    break;
                case 28:                            /* switch 2 */
                    if (flag_set_first_pending(moby) != 0) {
                        orbit_update(moby, 0xB, 0, 6, 3, 1.0f);
                    }
                    if (((vars->range) < g_space_ship_threshold) && ((vars->unk_3D8) != 0)) {
                        moby_set_state(moby, 0x1E, 4);
                    }
                    ((VecQuad *)vars->lane_target) = (VecQuad *)&g_hero.motion;
                    WalkPathUpdate(moby);
                    break;
                case 29:                            /* switch 2 */
                    if (flag_set_first_pending(moby) != 0) {
                        orbit_update(moby, 0xC, 0, 0x14, 3, 1.0f);
                    }
                    if (((vars->range) < 29.0f) && ((vars->unk_3D8) != 0)) {
                        moby_set_state(moby, 0x1E, 4);
                    }
                    ((VecQuad *)vars->lane_target) = (VecQuad *)&g_hero.motion;
                    WalkPathUpdate(moby);
                    break;
                case 31:                            /* switch 2 */
                    attack_anim = (*(u8 *)((s8 *)(moby) + 0x43));
                    switch (attack_anim) {            /* switch 3; irregular */
                    case 9:                         /* switch 3 */
                        if ((moby_get_anim_value((void *) (vars->child)) > 7.0f) && (moby_get_anim_value((void *) (vars->child)) < 12.0f)) {
                            (*(s32 *)((s8 *)(moby) + 0x98)) = 0;
                            coll_test_hit_at_bone((void *) (vars->child), 3, 4.0f, 10.0f, 0x10007, 1.0f, 0, 2, 0);
                            (*(s32 *)((s8 *)(moby) + 0x98)) = (s32) (*(s32 *)((s8 *)((*(void **)((s8 *)(moby) + 0x24))) + 0x10));
                        }
                        if ((*(u8 *)((s8 *)(moby) + 0x60)) & 2) {
                            WalkPathUpdate(moby);
                            orbit_update(moby, 0xA, 0, 4, 3, g_space_ship_orbit_arg);
                        }
                        if ((moby_get_anim_value(moby) > 0.0f) && (moby_get_anim_value(moby) < 23.0f)) {
                            moby_aim_at_target_offset(moby, (VecQuad *)&g_hero.motion);
                        }
                        break;
                    case 10:                        /* switch 3 */
                        if ((moby_get_anim_value((void *) (vars->child)) > 7.0f) && (moby_get_anim_value((void *) (vars->child)) < 12.0f)) {
                            (*(s32 *)((s8 *)(moby) + 0x98)) = 0;
                            coll_test_hit_at_bone((void *) (vars->child), 4, 4.0f, 10.0f, 0x10007, 1.0f, 0, 2, 0);
                            (*(s32 *)((s8 *)(moby) + 0x98)) = (s32) (*(s32 *)((s8 *)((*(void **)((s8 *)(moby) + 0x24))) + 0x10));
                        }
                        if ((*(u8 *)((s8 *)(moby) + 0x60)) & 2) {
                            orbit_update(moby, 0xD, 0, 4, 3, g_space_ship_orbit_arg);
                        }
                        moby_aim_at_target_offset(moby, (VecQuad *)&g_hero.motion);
                        break;
                    case 13:                        /* switch 3 */
                        if (flag_set_first_pending(moby) != 0) {
                            g_space_ship_boost_timer = 0;
                        }
                        if ((*(u8 *)((s8 *)(moby) + 0x60)) & 2) {
                            if ((g_space_ship_boost_timer != 0) && ((math_random_int_below(4) == 0) || ((f32) (g_hero.vehicle_hud_time * 7) < (vars->info.health)))) {
                                if (((vars->info.health) == (f32) (vars->unk_326)) && (g_hero.vehicle_hud_time < 0x64)) {
                                    moby_set_state(moby, 4, 2);
                                } else {
                                    moby_set_state(moby, 3, 2);
                                }
                            } else if (space_ship_is_aligned_with_target(moby) != 0) {
                                orbit_update(moby, 0xD, 0, 4, 3, g_space_ship_orbit_arg);
                                moby_set_state(moby, 0x1F, 4);
                            } else {
                                moby_set_state(moby, 0x12, 9);
                            }
                        } else if (g_space_ship_anim_max < moby_get_anim_value((void *) (vars->child))) {
                            if (moby_get_anim_value((void *) (vars->child)) < g_space_ship_anim_min) {
                                moby_transform_joint_to_world((vars->child), 4, (s32) &scratch[1].q);
                                moby_transform_joint_to_world((vars->child), 3, (s32) &scratch[0].q);
                                FastVecAdd(&scratch[2].q, &scratch[0].q, &scratch[1].q);
                                FastVecScale(&scratch[2].q, &scratch[2].q, 0.5f);
                                (*(s32 *)((s8 *)(moby) + 0x98)) = 0;
                                coll_sweep_from_object((s32) moby, (s32) &scratch[2].q, 0x10007, 4.0f, 100.0f, 14.5f, 0, 2, 0);
                                {
                                    Hero *g = &g_hero;
                                    f32 reach = g_space_ship_reach;
                                    (*(s32 *)((s8 *)(moby) + 0x98)) = (s32) (*(s32 *)((s8 *)((*(void **)((s8 *)(moby) + 0x24))) + 0x10));
                                    FastVecScale(&scratch[3].q, g->moby->rot_rows[2], reach);
                                    FastVecAdd(&scratch[3].q, &scratch[3].q, g->motion.pos);
                                }

                                if (fast_vec_dist(&scratch[2].q, &scratch[3].q) < g_space_ship_trigger_distance) {
                                    actuator_play_pattern(0x2B);
                                    g_space_ship_boost_timer = g_space_ship_state_default;
                                }
                            }
                        }
                        moby_set_controller_speed_limits(moby, g_space_ship_speed_limit_a * 0.00027777778f, g_space_ship_speed_limit_b * 0.016666668f, g_orbit_param_e * 0.0000048481375f, g_orbit_param_f * 0.00029088825f);
                        moby_aim_at_target_offset(moby, (VecQuad *)&g_hero.motion);
                        break;
                    }
                    if (((*(u8 *)((s8 *)(moby) + 0x95)) != 6) && ((vars->flt) > g_space_ship_threshold) && (g_space_ship_boost_timer == 0)) {
                        moby_set_state(moby, 0x12, 9);
                    }
                    break;
                case 15:                            /* switch 2 */
                    moby_aim_at_target_offset(moby, (VecQuad *)&g_hero.motion);
                    FastVecScale(&scratch[0].q, moby->rot_rows, 3.0f);
                    FastVecAdd(&scratch[0].q, &scratch[0].q, moby->position);
                    if (WalkPathIsClear(moby, moby->position, &scratch[0].q) == 0) {
                        orbit_update(moby, 9, 0, 4, 3, g_space_ship_orbit_arg);
                        moby_set_state(moby, 0x1F, 6);
                        break;
                    }
                    break;
                case 32:                            /* switch 2 */
                    if (flag_set_first_pending(moby) != 0) {
                        orbit_update(moby, 3, 0, 4, 2, 1.0f);
                        anim_start_blended(vars->wreck_part, 1, 0, 4);
                        (vars->unk_384) = math_random_int_range(0x78, 0xF0);
                        (vars->unk_386) = 0;
                    } else if ((*(u8 *)((s8 *)(vars->wreck_part) + 0x60)) & 2) {
                        if (math_random_int_below(4) == 0) {
                            anim_start_blended(vars->wreck_part, 7, 0, 4);
                        } else {
                            anim_start_blended(vars->wreck_part, 1, 0, 4);
                        }
                    }
                    if (((vars->unk_384) <= 0) || ((*(s32 *)((s8 *)(g_space_ship_pickup_slots) + 8)) == 0) || ((vars->unk_3D8) == 0)
                        || ((hero_distance_firing = (vars->flt)) > 60.0f)
                        || ((timed_part = (vars->child), ((*(u8 *)((s8 *)(timed_part) + 0x60)) & 2)) && (hero_distance_firing < g_space_ship_threshold))) {
                        moby_set_state(moby, 5, 0);
                    } else if ((*(u8 *)((s8 *)(timed_part) + 0x60)) & 2) {
                        (vars->unk_386) = 0;
                    } else if ((*(u8 *)((s8 *)(timed_part) + 0x43)) == 3) {
                        if ((moby_get_anim_value((void *) timed_part) >= 4.0f) && ((vars->unk_44C) < 4.0f)) {
                            space_ship_run_attached_part_effect(moby, 1, (s32)g_hero.moby, 0, 0);
                        } else if ((moby_get_anim_value((void *) (vars->child)) >= 2.0f) && ((vars->unk_44C) < 2.0f)) {
                            space_ship_run_attached_part_effect(moby, 2, (s32)g_hero.moby, 0, 0);
                        }
                    } else {
                        FastDecTimer((s32)&vars->unk_386);
                        if ((vars->unk_386) <= 0) {
                            orbit_update(moby, 3, 0, 4, 2, 1.0f);
                            anim_start_blended(vars->wreck_part, 1, 0, 4);
                        }
                    }
                    if ((vars->range) < g_space_ship_threshold) {
                        orbit_update(moby, 0xD, 0, 4, 3, g_space_ship_orbit_arg);
                        moby_set_state(moby, 0x1F, 4);
                        break;
                    }
                    move_anim = (*(u8 *)((s8 *)(moby) + 0x43));
                    if (move_anim == 0xC) {
                        if ((vars->flt) < 37.0f) {
                            orbit_update(moby, 0, 0, 4, 1, 1.0f);
                        } else {
                            WalkPathUpdate(moby);
                        }
                    } else if (move_anim == 0xB) {
                        if (((*(s32 *)((s8 *)(g_space_ship_pickup_slots) + 8)) >= (vars->unk_430)) && ((vars->flt) > 32.0f)) {
                            orbit_update(moby, 0, 0, 4, 1, 1.0f);
                        } else {
                            WalkPathUpdate(moby);
                        }
                    } else {
                        if ((*(s32 *)((s8 *)(g_space_ship_pickup_slots) + 8)) < (vars->unk_430)) {
                            orbit_update(moby, 0xB, 0, 4, 1, 1.0f);
                            ((VecQuad *)vars->lane_target) = (VecQuad *)&g_hero.motion;
                            (vars->unk_430) = 0x3E8;
                        }
                        hero_distance_strafing = (vars->flt);
                        if (hero_distance_strafing > 42.0f) {
                            orbit_update(moby, 0xC, 0, 4, 1, 1.0f);
                            ((VecQuad *)vars->lane_target) = (VecQuad *)&g_hero.motion;
                        } else if (hero_distance_strafing < 25.0f) {
                            orbit_update(moby, 0xB, 0, 4, 1, 1.0f);
                            lane_target = ((void *)vars->unk_3B0);
                            FastVecSub(&scratch[0].q, moby->position, (VecQuad *)g_hero.motion.pos);
                            FastVecScale(&scratch[0].q, &scratch[0].q, 20.0f);
                            FastVecAdd(&scratch[0].q, moby->position, &scratch[0].q);
                            lane_find_nearest_point(moby, lane_target, &scratch[0].q, 1);
                            ((VecQuad *)vars->lane_target) = lane_target;
                        } else {
                            moby_call_helper_with_blocks(moby);
                        }
                    }
                    break;
                case 33:                            /* switch 2 */
                    if (flag_set_first_pending(moby) != 0) {
                        orbit_update(moby, 5, 0, 4, 3, 1.0f);
                        anim_start_blended(vars->wreck_part, 0, 0, 4);
                    }
                    lane_store_nearest_point_as_current(moby, 1);
                    approach_point = ((void *)vars->unk_360);
                    (*(VecQuad *)vars->unk_360) = (VecQuad) (*(VecQuad *)((s8 *)((((vars->entry_end) * 0x10) + g_ship_path_table[((OwnerD708 *) vars)->paths[(vars->previous_lane)]])) + 0x10));
                    arena_push_point_out(approach_point, 8.0f);
                    (vars->unk_3A0) = fast_vec_dist(moby->position, approach_point);
                    moby_set_state(moby, 0x22, 5);
                    (vars->range_side) = 0U;
                    if ((vars->reload_attack_mode) == 3) {
                        if ((*(s32 *)((s8 *)(g_space_ship_pickup_slots) + 8)) == 0) {
                            (vars->reload_attack_mode) = 0;
                        } else {
                            (vars->reload_attack_mode) = 1;
                        }
                    }
                    break;
                case 34:                            /* switch 2 */
                    approach_point_now = ((void *)vars->unk_360);
                    if (fast_vec_dist(moby->position, approach_point_now) < 2.0f) {
                        *(VecQuad *)moby->position = (*(VecQuad *)vars->unk_360);
                        moby_set_state(moby, 0x23, 5);
                        orbit_update(moby, 6, 0, 0x14, 3, 1.0f);
                        (vars->unk_384) = math_random_int_range(0x168, 0x258);
                        (vars->unk_386) = 0;
                        (vars->unk_3A8) = 0.0f;
                    } else {
                        FastVecSub(&scratch[0].q, approach_point_now, moby->position);
                        eased_value = 0;
                        point_distance = FastVecLength(&scratch[0].q);
                        math_step_value_toward_target(&eased_value, &vars->unk_3A8, point_distance, 0.011111111f, 0.0055555557f, 0.33333334f);
                        vec_scale_to_length(&scratch[0].q, &scratch[0].q, (vars->unk_3A8));
                        FastVecAdd(moby->position, moby->position, &scratch[0].q);
                        if (((*(u8 *)((s8 *)(moby) + 0x60)) & 2) && ((*(u8 *)((s8 *)(moby) + 0x43)) == 5)) {
                            orbit_update(moby, 6, 0, 0x14, 3, 1.0f);
                        }
                    }
                    break;
                case 35:                            /* switch 2 */
                    if (((vars->unk_384) <= 0) || ((vars->unk_3D8) == 0) || ((vars->unk_418) != 0)
                        || (((vars->unk_464) != 0) && ((vars->unk_41E) == 2))
                        || ((attack_mode_raw = (u16) (vars->reload_attack_mode), ((vars->reload_attack_mode) == 1))
                            && (((*(s32 *)((s8 *)(g_space_ship_pickup_slots) + 8)) == 0) || ((u16) (*(u16 *)((s8 *)(moby) + 0x96)) >= 0x79U)))) {
                        ship_up = moby->rot_rows[2];
                        moby_set_state(moby, 0x24, 5);
                        orbit_update(moby, 2, 0, 4, 2, 1.0f);
                        (vars->unk_3A8) = 0.0f;
                    } else {
                                attack_part = (vars->child);
                                if ((*(u8 *)((s8 *)(attack_part) + 0x60)) & 2) {
                                    attack_mode_now = (s16) attack_mode_raw;
                                    if (attack_mode_now == 0) {
                                        if ((*(s32 *)((s8 *)(g_space_ship_pickup_slots) + 0xC)) == 0) {
                                            ship_up = moby->rot_rows[2];
                                            moby_set_state(moby, 0x24, 5);
                                            orbit_update(moby, 6, 0, 4, 3, 1.0f);
                                            (vars->unk_3A8) = 0.0f;
                                        } else {
                                        ship_up = moby->rot_rows[2];
                                        table_decrement_timer();
                                        }
                                    } else if (attack_mode_now == 1) {
                                        orbit_update(moby, 2, 0, 4, 2, 1.0f);
                                        ship_up = moby->rot_rows[2];
                                        (vars->unk_386) = 0;
                                    } else {
                                        ship_up = moby->rot_rows[2];
                                        if (attack_mode_now == 2) {
                                            if ((vars->flt) > 30.0f) {
                                                moby_set_state(moby, 0x24, 5);
                                                (vars->unk_3A8) = 0.0f;
                                            }
                                        }
                                    }
                                } else {
                                    attack_part_anim = (*(u8 *)((s8 *)(attack_part) + 0x43));
                                    if (attack_part_anim == 3) {
                                        if ((moby_get_anim_value((void *) attack_part) >= 4.0f) && ((vars->unk_44C) < 4.0f)) {
                                            space_ship_run_attached_part_effect(moby, 1, (s32)g_hero.moby, 0, 0);
                                            ship_up = moby->rot_rows[2];
                                        } else {
                                            ship_up = moby->rot_rows[2];
                                            if ((moby_get_anim_value((void *) (vars->child)) >= 2.0f) && ((vars->unk_44C) < 2.0f)) {
                                                space_ship_run_attached_part_effect(moby, 2, (s32)g_hero.moby, 0, 0);
                                            }
                                        }
                                    } else if (attack_part_anim == 14) {
                                        if ((moby_get_anim_value((void *) attack_part) > 22.0f) && (moby_get_anim_value((void *) (vars->child)) < 55.0f)) {
                                            ship_up = moby->rot_rows[2];
                                            (*(f32 *)((s8 *)((vars->child)) + 0x48)) = 1.0f;
                                        } else {
                                            ship_up = moby->rot_rows[2];
                                            if (moby_get_anim_value((void *) (vars->child)) >= 10.0f) {
                                                f32 part_frame = moby_get_anim_value((void *) (vars->child));
                                                VecQuad *d = &scratch[0].q;
                                                if (part_frame <= 22.0f) {
                                                *d = *(VecQuad *)moby->position;
                                                vec_scale_to_length(&scratch[1].q, ship_up, 3.0f);
                                                FastVecAdd(&scratch[1].q, &scratch[1].q, moby->rot_rows);
                                                FastVecAdd(d, d, &scratch[1].q);
                                                keyed_object_place(moby, d, 0);
                                                (*(f32 *)((s8 *)((vars->child)) + 0x48)) = 0.35f;
                                                }
                                            }
                                        }
                                    } else {
                                        ship_up = moby->rot_rows[2];
                                        FastDecTimer((s32)&vars->unk_386);
                                        if ((vars->unk_386) <= 0) {
                                            reload_attack_mode = (vars->reload_attack_mode);
                                            if (reload_attack_mode == 1) {
                                                orbit_update(moby, 3, 0, 4, 2, 1.0f);
                                                anim_start_blended(vars->wreck_part, 5, 0, 4);
                                            } else if (reload_attack_mode == 0) {
                                                special_count = (*(s32 *)((s8 *)(g_space_ship_pickup_slots) + 0xC));
                                                if (special_count > 0) {
                                                    (*(s32 *)((s8 *)(g_space_ship_pickup_slots) + 0xC)) = (s32) (special_count - 1);
                                                }
                                                orbit_update(moby, 0xE, 0, 4, 2, 1.0f);
                                                anim_start_blended(vars->wreck_part, 5, 0, 4);
                                            }
                                        }
                                    }
                                }
                    }
                    if (((vars->flt) >= 38.0f) || ((vars->flt) <= 32.0f)) {
                        turn_back = 0;
                        if ((vars->flt) > 32.0f) {
                            pick_mode = 3;
                            range_error = math_fabs((vars->flt) - 35.0f);
                            if ((u16) (vars->range_side) >= 2U) {
                                turn_back = 1;
                                (vars->unk_352) = (u16) -(s32) (vars->unk_352);
                            }
                            range_side = 1;
                        } else {
                            pick_mode = 2;
                            range_error = math_fabs((vars->flt) - 35.0f);
                            previous_range_side = (s16) (vars->range_side);

                            if ((previous_range_side != 0) && (previous_range_side != 2)) {
                                turn_back = 1;
                                (vars->unk_352) = (u16) -(s32) (vars->unk_352);
                            }
                            range_side = 2;
                        }
                        (vars->range_side) = range_side;
                        if ((u16) (*(u16 *)((s8 *)(moby) + 0x96)) < 0x3CU) {
                            ptr3 = (s32 *) g_ship_path_table[((OwnerD708 *) vars)->paths[(vars->previous_lane)]];
                            if (turn_back == 0) {
                                next_point = (vars->entry_end) + 1;
                                if (next_point >= *ptr3) {
                                    next_point = -1;
                                    (vars->unk_352) = 1U;
                                } else {
                                    {
                                        VecQuad next = (*(VecQuad *)((s8 *)(((s8 *) ptr3 + (next_point * 0x10))) + 0x10));
                                        scratch[0].q = next;
                                    }
                                    arena_push_point_out(&scratch[0].q, 8.0f);
                                }
                                previous_point = (vars->entry_end) - 1;
                                if (previous_point < 0) {
                                    previous_point = -1;
                                    (*(s16 *)&vars->unk_352) = -1;
                                } else {
                                    {
                                        VecQuad prev = (*(VecQuad *)((s8 *)(((s8 *) ptr3 + (previous_point * 0x10))) + 0x10));
                                        scratch[1].q = prev;
                                    }
                                    arena_push_point_out(&scratch[1].q, 8.0f);
                                }
                                if (next_point != -1) {
                                    FastVecSub(&scratch[3].q, &scratch[0].q, moby->position);
                                    FastVecSub(&scratch[4].q, (VecQuad *)g_hero.motion.pos, moby->position);
                                    scratch[2].f[0] = FastVecDot(&scratch[3].q, &scratch[4].q);
                                }
                                if (previous_point != -1) {
                                    FastVecSub(&scratch[3].q, &scratch[1].q, moby->position);
                                    FastVecSub(&scratch[4].q, (VecQuad *)g_hero.motion.pos, moby->position);
                                    scratch[2].f[1] = FastVecDot(&scratch[3].q, &scratch[4].q);
                                }
                                if (pick_mode == 3) {
                                    if ((next_point != -1) && (previous_point != -1)) {
                                        if ((scratch[2].f[0] > scratch[2].f[1]) && (scratch[2].f[0] > 0.0f)) {
                                            (vars->unk_352) = 1;
                                        }
                                    } else if ((next_point == -1) && (scratch[2].f[1] > 0.0f)) {
                                        (*(s16 *)&vars->unk_352) = -1;
                                    } else if ((previous_point == -1) && (scratch[2].f[0] > 0.0f)) {
                                        (vars->unk_352) = 1;
                                    }
                                } else if (pick_mode == 2) {
                                    if ((next_point != -1) && (previous_point != -1)) {
                                        if (scratch[2].f[0] < scratch[2].f[1]) {
                                            (vars->unk_352) = 1;
                                        } else {
                                            (*(s16 *)&vars->unk_352) = -1;
                                        }
                                    } else if ((next_point == -1) && (scratch[2].f[1] < 0.0f)) {
                                        (*(s16 *)&vars->unk_352) = -1;
                                    } else if ((previous_point == -1) && (scratch[2].f[0] < 0.0f)) {
                                        (vars->unk_352) = 1;
                                    }
                                }
                            }
                        }
                        if ((turn_back != 0) || (approach_target = ((VecQuad *)vars->unk_360), fast_vec_dist(moby->position, approach_target) < 2.0f)) {
                            stepped_point = (vars->entry_end) + (*(s16 *)&vars->unk_352);
                            lane_path = g_ship_path_table[((OwnerD708 *) vars)->paths[(vars->previous_lane)]];
                            if (stepped_point < 0) {
                                WalkPathPickNext(moby, pick_mode, 1, (*(f32 *)((s8 *)(lane_path) + 0x1C)));
                            } else {
                                point_count = (*(s32 *)((s8 *)(lane_path) + 0));
                                if (stepped_point >= point_count) {
                                    WalkPathPickNext(moby, pick_mode, 1, ((PathD708 *) lane_path)->points[point_count - 1].f[3]);
                                } else {
                                    (vars->entry_end) = stepped_point;
                                }
                            }
                            *(VecQuad *)vars->unk_360 = (*(VecQuad *)((s8 *)((((vars->entry_end) * 0x10) + g_ship_path_table[((OwnerD708 *) vars)->paths[(vars->previous_lane)]])) + 0x10));
                            arena_push_point_out(((VecQuad *)vars->unk_360), 8.0f);
                        } else {
                            FastVecSub(&scratch[0].q, approach_target, moby->position);
                            range_error = range_error * 0.0625f;
                            if (range_error > 0.5f) {
                                range_error = 0.5f;
                            }
                            vec_scale_to_length(&scratch[0].q, &scratch[0].q, range_error);
                            FastVecAdd(moby->position, moby->position, &scratch[0].q);
                            arena_push_point_out(moby->position, 8.0f);
                            (*(s32 *)&vars->unk_3E8) = 0;
                        }
                    }
                    math_steer_along_direction(moby, &vars->unk_3E4, &vars->unk_3E8, ship_up, g_space_ship_steer_param_a, g_space_ship_steer_param_b, -1.0f);
                    break;
                case 36:                            /* switch 2 */
                    if (gravity_get_center_distance(moby->position) <= g_planet_radius) {
                        moby_set_state(moby, 5, 0);
                        (vars->unk_350) = 0;
                        (vars->unk_3E4) = (vars->unk_3E8) = 0.0f;
                    } else {
                        surface_height = gravity_get_center_distance(moby->position) - g_planet_radius;
                        scratch[1].q = *(VecQuad *)moby->position;
                        arena_push_point_out(&scratch[1].q, 0.0f);
                        FastVecSub(&scratch[0].q, &scratch[1].q, moby->position);
                        math_step_value_toward_target(&surface_height, &vars->unk_3A8, 0.0f, 0.011111111f, 0.011111111f, 0.33333334f);
                        vec_scale_to_length(&scratch[0].q, &scratch[0].q, -(vars->unk_3A8));
                        FastVecAdd(moby->position, moby->position, &scratch[0].q);
                    }
                    break;
                case 30:                            /* switch 2 */
                    if ((*(u8 *)((s8 *)(moby) + 0x20)) == 0x1E) {
                        if (((vars->facing_hero) != 0) && ((vars->unk_3D8) != 0)) {
                            hero_distance_attacking = (vars->flt);
                            if (hero_distance_attacking < g_space_ship_threshold) {
                                if ((math_random_int_below(5) == 0) && ((*(s32 *)((s8 *)(g_space_ship_pickup_slots) + 8)) != 0)) {
                                    moby_set_state(moby, 0x21, 5);
                                    (vars->reload_attack_mode) = 3;
                                } else {
                                    orbit_update(moby, 0xD, 0, 4, 3, g_space_ship_orbit_arg);
                                    moby_set_state(moby, 0x1F, 4);
                                }
                            } else if (hero_distance_attacking < 33.0f) {
                                use_special_attack = 0;
                                use_gun_attack = (*(s32 *)((s8 *)(g_space_ship_pickup_slots) + 8)) != 0;
                                if ((vars->unk_41E) > 0) {
                                    use_special_attack = (*(s32 *)((s8 *)(g_space_ship_pickup_slots) + 0xC)) != 0;
                                }
                                if ((use_gun_attack != 0) && (use_special_attack != 0)) {
                                    if (math_random_int_below(2) != 0) {
                                        use_gun_attack = 0;
                                    } else {
                                        use_special_attack = 0;
                                    }
                                }
                                if (use_gun_attack != 0) {
                                    gun_count = (*(s32 *)((s8 *)(g_space_ship_pickup_slots) + 8));
                                    if (gun_count >= 0x32) {
                                        (vars->unk_430) = (s16) ((u16) (*(s32 *)((s8 *)(g_space_ship_pickup_slots) + 8)) - math_random_int_below(0x23));
                                    } else {
                                        if (gun_count >= 3) {
                                            (vars->unk_430) = (s16) math_random_int_below(gun_count / 2);
                                        } else {
                                            (vars->unk_430) = 1;
                                        }
                                    }
                                    if (math_random_int_below(4) != 0) {
                                        moby_set_state(moby, 0x20, 4);
                                    } else {
                                        moby_set_state(moby, 0x21, 5);
                                        (vars->reload_attack_mode) = 1;
                                    }
                                } else if (use_special_attack != 0) {
                                    moby_set_state(moby, 0x21, 5);
                                    (vars->reload_attack_mode) = 0;
                                } else {
                                    moby_set_state(moby, 0x12, 9);
                                }
                            } else {
                                WalkPathUpdate(moby);
                            }
                        } else {
                            WalkPathUpdate(moby);
                        }
                    }
                    break;
                case 1:                             /* switch 2 */
                    if (g_space_ship_timer < 0xC8) {
                        moby_check_target_point_from_offset(moby, (VecQuad *)&g_hero.motion);
                        if (flag_set_first_pending(moby) != 0) {
                            orbit_update(moby, 0, 0, 0, 3, 1.0f);
                            anim_start_blended(vars->wreck_part, 7, 0, 0);
                        }
                        if ((vars->move.ground_frames) == 0) {
                            moby_call_helper_with_blocks(moby);
                        }
                    }
                    break;
                case 2:                             /* switch 2 */
                    moby_check_target_point_from_offset(moby, (VecQuad *)&g_hero.motion);
                    if (flag_set_first_pending(moby) != 0) {
                        orbit_update(moby, 0, 0, 4, 3, 1.0f);
                        anim_start_blended(vars->wreck_part, 4, 0, 4);
                    } else if ((vars->unk_384) <= 0) {
                        orbit_update(moby, 0, 0, 0x14, 3, 1.0f);
                        (vars->unk_384) = (s16) (math_random_int_below(7) + 0x1B);
                    }
                    FastDecTimer((s32)&vars->unk_384);
                    if ((vars->move.ground_frames) == 0) {
                        moby_call_helper_with_blocks(moby);
                    }
                    break;
                case 3:                             /* switch 2 */
                    moby_check_target_point_from_offset(moby, (VecQuad *)&g_hero.motion);
                    if (flag_set_first_pending(moby) != 0) {
                        orbit_update(moby, 0, 0, 4, 3, 1.0f);
                        anim_start_blended(vars->wreck_part, 4, 0, 4);
                    }
                    if ((u16) (*(u16 *)((s8 *)(moby) + 0x96)) >= 0x8FU) {
                        moby_set_state(moby, 0x12, 9);
                    } else if ((vars->unk_384) <= 0) {
                        orbit_update(moby, 0, 0, 0x14, 3, 1.0f);
                        (vars->unk_384) = (s16) (math_random_int_below(7) + 0x1B);
                    }
                    FastDecTimer((s32)&vars->unk_384);
                    if ((vars->move.ground_frames) == 0) {
                        moby_call_helper_with_blocks(moby);
                    }
                    break;
                case 4:                             /* switch 2 */
                    if (flag_set_first_pending(moby) != 0) {
                        orbit_update(moby, 0, 0, 4, 3, 1.0f);
                        anim_start_blended(vars->wreck_part, 4, 0, 4);
                    }
                    if ((u16) (*(u16 *)((s8 *)(moby) + 0x96)) >= 0x4B1U) {
                        moby_set_state(moby, 0x12, 9);
                    } else if ((vars->unk_384) <= 0) {
                        orbit_update(moby, 0, 0, 0x14, 3, 1.0f);
                        (vars->unk_384) = (s16) (math_random_int_below(7) + 0x1B);
                    }
                    FastDecTimer((s32)&vars->unk_384);
                    if ((vars->move.ground_frames) == 0) {
                        moby_call_helper_with_blocks(moby);
                    }
                    break;
                case 37:                            /* switch 2 */
                    break;
                }
                attached_effect = (vars->end_effect);

                if (attached_effect == NULL) {
                    (vars->end_effect) = effect_create_attached(moby, moby->position);
                } else {
                    moby_store_position_private(attached_effect, moby->position);
                }
                (vars->unk_38C) = moby_get_anim_value(moby);
                (vars->unk_44C) = moby_get_anim_value((void *) (vars->child));
                space_ship_align_parts_at_end(moby);
                pickup_update_spawned(moby);
                moby_update_timed(moby);
                space_ship_tilt_attached_part(moby);
                if ((vars->unk_350) == 3) {
                if ((list_has_key((s32) moby, (s32) (vars->previous_lane)) != 0) && ((u32) ((*(u8 *)((s8 *)(moby) + 0x43)) - 0xB) < 2U)) {
                    tracking_part = (vars->child);
                    tracking_part_anim = (*(u8 *)((s8 *)(tracking_part) + 0x43));
                    switch (tracking_part_anim) {
                    case 0xA:
                        if ((moby_get_anim_value((void *) tracking_part) > 7.0f) && (moby_get_anim_value((void *) (vars->child)) < 12.0f)) {
                            (*(s32 *)((s8 *)(moby) + 0x98)) = 0;
                            coll_test_hit_at_bone((void *) (vars->child), 3, 4.0f, 50.0f, 0x8B0000, 0.0f, 0, 2, 0);
                            (*(s32 *)((s8 *)(moby) + 0x98)) = (s32) (*(s32 *)((s8 *)((*(void **)((s8 *)(moby) + 0x24))) + 0x10));
                        }
                        if ((*(u8 *)((s8 *)((vars->child)) + 0x60)) & 2) {
                            (vars->unk_34C) = 0;
                            orbit_update(moby, 9, 0, 4, 2, 1.0f);
                            (vars->unk_34C) = 1;
                        }
                        break;
                    case 9:
                        if ((moby_get_anim_value((void *) tracking_part) > 7.0f) && (moby_get_anim_value((void *) (vars->child)) < 12.0f)) {
                            (*(s32 *)((s8 *)(moby) + 0x98)) = 0;
                            coll_test_hit_at_bone((void *) (vars->child), 4, 4.0f, 50.0f, 0x8B0000, 0.0f, 0, 2, 0);
                            (*(s32 *)((s8 *)(moby) + 0x98)) = (s32) (*(s32 *)((s8 *)((*(void **)((s8 *)(moby) + 0x24))) + 0x10));
                        }
                        if ((*(u8 *)((s8 *)((vars->child)) + 0x60)) & 2) {
                            (vars->unk_34C) = 0;
                            orbit_update(moby, 0xA, 0, 4, 2, 1.0f);
                            (vars->unk_34C) = 1;
                        }
                        break;
                    default:
                        (vars->unk_34C) = 0;
                        orbit_update(moby, 9, 0, 4, 2, 1.0f);
                        (vars->unk_34C) = 1;
                        break;
                    }
                    (vars->unk_43A) = 1;
                } else if (((vars->unk_43A) != 0) && ((*(u8 *)((s8 *)((vars->child)) + 0x60)) & 2)) {
                    (vars->unk_43A) = 0;
                    (vars->unk_34C) = 0;
                    anim_frame = moby_get_anim_value(moby);
                    orbit_update(moby, (s32) (*(u8 *)((s8 *)(moby) + 0x43)), (s32) anim_frame, 4, 2, 1.0f);
                }
                } else {
                    (vars->unk_43A) = 0;
                    (vars->unk_34C) = 0;
                }
                third_part = vars->wreck_part;
                if ((*(u8 *)((s8 *)(third_part) + 0x60)) & 2) {
                    byte95 = (*(u8 *)((s8 *)(moby) + 0x95));
                    if ((u32) (byte95 - 4) >= 2U) {
                        byte95_low = byte95 & 0xFF;
                        if ((byte95_low != 8) && (byte95_low != 1) && (byte95_low != 2) && ((*(u8 *)((s8 *)(moby) + 0x20)) != 0x26)) {
                            if (math_random_int_below(5) != 0) {
                                anim_start_blended(vars->wreck_part, 0, 0, 0xA);
                            } else {
                                anim_start_blended(vars->wreck_part, 7, 0, 0xA);
                            }
                        }
                    }
                } else if (((*(u8 *)((s8 *)(third_part) + 0x43)) == 6) && ((*(u8 *)((s8 *)(moby) + 0x95)) != 8) && ((*(u8 *)((s8 *)(moby) + 0x20)) != 0x26)) {
                    anim_start_blended(third_part, 7, 0, 0xA);
                }
                if ((u32) ((*(u8 *)((s8 *)(moby) + 0x43)) - 0xB) < 2U) {
                    VecQuad *d;
                    do { d = &scratch[0].q; } while (0);
                    *d = *(VecQuad *)moby->position;
                    vec_scale_to_length(&scratch[1].q, vars->unk_200, 12.0f);
                    FastVecAdd(&scratch[1].q, &scratch[1].q, d);
                    if (CollLine(d, &scratch[1].q, 0x12, 0, 0) != 0) {
                        *(VecQuad *)moby->position = g_spawn_point;
                    }
                }
                if ((*(u8 *)((s8 *)(moby) + 0x20)) != 0x26) {
                    low_health_threshold = (f32) ((s16) (vars->info.max_health) / 3);
                    health = (vars->info.health);
                    if (health < low_health_threshold) {
                        if (g_space_ship_blended_value == 0) {
                            {
                                f32 ratio = health / (f32) ((s16) (vars->info.max_health) / 3);
                                g_space_ship_blended_value = g_space_ship_value_min + (s32) ((f32) (g_space_ship_value_max - g_space_ship_value_min) * ratio);
                            }
                            if (math_random_int_below(2) != 0) {
                                part_spawn_scatter((s32) moby, math_random_int_below(4), 0, g_space_ship_scatter_param);
                            } else {
                                part_spawn_scatter((vars->child), math_random_int_below(6), 0, g_space_ship_scatter_param);
                            }
                        } else {
                            fast_dec_word_timer(&g_space_ship_blended_value);
                        }
                    }
                }
        }
    }
}
