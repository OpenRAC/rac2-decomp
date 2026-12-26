/* func_L22_0039D708 needs its own unit: -G8 (sda reads), -frac2-qcopy with
 * -frac2-qcopy-barrier, -frac2-keep-block-order, -frac2-gcse-unsplit-edges,
 * -frac2-sticky-volatile-refs (case 3's a0 in the bc1f slot) and
 * -frac2-hazard-labels (two branches target the nop before a bc1f).
 * The one-pass `do { d = &scratch[0].q; } while (0);` before the 0x43 copy
 * keeps the addiu of sp+32 ahead of the reload, as retail's delay slot has it.
 */
#include "common.h"
#include "structs/moby.h"
typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; unsigned char b[16]; unsigned short h[8]; } ScratchD708;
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
#define M2C_FIELD(expr, type, offset) (*(type)((s8 *)(expr) + (offset)))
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
extern s32 WalkPathIsClear(s8 *, s8 *, s128 *);
extern void WalkPathPickNext(s8 *, s32, s32, f32);
extern void pickup_update_spawned(s8 *);
extern s32 pickup_find_nearest_needed(s8 *, s128 *);
extern void space_ship_align_parts_at_end(s8 *);
extern void space_ship_pick_next_lane_to_check(s8 *);
extern void space_ship_tilt_attached_part(s8 *);
extern void part_spray_thruster(s8 *, s32, s32);
extern void stat_restore_random(s8 *);
extern void part_spawn_scatter(s32, s32, s32, f32);
extern s32 g_pad_held_flags __attribute__((nosda));
extern s8 g_space_ship_flag __attribute__((nosda));
extern unsigned char g_hero_state[];
extern s16 g_platform_mode __attribute__((nosda));
extern s32 g_ship_progress_count __attribute__((nosda));
extern s32 g_hero_moby __attribute__((nosda));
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
extern s128 g_spawn_point __attribute__((nosda));
extern s8 *g_ship_path_table[];
extern s32 g_ship_model_marker __attribute__((nosda));

/* The moby vars block (temp_s6): only the 0x448 member is named. */
typedef struct { u8 pad[0x448]; void *p448; } VarsD708;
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
    s128 *lane_target;
    s128 *hero_position;
    s128 *vec3;
    s128 *vec4;
    s128 *vec5;
    s128 *vec6;
    s128 offset_quad;
    u8 *base9;
    u8 *base10;
    f32 anim_frame;
    void *hit;
    s32 attack_mode_now;
    f32 velocity_length;
    s32 saved_word;
    u8 *hero_state;
    u8 *hero_state_end;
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
    void *hero;
    void *probe_axis_a;
    void *probe_axis_b;
    void *vars;
    void *target_vars;
    void *end_effect;
    void *exploded_part;
    void *ptr25;
    void *listed_moby;
    void *other_moby;

    /* Before the fight starts: wait for, or set off, the intro using the moby of class 3950. */
    if (g_space_ship_init_flag == 0) {
        g_pad_held_flags = 0;
        if ((g_space_ship_target_moby == NULL) && (g_hero_l22_mode_state != 2) && (M2C_FIELD(moby, u8 *, 0x20) == 0)) {
            for (listed_moby = g_trigger_event_list_head; listed_moby != NULL; listed_moby = M2C_FIELD(listed_moby, void **, 0x28)) {
                if (M2C_FIELD(listed_moby, s16 *, 0xAA) == 0xF6E /* moby class 3950 */) {
                    g_space_ship_target_moby = listed_moby;
                    M2C_FIELD(listed_moby, u8 *, 0x30) = 0xFF;
                    target_vars = M2C_FIELD(g_space_ship_target_moby, void **, 0x68);
                    M2C_FIELD(target_vars, s8 *, 8) = 0;
                    M2C_FIELD(target_vars, s8 *, 0xA) = 0;
                    M2C_FIELD(target_vars, s8 *, 0xC) = -1;
                }
            }
            M2C_FIELD(M2C_FIELD(g_space_ship_target_moby, void **, 0x68), s8 *, 8) = 0;
            moby_set_flag_bit(g_space_ship_target_moby, 1);
            moby_set_state(moby, 0x27, 0xB);
            FadeToBlack(0);
            M2C_FIELD(moby, u16 *, 0x34) = (u16) (M2C_FIELD(moby, u16 *, 0x34) | 0x41);
            return;
        }
        if (M2C_FIELD(moby, u8 *, 0x20) == 0x27) {
            for (other_moby = g_trigger_event_list_head; other_moby != NULL; other_moby = M2C_FIELD(other_moby, void **, 0x28)) {
                if (M2C_FIELD(other_moby, s16 *, 0xAA) == 0xF6E /* moby class 3950 */) {
                    return;
                }
            }
            g_space_ship_target_moby = NULL;
            g_space_ship_init_flag = 1;
            moby_set_state(moby, 0, -1);
            M2C_FIELD(moby, u16 *, 0x34) = (u16) (M2C_FIELD(moby, u16 *, 0x34) & 0xFFBE);
            return;
        }
    }
    {
        vars = M2C_FIELD(moby, void **, 0x68);
        fast_dec_word_timer(&g_space_ship_boost_timer);
        if (g_space_ship_boost_timer != 0) {
            M2C_FIELD(moby, u8 *, 0xA8) = 0xFF;
        }
        damage_hit = moby_get_hit(moby, 0x30000, 1);
        space_ship_init_and_update(moby);
        if (g_space_ship_timer >= 0xC9) {
            space_ship_align_parts_at_end(moby);
        } else {
            if (g_space_ship_timer == 0) {
                g_space_ship_difficulty += 1;
            }
            if (M2C_FIELD(moby, u8 *, 0x20) != 0) {
                {
                    f32 x = M2C_FIELD(vars, f32 *, 0x330);
                    f32 y = M2C_FIELD(vars, f32 *, 0x334);
                    f32 z = M2C_FIELD(vars, f32 *, 0x338);
                    f32 w = M2C_FIELD(vars, f32 *, 0x33C);
                    g_space_ship_param_x = x;
                    g_space_ship_param_y = y;
                    g_space_ship_param_z = z;
                    g_space_ship_param_w = w;
                }
                space_ship_pick_next_lane_to_check(moby);
                if (g_space_ship_pending_flag != 0) {
                    vec_scale_to_length(&scratch[3].q, moby->rot_rows, -10.0f);
                    scratch[3].f[3] = 5627.925f;
                    make_hit_descriptor((s32) &workspace.pair.first.query_view.query, g_hero_moby, 0x10000, 20.0f, (s32) &scratch[3].q);
                    QueueMobyImpact(moby, &workspace.pair.first.query_view.query);
                    g_space_ship_pending_flag = 0;
                }
            }
            health_int = (s32) M2C_FIELD(vars, f32 *, 0x20);
            g_space_ship_active_flag = 0;
            M2C_FIELD(vars, s16 *, 0x41C) = (health_int < ((s32) (g_space_ship_max_health * 2) / 3)) && (((s32) g_space_ship_max_health / 6) < health_int);
            if ((damage_hit != NULL) && (M2C_FIELD(damage_hit, s32 *, 0x20) != g_hero_moby)) {
                M2C_FIELD(vars, s32 *, 0x4EC) = 0;
            }
            if (((u32) (M2C_FIELD(moby, u8 *, 0x95) - 4) < 2U) && (((u32) (M2C_FIELD(moby, u8 *, 0x43) - 0xB) < 2U) == 0)) {
                facing_hero = moby_check_target_point_from_offset(moby, (s128 *) (g_hero_state + 0x80));
                M2C_FIELD(vars, s32 *, 0x3D0) = facing_hero;
            } else {
                FastVecSub(&scratch[0].q, (s128 *) (g_hero_state + 0x80), moby->position);
                angle_to_hero = moby_measure_step_angle(moby, &scratch[0].q, NULL);
                M2C_FIELD(vars, s32 *, 0x3D4) = 0;
                M2C_FIELD(vars, s32 *, 0x3D0) = 0;
                if (angle_to_hero <= 0.7853982f) {
                    M2C_FIELD(vars, s32 *, 0x3D0) = 1;
                }
                if (angle_to_hero <= 1.0471976f) {
                    M2C_FIELD(vars, s32 *, 0x3D4) = 1;
                }
            }
            if ((damage_hit != NULL) && (M2C_FIELD(vars, s32 *, 0x3D0) == 0)) {
                M2C_FIELD(vars, s16 *, 0x350) = 0;
            }
            hero_position = (s128 *) (g_hero_state + 0x80);
            hero_surface_point = vars + 0x3F0;
            M2C_FIELD(vars, s128 *, 0x3F0) = (s128) M2C_FIELD(hero_position, s128 *, 0);
            ship_surface_point = vars + 0x400;
            arena_push_point_out(hero_surface_point, 0.0f);
            M2C_FIELD(vars, s128 *, 0x400) = *(s128 *)moby->position;
            arena_push_point_out(ship_surface_point, 0.0f);
            M2C_FIELD(vars, f32 *, 0x410) = gravity_get_center_distance(moby->position);
            M2C_FIELD(vars, f32 *, 0x414) = gravity_get_center_distance(M2C_FIELD(hero_position, s32 *, 0x2210) + 0x10);
            M2C_FIELD(vars, f32 *, 0x3DC) = fast_vec_dist(hero_position, moby->position);
            M2C_FIELD(vars, f32 *, 0x3E0) = fast_vec_dist(hero_surface_point, ship_surface_point);
            if (M2C_FIELD(vars, f32 *, 0x3DC) < 50.0f) {
                M2C_FIELD(vars, s32 *, 0x3D8) = WalkPathIsClear(moby, moby->position, hero_position);
            } else {
                M2C_FIELD(vars, s32 *, 0x3D8) = 0;
            }
            if (M2C_FIELD(vars, s32 *, 0x344) != 0) {
                hero_state = g_hero_state;
                M2C_FIELD(hero_state, s16 *, 0x1DC) = 0x7D00;
                moby_set_state(moby, 0x26, 0xA);
                M2C_FIELD(hero_state, s32 *, 0x2294) = 0;
                cancel_hero_item_animation();
                release_moby_animation_slot(M2C_FIELD(hero_state, void **, 0x2290), hero_state + 0x1870);
                M2C_FIELD(hero_state, s32 *, 0x187C) = 0;
                hero_l22_set_move_state(0, 1);
                M2C_FIELD(vars, s32 *, 0x344) = 0;
            }
            damage_phase = M2C_FIELD(vars, u16 *, 0x41E);
            if ((M2C_FIELD(vars, s16 *, 0x41E) == 0) && (M2C_FIELD(vars, f32 *, 0x20) < (f32) ((s32) (g_space_ship_max_health * 2) / 3)) && (M2C_FIELD(vars, s16 *, 0x468) == 0)) {
                M2C_FIELD(vars, s16 *, 0x41E) = 1;
                g_space_ship_mode = 1;
                g_space_ship_active_flag = 1;
                M2C_FIELD(vars, s16 *, 0x468) = 1;
            } else if (((s16) damage_phase == 1) && (M2C_FIELD(vars, f32 *, 0x20) < (f32) ((s32) g_space_ship_max_health / 3)) && (M2C_FIELD(vars, s16 *, 0x46A) == 0)) {
                saved_word = g_space_ship_saved_word;
                M2C_FIELD(vars, s16 *, 0x41E) = 2;
                g_space_ship_mode = 2;
                {
                    s32 one = (s16) damage_phase;
                    g_space_ship_active_flag = one;
                    M2C_FIELD(vars, s32 *, 0x464) = saved_word;
                    M2C_FIELD(vars, s16 *, 0x46A) = one;
                }
            }
            swept_part = M2C_FIELD(vars, s32 *, 0x440);
            coll_sweep_from_object(swept_part, swept_part + 0x10, 0x04000000, 5.4f, 1.0f, 1.0f, 0, 1, 0);
            /* Behaviour is chosen in two steps: first on the byte at +0x95, then on the ship's
               state. */
            byte95_case = M2C_FIELD(moby, u8 *, 0x95);
            switch (byte95_case) {                    /* switch 1 */
            case 0:                                 /* switch 1 */
                if ((M2C_FIELD(vars, f32 *, 0x3DC) < 35.0f) && (M2C_FIELD(vars, s32 *, 0x3D4) != 0) && (M2C_FIELD(vars, s32 *, 0x3D8) != 0)) {
                    if ((M2C_FIELD(vars, s32 *, 0x418) != 0) && (M2C_FIELD(moby, u8 *, 0x20) != 0xF)) {
                        moby_set_state(moby, 6, 4);
                    } else if ((M2C_FIELD(vars, s32 *, 0x464) != 0) && (M2C_FIELD(vars, s16 *, 0x41E) == 2)) {
                        moby_set_state(moby, 0x13, 9);
                    } else if (M2C_FIELD(vars, s16 *, 0x41C) == 0) {
                        if ((M2C_FIELD(g_space_ship_pickup_slots, s32 *, 0xC) != 0) || (M2C_FIELD(g_space_ship_pickup_slots, s32 *, 8) != 0)) {
                            moby_set_state(moby, 0x1D, 3);
                        } else if (math_random_int_below(2) == 0) {
                            moby_set_state(moby, 0x12, 9);
                        } else if (M2C_FIELD(vars, s16 *, 0x41E) == 0) {
                            moby_set_state(moby, 0x1C, 3);
                        } else {
                            moby_set_state(moby, 0x12, 9);
                        }
                    } else if (M2C_FIELD(vars, f32 *, 0x20) <= (f32) ((s32) g_space_ship_max_health / 6)) {
                        moby_set_state(moby, 0x12, 9);
                    } else if ((M2C_FIELD(vars, s16 *, 0x32A) / 2 < M2C_FIELD(g_space_ship_pickup_slots, s32 *, 0xC)) || (M2C_FIELD(vars, s16 *, 0x32E) / 2 < M2C_FIELD(g_space_ship_pickup_slots, s32 *, 8))) {
                        moby_set_state(moby, 0x1D, 3);
                    } else if ((math_random_int_below(2) == 0) && ((M2C_FIELD(g_space_ship_pickup_slots, s32 *, 0xC) != 0) || (M2C_FIELD(g_space_ship_pickup_slots, s32 *, 8) != 0))) {
                        moby_set_state(moby, 0x1D, 3);
                    } else if ((math_random_int_below(2) != 0) && (M2C_FIELD(vars, s16 *, 0x41E) == 0)) {
                        moby_set_state(moby, 0x1C, 3);
                    } else if (M2C_FIELD(vars, f32 *, 0x3DC) < 55.0f) {
                        moby_set_state(moby, 0x12, 9);
                    }
                }
                break;
            case 9:                                 /* switch 1 */
                if (((u16) M2C_FIELD(moby, u16 *, 0x96) >= 0x2EU) && (space_ship_is_aligned_with_target(moby) != 0)) {
                    if ((M2C_FIELD(vars, s16 *, 0x41E) != 2) || (M2C_FIELD(vars, s32 *, 0x464) == 0)) {
                        orbit_update(moby, 0xD, 0, 4, 3, g_space_ship_orbit_arg);
                        moby_set_state(moby, 0x1F, 4);
                    }
                }
                break;
            case 3:                                 /* switch 1 */
                if (M2C_FIELD(vars, s32 *, 0x418) != 0) {
                    moby_set_state(moby, 6, 4);
                } else if (M2C_FIELD(vars, f32 *, 0x20) <= (f32) ((s32) g_space_ship_max_health / 6)) {
                    moby_set_state(moby, 0x12, 9);
                }
                break;
            case 4:                                 /* switch 1 */
                if (M2C_FIELD(vars, s32 *, 0x418) != 0) {
                    moby_set_state(moby, 6, 4);
                } else if (((M2C_FIELD(vars, s32 *, 0x464) != 0) && (M2C_FIELD(vars, s16 *, 0x41E) == 2))
                        || (M2C_FIELD(vars, f32 *, 0x20) <= (f32) ((s32) g_space_ship_max_health / 6))
                        || ((g_platform_mode >= 0x15) && (M2C_FIELD(moby, u8 *, 0x20) == 0x1E))) {
                    moby_set_state(moby, 0x12, 9);
                }
                break;
            case 6:                                 /* switch 1 */
                if (M2C_FIELD(vars, s32 *, 0x418) == 0) {
                    moby_set_state(moby, 0x1E, 4);
                }
                break;
            case 5:                                 /* switch 1 */
                part_spray_thruster(moby, 2, 1);
                part_spray_thruster(moby, 3, 0);
                break;
            case 8:                                 /* switch 1 */
                velocity_length = FastVecLength(((s128 *) (vars + 0xE0)));
                if (velocity_length > 0.0f) {
                    offset_quad = 0;
                    if (M2C_FIELD(vars, f32 *, 0x410) < g_planet_radius) {
                        arena_push_point_out(moby->position, 0.0f);
                        offset_quad = 0;
                    }
                    scratch[2].q = offset_quad;
                    scratch[2].f[2] = M2C_FIELD(vars, f32 *, 0x94);
                    offset_quad = scratch[2].q;
                    scratch[1].q = offset_quad;
                    matrix_mul_vec3(&scratch[1].q, &scratch[1].q, moby->rot_rows);
                    FastVecAdd(&scratch[1].q, &scratch[1].q, moby->position);
                    vec_scale_to_length(&scratch[0].q, ((s128 *) (vars + 0xE0)), 4.0f);
                    FastVecAdd(&scratch[1].q, &scratch[1].q, &scratch[0].q);
                    coll_sweep_from_object((s32) moby, (s32) &scratch[1].q, 0x90000, 5.0f, 100.0f, 0.0f, 0, 1, 0);
                }
                if (flag_set_second_pending(moby) != 0) {
                    M2C_FIELD(vars, s16 *, 0x26) = 0x1E;
                    if (damage_hit != NULL) {
                        if ((FastVecLength(((s128 *) (vars + 0xE0))) > 0.0f) && ((M2C_FIELD(vars, f32 *, 0x20) - M2C_FIELD(damage_hit, f32 *, 0x2C)) <= 0.0f)) {
                            vec_scale_to_length(((s128 *) (vars + 0xE0)), ((s128 *) (vars + 0xE0)), 0.6f);
                        }
                        if (M2C_FIELD(damage_hit, f32 *, 0x2C) == 50.0f) {
                            snd_start_in_slot(0x13, 0, 0);
                        }
                        if ((M2C_FIELD(g_hero_moby, u8 *, 0x43) == 4) && (M2C_FIELD(damage_hit, s32 *, 0x20) == g_hero_moby)) {
                            FastVecSub(&scratch[0].q, vars + 0x400, vars + 0x3F0);
                            vec_scale_to_length(((s128 *) (vars + 0xE0)), &scratch[0].q, g_space_ship_move_length);
                            SpawnExplosion(M2C_FIELD(vars, s32 *, 0x440) + 0x10, 1, 0xA, 0xA, 0xA, 0x14, 0x32, 0, 1.2f, 20.0f, 0, 1, 0, 0);
                        }
                    }
                    orbit_update(moby, (s32) M2C_FIELD(moby, u8 *, 0x43), 0, 4, 2, 1.0f);
                    anim_start_blended(((VarsD708 *) vars)->p448, 6, 0, 4);
                    M2C_FIELD(M2C_FIELD(vars, s32 *, 0x440), f32 *, 0x48) = 0.9f;
                    M2C_FIELD(moby, f32 *, 0x48) = 0.9f;
                    ship_anim = M2C_FIELD(moby, u8 *, 0x43);
                    if ((ship_anim == 4) || (ship_anim == 8)) {
                        player_slot_clear_object((s32) moby);
                    }
                } else if ((M2C_FIELD(((VarsD708 *) vars)->p448, u8 *, 0x60) & 2) && (math_random_int_below(3) == 0)) {
                    anim_start_blended(((VarsD708 *) vars)->p448, 7, 0, 4);
                }
                if (M2C_FIELD(vars, s16 *, 0x43A) == 0) {
                    M2C_FIELD(vars, s16 *, 0x350) = 0;
                }
                M2C_FIELD(vars, f32 *, 0x3E4) = M2C_FIELD(vars, f32 *, 0x3E8) = 0.0f;
                action_flags = moby_dispatch_action_by_kind(moby, vars + 0x60);
                if (action_flags & 1) {
                    M2C_FIELD(vars, s32 *, 0x344) = 1;
                } else if (action_flags & 2) {
                    M2C_FIELD(vars, s32 *, 0x37C) = 0xF0;
                    moby_set_state(moby, 5, 0);
                    orbit_update(moby, 0, 0, 4, 3, 1.0f);
                }
                goto block_184;
            case 10:                                /* switch 1 */
                hero_state_end = g_hero_state;
                M2C_FIELD(hero_state_end, s16 *, 0x1E0) = 0xA;
                end_effect = M2C_FIELD(vars, void **, 0x388);
                M2C_FIELD(end_effect, u16 *, 0x34) = (u16) (M2C_FIELD(end_effect, u16 *, 0x34) | 0x41);
                if (flag_set_first_pending(moby) != 0) {
                    if ((M2C_FIELD(vars, s32 *, 0x4EC) != 0) && (g_item_enabled_flags[8] == 0)) {
                        g_item_enabled_flags[8] = 1;
                        snd_play_from_global_bank(1, 0, NULL);
                        value_set_entry_by_index(0x1233, -1);
                        g_trigger_event_flag = 1;
                    }
                    FadeToBlack(g_space_ship_fade_time);
                    goto block_183;
                }
                frames_in_state = M2C_FIELD(moby, u16 *, 0x96);
                half_fade_time = (s32) g_space_ship_fade_time / 2;
                if (half_fade_time < (s32) frames_in_state) {
                    if ((math_is_value_within_step(moby, 27.0f) != 0) && ((M2C_FIELD(moby, u16 *, 0x34) ^ 1) & 1) && ((((s32) g_space_ship_fade_time / 2) - 4) < (s32) M2C_FIELD(moby, u16 *, 0x96))) {
                        coll_sweep_from_object((s32) moby, (s32) moby->position, 0x90000, 25.0f, 100.0f, 0.0f, 0, 1, 0);
                        moby_aim_at_target_offset(moby, hero_state_end + 0x80);

                        SetDeathBits(moby, 0, 3);
                        part_spawn_explosion_with_sparks(moby, moby->position, 2.0f, 7.0f, -1);
                        for (part_debris_index = 0; part_debris_index < 5; part_debris_index++) {
                            vec_random_direction(&scratch[0].q, g_space_ship_random_dir_a * 0.016666668f, g_space_ship_random_dir_b * 0.016666668f);
                            scratch[0].f[2] = math_fabs(scratch[0].f[2]) * g_space_ship_z_scale;
                            matrix_mul_vec3(&scratch[0].q, &scratch[0].q, M2C_FIELD(vars, s32 *, 0x440) + 0xC0);
                            debris_part = M2C_FIELD(vars, s32 *, 0x440);
                            part_debris = cam_moby_create((void *) debris_part, 1, (s32) M2C_FIELD(debris_part, s16 *, 0xAA), part_debris_index, debris_part + 0x10, debris_part + 0xF0, &scratch[0].q, 0xFF, 30.0f, 15.0f);
                            *(s32 **)((s8 *)part_debris + 0x64) = &g_ship_model_marker;
                        }
                        for (ship_debris_index = 0; ship_debris_index < 2; ship_debris_index++) {
                            vec_random_direction(&scratch[0].q, g_space_ship_random_dir_a * 0.016666668f, g_space_ship_random_dir_b * 0.016666668f);
                            scratch[0].f[2] = math_fabs(scratch[0].f[2]) * g_space_ship_z_scale;
                            matrix_mul_vec3(&scratch[0].q, &scratch[0].q, ((void *) moby->rot_rows));
                            ship_debris = cam_moby_create(moby, 1, (s32) M2C_FIELD(moby, s16 *, 0xAA), ship_debris_index, moby->position, ((void *) moby->rot), &scratch[0].q, 0xFF, 30.0f, 15.0f);
                            *(s32 **)((s8 *)ship_debris + 0x64) = &g_ship_model_marker;
                        }
                        SpawnExplosion(M2C_FIELD(vars, s32 *, 0x440) + 0x10, 0, 0x73, 0x50, 0x46, 0x4E, 0x4B, 1, 7.5f, 20.0f, 1, 1, 0, 0);
                        SpawnExplosion(moby->position, 1, 0x2D, 0x28, 0x28, 0x28, 0x3A, 1, 3.0f, 20.0f, 1, 1, 0, 0);
                        M2C_FIELD(moby, u16 *, 0x34) = (u16) (M2C_FIELD(moby, u16 *, 0x34) | 0x41);
                        wreck_effect = M2C_FIELD(vars, void **, 0x388);
                        M2C_FIELD(wreck_effect, u16 *, 0x34) = (u16) (M2C_FIELD(wreck_effect, u16 *, 0x34) | 0x41);
                        hidden_part = M2C_FIELD(vars, s32 *, 0x440);
                        M2C_FIELD(hidden_part, u16 *, 0x34) = (u16) (M2C_FIELD(hidden_part, u16 *, 0x34) | 0x41);
                        second_part = M2C_FIELD(vars, void **, 0x444);
                        M2C_FIELD(second_part, u16 *, 0x34) = (u16) (M2C_FIELD(second_part, u16 *, 0x34) | 0x41);
                        wreck_part = ((VarsD708 *) vars)->p448;
                        M2C_FIELD(wreck_part, s128 *, 0x10) = *(s128 *)moby->position;
                        anim_start_blended(wreck_part, 6, 0, 4);
                        {
                            f32 v = g_space_ship_float_param_a;
                            M2C_FIELD(((VarsD708 *) vars)->p448, f32 *, 0x48) = 3.2f;
                            g_space_ship_speed_param = v;
                            arena_push_point_out(((VarsD708 *) vars)->p448 + 0x10, v);
                        }
                        goto block_183;
                    }
                    late_frames = M2C_FIELD(moby, u16 *, 0x96);
                    if (late_frames >= 0x169U) {
                        DeleteMoby(M2C_FIELD(vars, void **, 0x388));
                        M2C_FIELD(vars, void **, 0x388) = NULL;
                        DeleteMoby((void *) M2C_FIELD(vars, s32 *, 0x440));
                        M2C_FIELD(vars, s32 *, 0x440) = 0;
                        DeleteMoby(M2C_FIELD(vars, void **, 0x444));
                        M2C_FIELD(vars, void **, 0x444) = NULL;
                        DeleteMoby(((VarsD708 *) vars)->p448);
                        ((VarsD708 *) vars)->p448 = NULL;
                        level_store_value_pair(0, 0);
                        g_space_ship_flag = 1;
                        level_set_dependent_value();
                        DeleteMoby(moby);
                        return;
                    } else {
                        if ((late_frames >= 0x105U) && (M2C_FIELD(moby, u16 *, 0x34) & 1) && (falling_part = ((VarsD708 *) vars)->p448, (((M2C_FIELD(falling_part, u16 *, 0x34) ^ 1) & 1) != 0))) {
                            wreck_height = g_space_ship_speed_param - g_space_ship_float_param_b;
                            g_space_ship_speed_param = wreck_height;
                            if (wreck_height > 0.0f) {
                                arena_push_point_out(falling_part + 0x10, wreck_height);
                                M2C_FIELD(((VarsD708 *) vars)->p448, f32 *, 0x48) = 3.2f;
                                func_002A05A8(((VarsD708 *) vars)->p448);
                                func_002A0F48(((VarsD708 *) vars)->p448);
                            } else {
                                if ((M2C_FIELD(falling_part, u16 *, 0x34) ^ 1) & 1) {
                                    FastVecScale(&scratch[0].q, falling_part + 0xC0, 2.2f);
                                    FastVecAdd(&scratch[0].q, &scratch[0].q, ((VarsD708 *) vars)->p448 + 0x10);
                                    arena_push_point_out(&scratch[0].q, 0.5f);
                                    SpawnExplosion(&scratch[0].q, 1, 0xA, 0xA, 0xA, 0xA, 0x14, 0, 0.9f, 20.0f, 0, 0, 0, 0);
                                    PlayMobySound(g_space_ship_sound_a, 0, moby);
                                    exploded_part = ((VarsD708 *) vars)->p448;
                                    M2C_FIELD(exploded_part, u16 *, 0x34) = (u16) (M2C_FIELD(exploded_part, u16 *, 0x34) | 0x41);
                                }
                            }
                        } else {
                            if (!(M2C_FIELD(moby, u16 *, 0x96) & 7) && ((M2C_FIELD(moby, u16 *, 0x34) ^ 1) & 1)) {
                                if (math_random_int_below(2) != 0) {
                                    moby_transform_joint_to_world((s32) moby, math_random_int_below(4), (s32) &scratch[0].q);
                                } else {
                                    moby_transform_joint_to_world(M2C_FIELD(vars, s32 *, 0x440), math_random_int_below(6), (s32) &scratch[0].q);
                                }
                                SpawnExplosion(&scratch[0].q, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 0, math_random_float_range(1.0f, 1.9f), 20.0f, 0, 0, 0, 0);
                            }
                            if (!(M2C_FIELD(moby, u16 *, 0x96) & 0xF) && ((M2C_FIELD(moby, u16 *, 0x34) ^ 1) & 1)) {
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
                        scratch[4].q = M2C_FIELD(g_space_ship_scratch_vectors, s128 *, 0);
                        scratch[5].q = M2C_FIELD(g_space_ship_scratch_vectors, s128 *, 0x10);
                        scratch[6].q = M2C_FIELD(g_space_ship_scratch_vectors, s128 *, 0x20);
                        qzero_nc(&scratch[7].q);
                        mat_get_euler_angles(&workspace.pair.second, &scratch[0].q);
                        ship_position = moby->position;
                        SetCamera5Pose(g_camera_l22_position, &scratch[0].q, 1, 0, 0);
                        orbit_update(moby, 0xE, 0, 4, 3, 0.6f);
                        M2C_FIELD(vars, f32 *, 0x138) = 0.01f;
                        FastVecSub(&scratch[7].q, vars + 0x3F0, ship_position);
                        vec_scale_to_length(&scratch[6].q, &scratch[7].q, -(g_space_ship_scale * 33.0f));
                        FastVecAdd(&scratch[6].q, &scratch[6].q, ship_position);
                        arena_push_point_out(&scratch[6].q, 2.0f);
                        vec_scale_to_length(&scratch[5].q, &scratch[7].q, -(g_space_ship_scale * 55.0f));
                        FastVecAdd(&scratch[5].q, &scratch[5].q, ship_position);
                        arena_push_point_out(&scratch[5].q, g_space_ship_scale * 45.0f);
                        vec_scale_to_length(&scratch[7].q, &scratch[7].q, 1.0f);
                        scratch[0].q = scratch[7].q;
                        {
                            u8 *g = g_hero_state;
                            scratch[1].q = M2C_FIELD(M2C_FIELD(g, void **, 0x2290), s128 *, 0xD0);
                        }

                        qzero_nc(&scratch[3].q);
                        FastVecCross(&scratch[2].q, &scratch[0].q, &scratch[1].q);
                        mat_get_euler_angles(&workspace.pair.first.matrix, &scratch[4].q);
                        cam_set_state_rotation(&scratch[4].q);
                        object_copy_vector_to_selected(&scratch[5].q);
                    } else if (crash_frame < (s32) frames_in_state) {
                        scratch[1].q = M2C_FIELD(g_space_ship_scratch_vectors, s128 *, 0);
                        scratch[2].q = M2C_FIELD(g_space_ship_scratch_vectors, s128 *, 0x10);
                        scratch[3].q = M2C_FIELD(g_space_ship_scratch_vectors, s128 *, 0x20);
                        qzero_nc(&scratch[4].q);
                        mat_get_euler_angles(&workspace.shifted.basis, &workspace.shifted.rotation);
                        SetCamera5Pose(g_camera_l22_position, &scratch[0].q, 1, 0, 0);
                        FastVecSub(&scratch[0].q, moby->position, g_camera_l22_position);
                        vec_scale_to_length(&scratch[0].q, &scratch[0].q, 1.0f);
                        scratch[2].q = M2C_FIELD(moby, s128 *, 0xE0);
                        qzero_nc(&scratch[3].q);
                        hero = g_hero_state;
                        vec_scale_to_length(&scratch[0].q, &scratch[0].q, 1.0f);
                        vec_scale_to_length(&scratch[2].q, &scratch[2].q, 1.0f);
                        FastVecCross(&scratch[1].q, &scratch[0].q, &scratch[2].q);
                        vec_scale_to_length(&scratch[1].q, &scratch[1].q, 1.0f);
                        mat_get_euler_angles(&workspace.pair.first.matrix, &scratch[4].q);
                        cam_set_state_rotation(&scratch[4].q);
                        FadeToBlack(1);
                        part_init_effect_record(&workspace.collision.query, M2C_FIELD(hero, s32 *, 0x2290), 0xB0000, 50.0f);
                        scratch[6].b[8] = 7;
                        scratch[6].b[9] = 1;

                        scratch[6].h[5] = M2C_FIELD(M2C_FIELD(hero, s32 *, 0x2290), u16 *, 0xAA);
                        coll_sweep_from_object((s32) moby, (s32) g_camera_l22_position, 0x90000, 10.0f, 100.0f, 0.0f, 0, 1, 0);
                        probe_axis_a = g_camera_l22_position + 0x240;
                        CollLine(g_camera_l22_position, M2C_FIELD(vars, s32 *, 0x440) + 0x10, 0x10, 0, &workspace.collision.query);
                        probe_axis_b = g_camera_l22_position + 0x250;
                        FastVecScale(&hero_probe_start, M2C_FIELD(hero, s32 *, 0x2290) + 0xE0, 4.0f);
                        FastVecAdd(&hero_probe_start, &hero_probe_start, hero + 0x80);
                        CollLine(&hero_probe_start, M2C_FIELD(vars, s32 *, 0x440) + 0x10, 0x10, 0, &workspace.collision.query);
                        side_offset = g_space_ship_scale * 6.875f;
                        negative_side_offset = -side_offset;
                        FastVecScale(&side_probe_start, probe_axis_a, side_offset);
                        FastVecAdd(&side_probe_start, &side_probe_start, g_camera_l22_position);
                        CollLine(&side_probe_start, M2C_FIELD(vars, s32 *, 0x440) + 0x10, 0x10, 0, &workspace.collision.query);
                        FastVecScale(&side_probe_start, probe_axis_a, negative_side_offset);
                        FastVecAdd(&side_probe_start, &side_probe_start, g_camera_l22_position);
                        CollLine(&side_probe_start, M2C_FIELD(vars, s32 *, 0x440) + 0x10, 0x10, 0, &workspace.collision.query);
                        FastVecScale(&side_probe_start, probe_axis_b, side_offset);
                        FastVecAdd(&side_probe_start, &side_probe_start, g_camera_l22_position);
                        CollLine(&side_probe_start, M2C_FIELD(vars, s32 *, 0x440) + 0x10, 0x10, 0, &workspace.collision.query);
                        FastVecScale(&side_probe_start, probe_axis_b, negative_side_offset);
                        FastVecAdd(&side_probe_start, &side_probe_start, g_camera_l22_position);
                        CollLine(&side_probe_start, M2C_FIELD(vars, s32 *, 0x440) + 0x10, 0x10, 0, &workspace.collision.query);
                    } else {
                        FadeToBlack(1);
                    }
block_183:
                    qzero_nc(((s128 *) (vars + 0xE0)));
                    moby_call_helper_with_blocks(moby);
                    goto block_184;
                }
                break;
            }
block_184:
                ship_state = M2C_FIELD(moby, u8 *, 0x20);
                switch (ship_state) {                /* switch 2 */
                case 5:                             /* switch 2 */
                    if ((M2C_FIELD(vars, s32 *, 0x464) == 0) || (M2C_FIELD(vars, s16 *, 0x41E) != 2)) {
                        if (M2C_FIELD(vars, s16 *, 0x380) != 0) {
                            FastDecTimer((s32) (vars + 0x380));
                        } else {
                            range_value = g_space_ship_threshold;
                            M2C_FIELD(vars, s128 **, 0x3AC) = (s128 *) (g_hero_state + 0x80);
                            if ((M2C_FIELD(vars, f32 *, 0x3E0) < range_value) && (M2C_FIELD(vars, s16 *, 0x41E) == 0)) {
                                moby_set_state(moby, 6, 0);
                            } else {
                                moby_set_state(moby, 7, 0);
                            }
                        }
                        M2C_FIELD(vars, s32 *, 0x190) = 0;
                        orbit_update(moby, 0xC, 0, 4, 3, 1.0f);
                    } else {
                    case 18:                        /* switch 2 */
                        if ((M2C_FIELD(moby, u8 *, 0x94) != 0x12) && (M2C_FIELD(moby, u8 *, 0x43) != 0xB)) {
                            orbit_update(moby, 0xB, 0, 4, 3, 1.0f);
                        }
                        lane_find_point_ahead_of_ship(moby);
                        moby_set_state(moby, 0x13, 9);
                    }
                    break;
                case 19:                            /* switch 2 */
                    firing_part = M2C_FIELD(vars, s32 *, 0x440);
                    if (M2C_FIELD(firing_part, u8 *, 0x43) == 3) {
                        if ((M2C_FIELD(firing_part, u8 *, 0x60) & 2) && ((M2C_FIELD(g_space_ship_pickup_slots, s32 *, 8) == 0) || (M2C_FIELD(vars, f32 *, 0x3DC) > 70.0f))) {
                            orbit_update(moby, 0xB, (s32) moby_get_anim_value(moby), 4, 2, 1.0f);
                        } else if ((moby_get_anim_value((void *) M2C_FIELD(vars, s32 *, 0x440)) >= 4.0f) && (M2C_FIELD(vars, f32 *, 0x44C) < 4.0f)) {
                            space_ship_run_attached_part_effect(moby, 1, g_hero_moby, 0, 0);
                        } else if ((moby_get_anim_value((void *) M2C_FIELD(vars, s32 *, 0x440)) >= 2.0f) && (M2C_FIELD(vars, f32 *, 0x44C) < 2.0f)) {
                            space_ship_run_attached_part_effect(moby, 2, g_hero_moby, 0, 0);
                        }
                    } else if ((M2C_FIELD(vars, f32 *, 0x3DC) < 70.0f) && (M2C_FIELD(g_space_ship_pickup_slots, s32 *, 8) != 0) && (M2C_FIELD(vars, s32 *, 0x464) == 0)) {
                        orbit_update(moby, 3, 0, 4, 2, 1.0f);
                        anim_start_blended(((VarsD708 *) vars)->p448, 7, 0, 4);
                    }
                    if (fast_vec_dist(moby->position, M2C_FIELD(vars, s128 **, 0x3AC)) < 8.0f) {
                        moby_set_state(moby, 0x14, 9);
                        break;
                    }
                    WalkPathUpdate(moby);
                    if (((u16) M2C_FIELD(moby, u16 *, 0x96) >= 0x1FU) && (M2C_FIELD(vars, f32 *, 0x43C) <= M2C_FIELD(vars, f32 *, 0x140))) {
                        FastVecSub(&scratch[0].q, moby->position, (s128 *) (g_hero_state + 0x80));
                        vec_scale_to_length(&scratch[0].q, &scratch[0].q, 1.0f);
                        if ((FastVecDot(moby->rot_rows, &scratch[0].q) < -0.5f) && (FastVecLength(&scratch[0].q) < 10.0f)) {
                            moby_set_state(moby, 0x21, 9);
                            if (M2C_FIELD(g_space_ship_pickup_slots, s32 *, 0xC) != 0) {
                                M2C_FIELD(vars, s16 *, 0x3A6) = 3;
                            } else if (M2C_FIELD(g_space_ship_pickup_slots, s32 *, 8) != 0) {
                                M2C_FIELD(vars, s16 *, 0x3A6) = 3;
                            } else {
                                M2C_FIELD(vars, s16 *, 0x3A6) = 2;
                            }
                            M2C_FIELD(vars, s16 *, 0x350) = 0;
                        }
                    }
                    break;
                case 20:                            /* switch 2 */
                    if ((flag_set_first_pending(moby) != 0) && (M2C_FIELD(moby, u8 *, 0x43) == 4)) {
                        orbit_update(moby, 0, 0, 0x14, 3, 1.0f);
                    } else if ((u16) M2C_FIELD(moby, u16 *, 0x96) >= 0x1FU) {
                        if (pickup_find_nearest_needed(moby, &scratch[0].q) != 0) {
                            M2C_FIELD(vars, s128 *, 0x3B0) = (s128) scratch[0].q;
                            M2C_FIELD(vars, s128 **, 0x3AC) = (s128 *) (vars + 0x3B0);
                            moby_set_state(moby, 0x15, 9);
                            orbit_update(moby, 0xB, 0, 4, 3, 1.0f);
                        } else {
                            stat_restore_random(moby);
                            if ((((f32) ((s32) (g_space_ship_max_health * 2) / 3) <= M2C_FIELD(vars, f32 *, 0x20)) || (M2C_FIELD(vars, f32 *, 0x20) <= (f32) ((s32) g_space_ship_max_health / 6))
                                    || ((math_random_int_below(2) == 0) && ((M2C_FIELD(g_space_ship_pickup_slots, s32 *, 0xC) != 0) || (M2C_FIELD(g_space_ship_pickup_slots, s32 *, 8) != 0))))
                                && ((M2C_FIELD(vars, s32 *, 0x464) == 0) || (M2C_FIELD(vars, s16 *, 0x41E) != 2))) {
                                if (((f32) ((s32) g_space_ship_max_health / 6) < M2C_FIELD(vars, f32 *, 0x20))
                                        && ((M2C_FIELD(g_space_ship_pickup_slots, s32 *, 0xC) != 0) || (M2C_FIELD(g_space_ship_pickup_slots, s32 *, 8) != 0))
                                        && (math_random_int_below(5) == 0)) {
                                    moby_set_state(moby, 0x1D, 3);
                                } else {
                                    moby_set_state(moby, 5, 0);
                                }
                            } else if (M2C_FIELD(vars, f32 *, 0x3DC) < 55.0f) {
                                moby_set_state(moby, 0x12, 9);
                            }
                        }
                    }
                    break;
                case 21:                            /* switch 2 */
                    if (fast_vec_dist(moby->position, M2C_FIELD(vars, s128 **, 0x3AC)) < 8.0f) {
                        moby_set_state(moby, 0x16, 9);
                        orbit_update(moby, 0, 0, 0x14, 3, 1.0f);
                        break;
                    }
                    WalkPathUpdate(moby);
                    break;
                case 22:                            /* switch 2 */
                    if ((u16) M2C_FIELD(moby, u16 *, 0x96) >= 0x1FU) {
                        if (((f32) ((s32) (g_space_ship_max_health * 2) / 3) <= M2C_FIELD(vars, f32 *, 0x20)) || (M2C_FIELD(vars, f32 *, 0x20) <= (f32) ((s32) g_space_ship_max_health / 6))) {
                            moby_set_state(moby, 5, 0);
                        } else if (M2C_FIELD(vars, f32 *, 0x3DC) < 55.0f) {
                            moby_set_state(moby, 0x12, 9);
                        } else {
                            moby_set_state(moby, 0x14, 9);
                        }
                    }
                    break;
                case 7:                             /* switch 2 */
                    if (M2C_FIELD(vars, f32 *, 0x3E0) < 33.0f) {
                        moby_set_state(moby, 0x1E, 4);
                    } else {
                        WalkPathUpdate(moby);
                    }
                    break;
                case 6:                             /* switch 2 */
                    range_value = M2C_FIELD(vars, f32 *, 0x3E0);
                    if (M2C_FIELD(vars, s32 *, 0x418) != 0) {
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
                    if ((M2C_FIELD(vars, f32 *, 0x3E0) < g_space_ship_threshold) && (M2C_FIELD(vars, s32 *, 0x3D8) != 0)) {
                        moby_set_state(moby, 0x1E, 4);
                    }
                    M2C_FIELD(vars, s128 **, 0x3AC) = (s128 *) (g_hero_state + 0x80);
                    WalkPathUpdate(moby);
                    break;
                case 29:                            /* switch 2 */
                    if (flag_set_first_pending(moby) != 0) {
                        orbit_update(moby, 0xC, 0, 0x14, 3, 1.0f);
                    }
                    if ((M2C_FIELD(vars, f32 *, 0x3E0) < 29.0f) && (M2C_FIELD(vars, s32 *, 0x3D8) != 0)) {
                        moby_set_state(moby, 0x1E, 4);
                    }
                    M2C_FIELD(vars, s128 **, 0x3AC) = (s128 *) (g_hero_state + 0x80);
                    WalkPathUpdate(moby);
                    break;
                case 31:                            /* switch 2 */
                    attack_anim = M2C_FIELD(moby, u8 *, 0x43);
                    switch (attack_anim) {            /* switch 3; irregular */
                    case 9:                         /* switch 3 */
                        if ((moby_get_anim_value((void *) M2C_FIELD(vars, s32 *, 0x440)) > 7.0f) && (moby_get_anim_value((void *) M2C_FIELD(vars, s32 *, 0x440)) < 12.0f)) {
                            M2C_FIELD(moby, s32 *, 0x98) = 0;
                            coll_test_hit_at_bone((void *) M2C_FIELD(vars, s32 *, 0x440), 3, 4.0f, 10.0f, 0x10007, 1.0f, 0, 2, 0);
                            M2C_FIELD(moby, s32 *, 0x98) = (s32) M2C_FIELD(M2C_FIELD(moby, void **, 0x24), s32 *, 0x10);
                        }
                        if (M2C_FIELD(moby, u8 *, 0x60) & 2) {
                            WalkPathUpdate(moby);
                            orbit_update(moby, 0xA, 0, 4, 3, g_space_ship_orbit_arg);
                        }
                        if ((moby_get_anim_value(moby) > 0.0f) && (moby_get_anim_value(moby) < 23.0f)) {
                            moby_aim_at_target_offset(moby, (s128 *) (g_hero_state + 0x80));
                        }
                        break;
                    case 10:                        /* switch 3 */
                        if ((moby_get_anim_value((void *) M2C_FIELD(vars, s32 *, 0x440)) > 7.0f) && (moby_get_anim_value((void *) M2C_FIELD(vars, s32 *, 0x440)) < 12.0f)) {
                            M2C_FIELD(moby, s32 *, 0x98) = 0;
                            coll_test_hit_at_bone((void *) M2C_FIELD(vars, s32 *, 0x440), 4, 4.0f, 10.0f, 0x10007, 1.0f, 0, 2, 0);
                            M2C_FIELD(moby, s32 *, 0x98) = (s32) M2C_FIELD(M2C_FIELD(moby, void **, 0x24), s32 *, 0x10);
                        }
                        if (M2C_FIELD(moby, u8 *, 0x60) & 2) {
                            orbit_update(moby, 0xD, 0, 4, 3, g_space_ship_orbit_arg);
                        }
                        moby_aim_at_target_offset(moby, (s128 *) (g_hero_state + 0x80));
                        break;
                    case 13:                        /* switch 3 */
                        if (flag_set_first_pending(moby) != 0) {
                            g_space_ship_boost_timer = 0;
                        }
                        if (M2C_FIELD(moby, u8 *, 0x60) & 2) {
                            if ((g_space_ship_boost_timer != 0) && ((math_random_int_below(4) == 0) || ((f32) (g_ship_progress_count * 7) < M2C_FIELD(vars, f32 *, 0x20)))) {
                                if ((M2C_FIELD(vars, f32 *, 0x20) == (f32) M2C_FIELD(vars, s16 *, 0x326)) && (g_ship_progress_count < 0x64)) {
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
                        } else if (g_space_ship_anim_max < moby_get_anim_value((void *) M2C_FIELD(vars, s32 *, 0x440))) {
                            if (moby_get_anim_value((void *) M2C_FIELD(vars, s32 *, 0x440)) < g_space_ship_anim_min) {
                                moby_transform_joint_to_world(M2C_FIELD(vars, s32 *, 0x440), 4, (s32) &scratch[1].q);
                                moby_transform_joint_to_world(M2C_FIELD(vars, s32 *, 0x440), 3, (s32) &scratch[0].q);
                                FastVecAdd(&scratch[2].q, &scratch[0].q, &scratch[1].q);
                                FastVecScale(&scratch[2].q, &scratch[2].q, 0.5f);
                                M2C_FIELD(moby, s32 *, 0x98) = 0;
                                coll_sweep_from_object((s32) moby, (s32) &scratch[2].q, 0x10007, 4.0f, 100.0f, 14.5f, 0, 2, 0);
                                {
                                    u8 *g = g_hero_state;
                                    f32 reach = g_space_ship_reach;
                                    M2C_FIELD(moby, s32 *, 0x98) = (s32) M2C_FIELD(M2C_FIELD(moby, void **, 0x24), s32 *, 0x10);
                                    FastVecScale(&scratch[3].q, M2C_FIELD(g, void **, 0x2290) + 0xE0, reach);
                                    FastVecAdd(&scratch[3].q, &scratch[3].q, g + 0x80);
                                }

                                if (fast_vec_dist(&scratch[2].q, &scratch[3].q) < g_space_ship_trigger_distance) {
                                    actuator_play_pattern(0x2B);
                                    g_space_ship_boost_timer = g_space_ship_state_default;
                                }
                            }
                        }
                        moby_set_controller_speed_limits(moby, g_space_ship_speed_limit_a * 0.00027777778f, g_space_ship_speed_limit_b * 0.016666668f, g_orbit_param_e * 0.0000048481375f, g_orbit_param_f * 0.00029088825f);
                        moby_aim_at_target_offset(moby, (s128 *) (g_hero_state + 0x80));
                        break;
                    }
                    if ((M2C_FIELD(moby, u8 *, 0x95) != 6) && (M2C_FIELD(vars, f32 *, 0x3DC) > g_space_ship_threshold) && (g_space_ship_boost_timer == 0)) {
                        moby_set_state(moby, 0x12, 9);
                    }
                    break;
                case 15:                            /* switch 2 */
                    moby_aim_at_target_offset(moby, (s128 *) (g_hero_state + 0x80));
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
                        anim_start_blended(((VarsD708 *) vars)->p448, 1, 0, 4);
                        M2C_FIELD(vars, s16 *, 0x384) = math_random_int_range(0x78, 0xF0);
                        M2C_FIELD(vars, s16 *, 0x386) = 0;
                    } else if (M2C_FIELD(((VarsD708 *) vars)->p448, u8 *, 0x60) & 2) {
                        if (math_random_int_below(4) == 0) {
                            anim_start_blended(((VarsD708 *) vars)->p448, 7, 0, 4);
                        } else {
                            anim_start_blended(((VarsD708 *) vars)->p448, 1, 0, 4);
                        }
                    }
                    if ((M2C_FIELD(vars, s16 *, 0x384) <= 0) || (M2C_FIELD(g_space_ship_pickup_slots, s32 *, 8) == 0) || (M2C_FIELD(vars, s32 *, 0x3D8) == 0)
                        || ((hero_distance_firing = M2C_FIELD(vars, f32 *, 0x3DC)) > 60.0f)
                        || ((timed_part = M2C_FIELD(vars, s32 *, 0x440), (M2C_FIELD(timed_part, u8 *, 0x60) & 2)) && (hero_distance_firing < g_space_ship_threshold))) {
                        moby_set_state(moby, 5, 0);
                    } else if (M2C_FIELD(timed_part, u8 *, 0x60) & 2) {
                        M2C_FIELD(vars, s16 *, 0x386) = 0;
                    } else if (M2C_FIELD(timed_part, u8 *, 0x43) == 3) {
                        if ((moby_get_anim_value((void *) timed_part) >= 4.0f) && (M2C_FIELD(vars, f32 *, 0x44C) < 4.0f)) {
                            space_ship_run_attached_part_effect(moby, 1, g_hero_moby, 0, 0);
                        } else if ((moby_get_anim_value((void *) M2C_FIELD(vars, s32 *, 0x440)) >= 2.0f) && (M2C_FIELD(vars, f32 *, 0x44C) < 2.0f)) {
                            space_ship_run_attached_part_effect(moby, 2, g_hero_moby, 0, 0);
                        }
                    } else {
                        FastDecTimer((s32) (vars + 0x386));
                        if (M2C_FIELD(vars, s16 *, 0x386) <= 0) {
                            orbit_update(moby, 3, 0, 4, 2, 1.0f);
                            anim_start_blended(((VarsD708 *) vars)->p448, 1, 0, 4);
                        }
                    }
                    if (M2C_FIELD(vars, f32 *, 0x3E0) < g_space_ship_threshold) {
                        orbit_update(moby, 0xD, 0, 4, 3, g_space_ship_orbit_arg);
                        moby_set_state(moby, 0x1F, 4);
                        break;
                    }
                    move_anim = M2C_FIELD(moby, u8 *, 0x43);
                    if (move_anim == 0xC) {
                        if (M2C_FIELD(vars, f32 *, 0x3DC) < 37.0f) {
                            orbit_update(moby, 0, 0, 4, 1, 1.0f);
                        } else {
                            WalkPathUpdate(moby);
                        }
                    } else if (move_anim == 0xB) {
                        if ((M2C_FIELD(g_space_ship_pickup_slots, s32 *, 8) >= M2C_FIELD(vars, s16 *, 0x430)) && (M2C_FIELD(vars, f32 *, 0x3DC) > 32.0f)) {
                            orbit_update(moby, 0, 0, 4, 1, 1.0f);
                        } else {
                            WalkPathUpdate(moby);
                        }
                    } else {
                        if (M2C_FIELD(g_space_ship_pickup_slots, s32 *, 8) < M2C_FIELD(vars, s16 *, 0x430)) {
                            orbit_update(moby, 0xB, 0, 4, 1, 1.0f);
                            M2C_FIELD(vars, s128 **, 0x3AC) = (s128 *) (g_hero_state + 0x80);
                            M2C_FIELD(vars, s16 *, 0x430) = 0x3E8;
                        }
                        hero_distance_strafing = M2C_FIELD(vars, f32 *, 0x3DC);
                        if (hero_distance_strafing > 42.0f) {
                            orbit_update(moby, 0xC, 0, 4, 1, 1.0f);
                            M2C_FIELD(vars, s128 **, 0x3AC) = (s128 *) (g_hero_state + 0x80);
                        } else if (hero_distance_strafing < 25.0f) {
                            orbit_update(moby, 0xB, 0, 4, 1, 1.0f);
                            lane_target = vars + 0x3B0;
                            FastVecSub(&scratch[0].q, moby->position, (s128 *) (g_hero_state + 0x80));
                            FastVecScale(&scratch[0].q, &scratch[0].q, 20.0f);
                            FastVecAdd(&scratch[0].q, moby->position, &scratch[0].q);
                            lane_find_nearest_point(moby, lane_target, &scratch[0].q, 1);
                            M2C_FIELD(vars, s128 **, 0x3AC) = lane_target;
                        } else {
                            moby_call_helper_with_blocks(moby);
                        }
                    }
                    break;
                case 33:                            /* switch 2 */
                    if (flag_set_first_pending(moby) != 0) {
                        orbit_update(moby, 5, 0, 4, 3, 1.0f);
                        anim_start_blended(((VarsD708 *) vars)->p448, 0, 0, 4);
                    }
                    lane_store_nearest_point_as_current(moby, 1);
                    approach_point = vars + 0x360;
                    M2C_FIELD(vars, s128 *, 0x360) = (s128) M2C_FIELD(((M2C_FIELD(vars, s16 *, 0x356) * 0x10) + g_ship_path_table[((OwnerD708 *) vars)->paths[M2C_FIELD(vars, s16 *, 0x354)]]), s128 *, 0x10);
                    arena_push_point_out(approach_point, 8.0f);
                    M2C_FIELD(vars, f32 *, 0x3A0) = fast_vec_dist(moby->position, approach_point);
                    moby_set_state(moby, 0x22, 5);
                    M2C_FIELD(vars, u16 *, 0x3A4) = 0U;
                    if (M2C_FIELD(vars, s16 *, 0x3A6) == 3) {
                        if (M2C_FIELD(g_space_ship_pickup_slots, s32 *, 8) == 0) {
                            M2C_FIELD(vars, s16 *, 0x3A6) = 0;
                        } else {
                            M2C_FIELD(vars, s16 *, 0x3A6) = 1;
                        }
                    }
                    break;
                case 34:                            /* switch 2 */
                    approach_point_now = vars + 0x360;
                    if (fast_vec_dist(moby->position, approach_point_now) < 2.0f) {
                        *(s128 *)moby->position = M2C_FIELD(vars, s128 *, 0x360);
                        moby_set_state(moby, 0x23, 5);
                        orbit_update(moby, 6, 0, 0x14, 3, 1.0f);
                        M2C_FIELD(vars, s16 *, 0x384) = math_random_int_range(0x168, 0x258);
                        M2C_FIELD(vars, s16 *, 0x386) = 0;
                        M2C_FIELD(vars, f32 *, 0x3A8) = 0.0f;
                    } else {
                        FastVecSub(&scratch[0].q, approach_point_now, moby->position);
                        eased_value = 0;
                        point_distance = FastVecLength(&scratch[0].q);
                        math_step_value_toward_target(&eased_value, vars + 0x3A8, point_distance, 0.011111111f, 0.0055555557f, 0.33333334f);
                        vec_scale_to_length(&scratch[0].q, &scratch[0].q, M2C_FIELD(vars, f32 *, 0x3A8));
                        FastVecAdd(moby->position, moby->position, &scratch[0].q);
                        if ((M2C_FIELD(moby, u8 *, 0x60) & 2) && (M2C_FIELD(moby, u8 *, 0x43) == 5)) {
                            orbit_update(moby, 6, 0, 0x14, 3, 1.0f);
                        }
                    }
                    break;
                case 35:                            /* switch 2 */
                    if ((M2C_FIELD(vars, s16 *, 0x384) <= 0) || (M2C_FIELD(vars, s32 *, 0x3D8) == 0) || (M2C_FIELD(vars, s32 *, 0x418) != 0)
                        || ((M2C_FIELD(vars, s32 *, 0x464) != 0) && (M2C_FIELD(vars, s16 *, 0x41E) == 2))
                        || ((attack_mode_raw = (u16) M2C_FIELD(vars, s16 *, 0x3A6), (M2C_FIELD(vars, s16 *, 0x3A6) == 1))
                            && ((M2C_FIELD(g_space_ship_pickup_slots, s32 *, 8) == 0) || ((u16) M2C_FIELD(moby, u16 *, 0x96) >= 0x79U)))) {
                        ship_up = moby->rot_rows[2];
                        moby_set_state(moby, 0x24, 5);
                        orbit_update(moby, 2, 0, 4, 2, 1.0f);
                        M2C_FIELD(vars, f32 *, 0x3A8) = 0.0f;
                    } else {
                                attack_part = M2C_FIELD(vars, s32 *, 0x440);
                                if (M2C_FIELD(attack_part, u8 *, 0x60) & 2) {
                                    attack_mode_now = (s16) attack_mode_raw;
                                    if (attack_mode_now == 0) {
                                        if (M2C_FIELD(g_space_ship_pickup_slots, s32 *, 0xC) == 0) {
                                            ship_up = moby->rot_rows[2];
                                            moby_set_state(moby, 0x24, 5);
                                            orbit_update(moby, 6, 0, 4, 3, 1.0f);
                                            M2C_FIELD(vars, f32 *, 0x3A8) = 0.0f;
                                        } else {
                                        ship_up = moby->rot_rows[2];
                                        table_decrement_timer();
                                        }
                                    } else if (attack_mode_now == 1) {
                                        orbit_update(moby, 2, 0, 4, 2, 1.0f);
                                        ship_up = moby->rot_rows[2];
                                        M2C_FIELD(vars, s16 *, 0x386) = 0;
                                    } else {
                                        ship_up = moby->rot_rows[2];
                                        if (attack_mode_now == 2) {
                                            if (M2C_FIELD(vars, f32 *, 0x3DC) > 30.0f) {
                                                moby_set_state(moby, 0x24, 5);
                                                M2C_FIELD(vars, f32 *, 0x3A8) = 0.0f;
                                            }
                                        }
                                    }
                                } else {
                                    attack_part_anim = M2C_FIELD(attack_part, u8 *, 0x43);
                                    if (attack_part_anim == 3) {
                                        if ((moby_get_anim_value((void *) attack_part) >= 4.0f) && (M2C_FIELD(vars, f32 *, 0x44C) < 4.0f)) {
                                            space_ship_run_attached_part_effect(moby, 1, g_hero_moby, 0, 0);
                                            ship_up = moby->rot_rows[2];
                                        } else {
                                            ship_up = moby->rot_rows[2];
                                            if ((moby_get_anim_value((void *) M2C_FIELD(vars, s32 *, 0x440)) >= 2.0f) && (M2C_FIELD(vars, f32 *, 0x44C) < 2.0f)) {
                                                space_ship_run_attached_part_effect(moby, 2, g_hero_moby, 0, 0);
                                            }
                                        }
                                    } else if (attack_part_anim == 14) {
                                        if ((moby_get_anim_value((void *) attack_part) > 22.0f) && (moby_get_anim_value((void *) M2C_FIELD(vars, s32 *, 0x440)) < 55.0f)) {
                                            ship_up = moby->rot_rows[2];
                                            M2C_FIELD(M2C_FIELD(vars, s32 *, 0x440), f32 *, 0x48) = 1.0f;
                                        } else {
                                            ship_up = moby->rot_rows[2];
                                            if (moby_get_anim_value((void *) M2C_FIELD(vars, s32 *, 0x440)) >= 10.0f) {
                                                f32 part_frame = moby_get_anim_value((void *) M2C_FIELD(vars, s32 *, 0x440));
                                                s128 *d = &scratch[0].q;
                                                if (part_frame <= 22.0f) {
                                                *d = *(s128 *)moby->position;
                                                vec_scale_to_length(&scratch[1].q, ship_up, 3.0f);
                                                FastVecAdd(&scratch[1].q, &scratch[1].q, moby->rot_rows);
                                                FastVecAdd(d, d, &scratch[1].q);
                                                keyed_object_place(moby, d, 0);
                                                M2C_FIELD(M2C_FIELD(vars, s32 *, 0x440), f32 *, 0x48) = 0.35f;
                                                }
                                            }
                                        }
                                    } else {
                                        ship_up = moby->rot_rows[2];
                                        FastDecTimer((s32) (vars + 0x386));
                                        if (M2C_FIELD(vars, s16 *, 0x386) <= 0) {
                                            reload_attack_mode = M2C_FIELD(vars, s16 *, 0x3A6);
                                            if (reload_attack_mode == 1) {
                                                orbit_update(moby, 3, 0, 4, 2, 1.0f);
                                                anim_start_blended(((VarsD708 *) vars)->p448, 5, 0, 4);
                                            } else if (reload_attack_mode == 0) {
                                                special_count = M2C_FIELD(g_space_ship_pickup_slots, s32 *, 0xC);
                                                if (special_count > 0) {
                                                    M2C_FIELD(g_space_ship_pickup_slots, s32 *, 0xC) = (s32) (special_count - 1);
                                                }
                                                orbit_update(moby, 0xE, 0, 4, 2, 1.0f);
                                                anim_start_blended(((VarsD708 *) vars)->p448, 5, 0, 4);
                                            }
                                        }
                                    }
                                }
                    }
                    if ((M2C_FIELD(vars, f32 *, 0x3DC) >= 38.0f) || (M2C_FIELD(vars, f32 *, 0x3DC) <= 32.0f)) {
                        turn_back = 0;
                        if (M2C_FIELD(vars, f32 *, 0x3DC) > 32.0f) {
                            pick_mode = 3;
                            range_error = math_fabs(M2C_FIELD(vars, f32 *, 0x3DC) - 35.0f);
                            if ((u16) M2C_FIELD(vars, u16 *, 0x3A4) >= 2U) {
                                turn_back = 1;
                                M2C_FIELD(vars, u16 *, 0x352) = (u16) -(s32) M2C_FIELD(vars, u16 *, 0x352);
                            }
                            range_side = 1;
                        } else {
                            pick_mode = 2;
                            range_error = math_fabs(M2C_FIELD(vars, f32 *, 0x3DC) - 35.0f);
                            previous_range_side = (s16) M2C_FIELD(vars, u16 *, 0x3A4);

                            if ((previous_range_side != 0) && (previous_range_side != 2)) {
                                turn_back = 1;
                                M2C_FIELD(vars, u16 *, 0x352) = (u16) -(s32) M2C_FIELD(vars, u16 *, 0x352);
                            }
                            range_side = 2;
                        }
                        M2C_FIELD(vars, u16 *, 0x3A4) = range_side;
                        if ((u16) M2C_FIELD(moby, u16 *, 0x96) < 0x3CU) {
                            ptr3 = (s32 *) g_ship_path_table[((OwnerD708 *) vars)->paths[M2C_FIELD(vars, s16 *, 0x354)]];
                            if (turn_back == 0) {
                                next_point = M2C_FIELD(vars, s16 *, 0x356) + 1;
                                if (next_point >= *ptr3) {
                                    next_point = -1;
                                    M2C_FIELD(vars, u16 *, 0x352) = 1U;
                                } else {
                                    {
                                        s128 next = M2C_FIELD(((s8 *) ptr3 + (next_point * 0x10)), s128 *, 0x10);
                                        scratch[0].q = next;
                                    }
                                    arena_push_point_out(&scratch[0].q, 8.0f);
                                }
                                previous_point = M2C_FIELD(vars, s16 *, 0x356) - 1;
                                if (previous_point < 0) {
                                    previous_point = -1;
                                    M2C_FIELD(vars, s16 *, 0x352) = -1;
                                } else {
                                    {
                                        s128 prev = M2C_FIELD(((s8 *) ptr3 + (previous_point * 0x10)), s128 *, 0x10);
                                        scratch[1].q = prev;
                                    }
                                    arena_push_point_out(&scratch[1].q, 8.0f);
                                }
                                if (next_point != -1) {
                                    FastVecSub(&scratch[3].q, &scratch[0].q, moby->position);
                                    FastVecSub(&scratch[4].q, (s128 *) (g_hero_state + 0x80), moby->position);
                                    scratch[2].f[0] = FastVecDot(&scratch[3].q, &scratch[4].q);
                                }
                                if (previous_point != -1) {
                                    FastVecSub(&scratch[3].q, &scratch[1].q, moby->position);
                                    FastVecSub(&scratch[4].q, (s128 *) (g_hero_state + 0x80), moby->position);
                                    scratch[2].f[1] = FastVecDot(&scratch[3].q, &scratch[4].q);
                                }
                                if (pick_mode == 3) {
                                    if ((next_point != -1) && (previous_point != -1)) {
                                        if ((scratch[2].f[0] > scratch[2].f[1]) && (scratch[2].f[0] > 0.0f)) {
                                            M2C_FIELD(vars, u16 *, 0x352) = 1;
                                        }
                                    } else if ((next_point == -1) && (scratch[2].f[1] > 0.0f)) {
                                        M2C_FIELD(vars, s16 *, 0x352) = -1;
                                    } else if ((previous_point == -1) && (scratch[2].f[0] > 0.0f)) {
                                        M2C_FIELD(vars, u16 *, 0x352) = 1;
                                    }
                                } else if (pick_mode == 2) {
                                    if ((next_point != -1) && (previous_point != -1)) {
                                        if (scratch[2].f[0] < scratch[2].f[1]) {
                                            M2C_FIELD(vars, u16 *, 0x352) = 1;
                                        } else {
                                            M2C_FIELD(vars, s16 *, 0x352) = -1;
                                        }
                                    } else if ((next_point == -1) && (scratch[2].f[1] < 0.0f)) {
                                        M2C_FIELD(vars, s16 *, 0x352) = -1;
                                    } else if ((previous_point == -1) && (scratch[2].f[0] < 0.0f)) {
                                        M2C_FIELD(vars, u16 *, 0x352) = 1;
                                    }
                                }
                            }
                        }
                        if ((turn_back != 0) || (approach_target = ((s128 *) (vars + 0x360)), fast_vec_dist(moby->position, approach_target) < 2.0f)) {
                            stepped_point = M2C_FIELD(vars, s16 *, 0x356) + M2C_FIELD(vars, s16 *, 0x352);
                            lane_path = g_ship_path_table[((OwnerD708 *) vars)->paths[M2C_FIELD(vars, s16 *, 0x354)]];
                            if (stepped_point < 0) {
                                WalkPathPickNext(moby, pick_mode, 1, M2C_FIELD(lane_path, f32 *, 0x1C));
                            } else {
                                point_count = M2C_FIELD(lane_path, s32 *, 0);
                                if (stepped_point >= point_count) {
                                    WalkPathPickNext(moby, pick_mode, 1, ((PathD708 *) lane_path)->points[point_count - 1].f[3]);
                                } else {
                                    M2C_FIELD(vars, s16 *, 0x356) = stepped_point;
                                }
                            }
                            *((s128 *) (vars + 0x360)) = M2C_FIELD(((M2C_FIELD(vars, s16 *, 0x356) * 0x10) + g_ship_path_table[((OwnerD708 *) vars)->paths[M2C_FIELD(vars, s16 *, 0x354)]]), s128 *, 0x10);
                            arena_push_point_out(((s128 *) (vars + 0x360)), 8.0f);
                        } else {
                            FastVecSub(&scratch[0].q, approach_target, moby->position);
                            range_error = range_error * 0.0625f;
                            if (range_error > 0.5f) {
                                range_error = 0.5f;
                            }
                            vec_scale_to_length(&scratch[0].q, &scratch[0].q, range_error);
                            FastVecAdd(moby->position, moby->position, &scratch[0].q);
                            arena_push_point_out(moby->position, 8.0f);
                            M2C_FIELD(vars, s32 *, 0x3E8) = 0;
                        }
                    }
                    math_steer_along_direction(moby, vars + 0x3E4, vars + 0x3E8, ship_up, g_space_ship_steer_param_a, g_space_ship_steer_param_b, -1.0f);
                    break;
                case 36:                            /* switch 2 */
                    if (gravity_get_center_distance(moby->position) <= g_planet_radius) {
                        moby_set_state(moby, 5, 0);
                        M2C_FIELD(vars, s16 *, 0x350) = 0;
                        M2C_FIELD(vars, f32 *, 0x3E4) = M2C_FIELD(vars, f32 *, 0x3E8) = 0.0f;
                    } else {
                        surface_height = gravity_get_center_distance(moby->position) - g_planet_radius;
                        scratch[1].q = *(s128 *)moby->position;
                        arena_push_point_out(&scratch[1].q, 0.0f);
                        FastVecSub(&scratch[0].q, &scratch[1].q, moby->position);
                        math_step_value_toward_target(&surface_height, vars + 0x3A8, 0.0f, 0.011111111f, 0.011111111f, 0.33333334f);
                        vec_scale_to_length(&scratch[0].q, &scratch[0].q, -M2C_FIELD(vars, f32 *, 0x3A8));
                        FastVecAdd(moby->position, moby->position, &scratch[0].q);
                    }
                    break;
                case 30:                            /* switch 2 */
                    if (M2C_FIELD(moby, u8 *, 0x20) == 0x1E) {
                        if ((M2C_FIELD(vars, s32 *, 0x3D0) != 0) && (M2C_FIELD(vars, s32 *, 0x3D8) != 0)) {
                            hero_distance_attacking = M2C_FIELD(vars, f32 *, 0x3DC);
                            if (hero_distance_attacking < g_space_ship_threshold) {
                                if ((math_random_int_below(5) == 0) && (M2C_FIELD(g_space_ship_pickup_slots, s32 *, 8) != 0)) {
                                    moby_set_state(moby, 0x21, 5);
                                    M2C_FIELD(vars, s16 *, 0x3A6) = 3;
                                } else {
                                    orbit_update(moby, 0xD, 0, 4, 3, g_space_ship_orbit_arg);
                                    moby_set_state(moby, 0x1F, 4);
                                }
                            } else if (hero_distance_attacking < 33.0f) {
                                use_special_attack = 0;
                                use_gun_attack = M2C_FIELD(g_space_ship_pickup_slots, s32 *, 8) != 0;
                                if (M2C_FIELD(vars, s16 *, 0x41E) > 0) {
                                    use_special_attack = M2C_FIELD(g_space_ship_pickup_slots, s32 *, 0xC) != 0;
                                }
                                if ((use_gun_attack != 0) && (use_special_attack != 0)) {
                                    if (math_random_int_below(2) != 0) {
                                        use_gun_attack = 0;
                                    } else {
                                        use_special_attack = 0;
                                    }
                                }
                                if (use_gun_attack != 0) {
                                    gun_count = M2C_FIELD(g_space_ship_pickup_slots, s32 *, 8);
                                    if (gun_count >= 0x32) {
                                        M2C_FIELD(vars, s16 *, 0x430) = (s16) ((u16) M2C_FIELD(g_space_ship_pickup_slots, s32 *, 8) - math_random_int_below(0x23));
                                    } else {
                                        if (gun_count >= 3) {
                                            M2C_FIELD(vars, s16 *, 0x430) = (s16) math_random_int_below(gun_count / 2);
                                        } else {
                                            M2C_FIELD(vars, s16 *, 0x430) = 1;
                                        }
                                    }
                                    if (math_random_int_below(4) != 0) {
                                        moby_set_state(moby, 0x20, 4);
                                    } else {
                                        moby_set_state(moby, 0x21, 5);
                                        M2C_FIELD(vars, s16 *, 0x3A6) = 1;
                                    }
                                } else if (use_special_attack != 0) {
                                    moby_set_state(moby, 0x21, 5);
                                    M2C_FIELD(vars, s16 *, 0x3A6) = 0;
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
                        moby_check_target_point_from_offset(moby, (s128 *) (g_hero_state + 0x80));
                        if (flag_set_first_pending(moby) != 0) {
                            orbit_update(moby, 0, 0, 0, 3, 1.0f);
                            anim_start_blended(((VarsD708 *) vars)->p448, 7, 0, 0);
                        }
                        if (M2C_FIELD(vars, s16 *, 0x1D0) == 0) {
                            moby_call_helper_with_blocks(moby);
                        }
                    }
                    break;
                case 2:                             /* switch 2 */
                    moby_check_target_point_from_offset(moby, (s128 *) (g_hero_state + 0x80));
                    if (flag_set_first_pending(moby) != 0) {
                        orbit_update(moby, 0, 0, 4, 3, 1.0f);
                        anim_start_blended(((VarsD708 *) vars)->p448, 4, 0, 4);
                    } else if (M2C_FIELD(vars, s16 *, 0x384) <= 0) {
                        orbit_update(moby, 0, 0, 0x14, 3, 1.0f);
                        M2C_FIELD(vars, s16 *, 0x384) = (s16) (math_random_int_below(7) + 0x1B);
                    }
                    FastDecTimer((s32) (vars + 0x384));
                    if (M2C_FIELD(vars, s16 *, 0x1D0) == 0) {
                        moby_call_helper_with_blocks(moby);
                    }
                    break;
                case 3:                             /* switch 2 */
                    moby_check_target_point_from_offset(moby, (s128 *) (g_hero_state + 0x80));
                    if (flag_set_first_pending(moby) != 0) {
                        orbit_update(moby, 0, 0, 4, 3, 1.0f);
                        anim_start_blended(((VarsD708 *) vars)->p448, 4, 0, 4);
                    }
                    if ((u16) M2C_FIELD(moby, u16 *, 0x96) >= 0x8FU) {
                        moby_set_state(moby, 0x12, 9);
                    } else if (M2C_FIELD(vars, s16 *, 0x384) <= 0) {
                        orbit_update(moby, 0, 0, 0x14, 3, 1.0f);
                        M2C_FIELD(vars, s16 *, 0x384) = (s16) (math_random_int_below(7) + 0x1B);
                    }
                    FastDecTimer((s32) (vars + 0x384));
                    if (M2C_FIELD(vars, s16 *, 0x1D0) == 0) {
                        moby_call_helper_with_blocks(moby);
                    }
                    break;
                case 4:                             /* switch 2 */
                    if (flag_set_first_pending(moby) != 0) {
                        orbit_update(moby, 0, 0, 4, 3, 1.0f);
                        anim_start_blended(((VarsD708 *) vars)->p448, 4, 0, 4);
                    }
                    if ((u16) M2C_FIELD(moby, u16 *, 0x96) >= 0x4B1U) {
                        moby_set_state(moby, 0x12, 9);
                    } else if (M2C_FIELD(vars, s16 *, 0x384) <= 0) {
                        orbit_update(moby, 0, 0, 0x14, 3, 1.0f);
                        M2C_FIELD(vars, s16 *, 0x384) = (s16) (math_random_int_below(7) + 0x1B);
                    }
                    FastDecTimer((s32) (vars + 0x384));
                    if (M2C_FIELD(vars, s16 *, 0x1D0) == 0) {
                        moby_call_helper_with_blocks(moby);
                    }
                    break;
                case 37:                            /* switch 2 */
                    break;
                }
                attached_effect = M2C_FIELD(vars, void **, 0x388);

                if (attached_effect == NULL) {
                    M2C_FIELD(vars, void **, 0x388) = effect_create_attached(moby, moby->position);
                } else {
                    moby_store_position_private(attached_effect, moby->position);
                }
                M2C_FIELD(vars, f32 *, 0x38C) = moby_get_anim_value(moby);
                M2C_FIELD(vars, f32 *, 0x44C) = moby_get_anim_value((void *) M2C_FIELD(vars, s32 *, 0x440));
                space_ship_align_parts_at_end(moby);
                pickup_update_spawned(moby);
                moby_update_timed(moby);
                space_ship_tilt_attached_part(moby);
                if (M2C_FIELD(vars, s16 *, 0x350) == 3) {
                if ((list_has_key((s32) moby, (s32) M2C_FIELD(vars, s16 *, 0x354)) != 0) && ((u32) (M2C_FIELD(moby, u8 *, 0x43) - 0xB) < 2U)) {
                    tracking_part = M2C_FIELD(vars, s32 *, 0x440);
                    tracking_part_anim = M2C_FIELD(tracking_part, u8 *, 0x43);
                    switch (tracking_part_anim) {
                    case 0xA:
                        if ((moby_get_anim_value((void *) tracking_part) > 7.0f) && (moby_get_anim_value((void *) M2C_FIELD(vars, s32 *, 0x440)) < 12.0f)) {
                            M2C_FIELD(moby, s32 *, 0x98) = 0;
                            coll_test_hit_at_bone((void *) M2C_FIELD(vars, s32 *, 0x440), 3, 4.0f, 50.0f, 0x8B0000, 0.0f, 0, 2, 0);
                            M2C_FIELD(moby, s32 *, 0x98) = (s32) M2C_FIELD(M2C_FIELD(moby, void **, 0x24), s32 *, 0x10);
                        }
                        if (M2C_FIELD(M2C_FIELD(vars, s32 *, 0x440), u8 *, 0x60) & 2) {
                            M2C_FIELD(vars, s16 *, 0x34C) = 0;
                            orbit_update(moby, 9, 0, 4, 2, 1.0f);
                            M2C_FIELD(vars, s16 *, 0x34C) = 1;
                        }
                        break;
                    case 9:
                        if ((moby_get_anim_value((void *) tracking_part) > 7.0f) && (moby_get_anim_value((void *) M2C_FIELD(vars, s32 *, 0x440)) < 12.0f)) {
                            M2C_FIELD(moby, s32 *, 0x98) = 0;
                            coll_test_hit_at_bone((void *) M2C_FIELD(vars, s32 *, 0x440), 4, 4.0f, 50.0f, 0x8B0000, 0.0f, 0, 2, 0);
                            M2C_FIELD(moby, s32 *, 0x98) = (s32) M2C_FIELD(M2C_FIELD(moby, void **, 0x24), s32 *, 0x10);
                        }
                        if (M2C_FIELD(M2C_FIELD(vars, s32 *, 0x440), u8 *, 0x60) & 2) {
                            M2C_FIELD(vars, s16 *, 0x34C) = 0;
                            orbit_update(moby, 0xA, 0, 4, 2, 1.0f);
                            M2C_FIELD(vars, s16 *, 0x34C) = 1;
                        }
                        break;
                    default:
                        M2C_FIELD(vars, s16 *, 0x34C) = 0;
                        orbit_update(moby, 9, 0, 4, 2, 1.0f);
                        M2C_FIELD(vars, s16 *, 0x34C) = 1;
                        break;
                    }
                    M2C_FIELD(vars, s16 *, 0x43A) = 1;
                } else if ((M2C_FIELD(vars, s16 *, 0x43A) != 0) && (M2C_FIELD(M2C_FIELD(vars, s32 *, 0x440), u8 *, 0x60) & 2)) {
                    M2C_FIELD(vars, s16 *, 0x43A) = 0;
                    M2C_FIELD(vars, s16 *, 0x34C) = 0;
                    anim_frame = moby_get_anim_value(moby);
                    orbit_update(moby, (s32) M2C_FIELD(moby, u8 *, 0x43), (s32) anim_frame, 4, 2, 1.0f);
                }
                } else {
                    M2C_FIELD(vars, s16 *, 0x43A) = 0;
                    M2C_FIELD(vars, s16 *, 0x34C) = 0;
                }
                third_part = ((VarsD708 *) vars)->p448;
                if (M2C_FIELD(third_part, u8 *, 0x60) & 2) {
                    byte95 = M2C_FIELD(moby, u8 *, 0x95);
                    if ((u32) (byte95 - 4) >= 2U) {
                        byte95_low = byte95 & 0xFF;
                        if ((byte95_low != 8) && (byte95_low != 1) && (byte95_low != 2) && (M2C_FIELD(moby, u8 *, 0x20) != 0x26)) {
                            if (math_random_int_below(5) != 0) {
                                anim_start_blended(((VarsD708 *) vars)->p448, 0, 0, 0xA);
                            } else {
                                anim_start_blended(((VarsD708 *) vars)->p448, 7, 0, 0xA);
                            }
                        }
                    }
                } else if ((M2C_FIELD(third_part, u8 *, 0x43) == 6) && (M2C_FIELD(moby, u8 *, 0x95) != 8) && (M2C_FIELD(moby, u8 *, 0x20) != 0x26)) {
                    anim_start_blended(third_part, 7, 0, 0xA);
                }
                if ((u32) (M2C_FIELD(moby, u8 *, 0x43) - 0xB) < 2U) {
                    s128 *d;
                    do { d = &scratch[0].q; } while (0);
                    *d = *(s128 *)moby->position;
                    vec_scale_to_length(&scratch[1].q, vars + 0x200, 12.0f);
                    FastVecAdd(&scratch[1].q, &scratch[1].q, d);
                    if (CollLine(d, &scratch[1].q, 0x12, 0, 0) != 0) {
                        *(s128 *)moby->position = g_spawn_point;
                    }
                }
                if (M2C_FIELD(moby, u8 *, 0x20) != 0x26) {
                    low_health_threshold = (f32) ((s16) M2C_FIELD(vars, s16 *, 0x24) / 3);
                    health = M2C_FIELD(vars, f32 *, 0x20);
                    if (health < low_health_threshold) {
                        if (g_space_ship_blended_value == 0) {
                            {
                                f32 ratio = health / (f32) ((s16) M2C_FIELD(vars, s16 *, 0x24) / 3);
                                g_space_ship_blended_value = g_space_ship_value_min + (s32) ((f32) (g_space_ship_value_max - g_space_ship_value_min) * ratio);
                            }
                            if (math_random_int_below(2) != 0) {
                                part_spawn_scatter((s32) moby, math_random_int_below(4), 0, g_space_ship_scatter_param);
                            } else {
                                part_spawn_scatter(M2C_FIELD(vars, s32 *, 0x440), math_random_int_below(6), 0, g_space_ship_scatter_param);
                            }
                        } else {
                            fast_dec_word_timer(&g_space_ship_blended_value);
                        }
                    }
                }
        }
    }
}
