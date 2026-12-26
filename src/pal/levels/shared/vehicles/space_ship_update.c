#include "names.h"
/* func_PAL_L22_003A0A08, the PAL copy of func_L22_0039D708: the same C, with the PAL
 * callees, the 50 Hz step (D_L22_001AF398 and D_L22_001AF354 as (x * 5 + 2) / 6), and
 * PAL constants at every cross-jumped call site: func_PAL_L22_003A7930's argument 4 -> 3
 * (six sites), 0x14 -> 0x11 (five) and func_002A77E0(7) + 0x1B -> + 0x16 (two).
 * It needs its own unit for the template's flags: -G8 (sda reads), -frac2-qcopy with
 * -frac2-qcopy-barrier, -frac2-keep-block-order, -frac2-gcse-unsplit-edges,
 * -frac2-sticky-volatile-refs (case 3's a0 in the bc1f slot) and
 * -frac2-hazard-labels (two branches target the nop before a bc1f).
 * The 0x43 copy uses qcopy: retail fills the beqz slot with the addiu of sp+32, ahead
 * of the reload, as sched2 orders it around a volatile asm. The template's one-pass group
 * gives that order in USA, but here its loop note would align the join at 0x3A47F4 with
 * a nop retail does not have.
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
extern void * cam_moby_create_pal(void *, int, int, int, void *, void *, void *, int, float, float);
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
extern void level_store_value_pair_pal(int, int);
extern void level_set_dependent_value(void);
extern void DeleteMoby(void *);
extern float moby_get_anim_value(void *);
extern void func_PAL_002A0F68(void *);
extern void func_002A0F48(void *);
extern void SetDeathBits_pal(void *, int, int);
extern void anim_start_blended_pal(void *, int, int, int);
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
extern void part_spawn_explosion_with_sparks_pal(void *, void *, float, float, int);
extern int math_is_value_within_step_pal(void *, float);
extern void moby_update_eased_node(void *, void *, int, float, float);
extern void vec_build_spherical_offset(int, float, float, float);
extern void moby_copy_joint_transform_to_object(void *, void *, int, int);
extern float gravity_get_center_distance(void *);
extern void value_set_entry_by_index_pal(int, int);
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
extern void * SpawnExplosion_pal(void *, int, int, int, int, int, int, int, float, float, int, int, int, int);
extern void object_copy_vector_to_selected(void *);
extern void cam_set_state_rotation(void *);
extern void SetCamera5Pose(void *, void *, int, int, int);
extern void cancel_hero_item_animation_pal(void);
extern int actuator_play_pattern(int);
extern void release_moby_animation_slot(void *, void *);
extern void moby_set_flag_bit(void *, int);
extern int snd_start_in_slot(int, int, int);
extern int moby_l01_turn_toward_target(void *, void *);
extern void part_queue_moby_for_glow(void *, int, void *);
extern float moby_measure_step_angle(void *, void *, void *);
extern int moby_check_target_point_from_offset(void *, void *);
extern void moby_aim_at_target_offset_pal(void *, void *);
extern u8 *moby_find_linked_object(void *);
extern void moby_store_position_private(void *, void *);
extern int moby_call_helper_with_blocks_pal(void *);
extern int joba_enemy_apply_source_damage(void *);
extern int tribesman_turn_toward_point(void *, void *, float, float, float, float);
extern void tribesman_rearm_guard_nodes(void *);
extern int hero_l22_set_move_state_pal(int, int);
extern void math_steer_along_direction(void *, void *, void *, void *, float, float, float);
extern void moby_update_timed(void *);
extern void arena_push_point_out(void *, float);
extern void table_decrement_timer(void);
extern void lane_store_nearest_point_as_current(void *, int);
extern void lane_find_nearest_point(void *, void *, void *, int);
extern void orbit_update_pal(void *, int, int, int, int, float);
extern void space_ship_run_attached_part_effect(void *, int, int, int, int);
extern int list_has_key(int, int);
extern void lane_find_point_ahead_of_ship(void *);
extern int space_ship_is_aligned_with_target_pal(void *);
extern void keyed_object_place(void *, void *, int);
extern void player_slot_clear_object(int);
extern void * effect_create_attached(void *, void *);
extern void space_ship_init_and_update_pal(s8 *);
extern void WalkPathUpdate_pal(s8 *);
extern s32 WalkPathIsClear(s8 *, s8 *, VecQuad *);
extern void WalkPathPickNext(s8 *, s32, s32, f32);
extern void pickup_update_spawned(s8 *);
extern s32 pickup_find_nearest_needed(s8 *, VecQuad *);
extern void space_ship_align_parts_at_end(s8 *);
extern void space_ship_pick_next_lane_to_check(s8 *);
extern void space_ship_tilt_attached_part_pal(s8 *);
extern void part_spray_thruster_pal(s8 *, s32, s32);
extern void stat_restore_random(s8 *);
extern void part_spawn_scatter_pal(s32, s32, s32, f32);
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

/* Updates the space ship moby each frame: flight, boosting, pickups, path following and
 * collisions. (PAL: 50 Hz timings) */
void space_ship_update_pal(Moby *moby) {
    /* The two matrices and the collision record reuse these eight vectors.
     * Component stores must address their vectors, not unrelated scalar locals. */
    union {
        ScratchD708 vectors[8];
        struct { FirstD708 first; MatrixD708 second; } pair;
        struct { ScratchD708 rotation; MatrixD708 basis; } shifted;
        struct { MatrixD708 basis; ScratchD708 rotation; QueryD708 query; } collision;
    } workspace;
#define scratch workspace.vectors
    ScratchD708 work_vec_a;
    ScratchD708 work_vec_b;
    s32 work_int0;
    f32 work_float;
    s32 work_int1;
    s32 **ptr1;
    s32 **ptr2;
    f32 flt1;
    f32 flt2;
    f32 flt3;
    f32 flt4;
    f32 flt5;
    f32 flt6;
    f32 flt7;
    f32 flt8;
    f32 flt9;
    f32 flt10;
    f32 flt11;
    f32 flt12;
    f32 flt13;
    f32 flt14;
    f32 flt15;
    f32 flt16;
    f32 flt17;
    VecQuad *vec1;
    VecQuad *vec2;
    VecQuad *vec3;
    VecQuad *vec4;
    VecQuad *vec5;
    VecQuad *vec6;
    VecQuad vec7;
    u8 *base9;
    u8 *base10;
    f32 frame;
    void *hit;
    s32 mode3A6;
    f32 len8;
    s32 saved398;
    Hero *game;
    Hero *game10;
    s32 val1;
    f32 flt18;
    s16 val2;
    s16 val3;
    s32 val4;
    s16 val5;
    s16 val6;
    s16 val7;
    s32 *ptr3;
    s32 val8;
    s32 val9;
    s32 val10;
    s32 val11;
    s32 val12;
    s32 val13;
    s32 val14;
    s32 val15;
    s32 val16;
    s32 val17;
    s32 val18;
    s32 val19;
    s32 val20;
    s32 val21;
    s32 val22;
    s32 val23;
    s32 val24;
    s32 val25;
    s8 **paths;
    s32 val26;
    s32 val27;
    s32 val28;
    s32 val29;
    s32 val30;
    s32 val31;
    s32 val32;
    s32 val33;
    s32 val34;
    s8 *near;
    s32 val35;
    s32 val36;
    s32 val37;
    s32 val38;
    s32 val39;
    s32 val40;
    s32 val41;
    s32 val42;
    s8 *ptr4;
    s8 *pos_ptr;
    s8 *ptr5;
    s8 *ptr6;
    u16 val43;
    u16 val44;
    u16 val45;
    u16 val46;
    u16 val47;
    u16 val48;
    u16 val49;
    u16 val50;
    u8 val51;
    u8 val52;
    s32 val53;
    u8 val54;
    s32 val55;
    u8 val56;
    u8 val57;
    u8 val58;
    void *ptr7;
    void *ptr8;
    void *ptr9;
    void *ptr10;
    void *ptr11;
    void *ptr12;
    void *ptr13;
    void *ptr14;
    void *ptr15;
    void *ptr16;
    void *ptr17;
    void *ptr18;
    void *probe;
    Hero *ptr19;
    void *ptr20;
    void *ptr21;
    SpaceShipVars *vars;
    void *ptr22;
    void *ptr23;
    void *ptr24;
    void *ptr25;
    void *ptr26;
    void *ptr27;

    if (g_space_ship_init_flag == 0) {
        g_pad_held_flags = 0;
        if ((g_space_ship_target_moby == NULL) && (g_hero_l22_mode_state != 2) && ((moby->state) == 0)) {
            for (ptr26 = g_trigger_event_list_head; ptr26 != NULL; ptr26 = (*(void **)((s8 *)(ptr26) + 0x28))) {
                if ((*(s16 *)((s8 *)(ptr26) + 0xAA)) == 0xF6E) {
                    g_space_ship_target_moby = ptr26;
                    (*(u8 *)((s8 *)(ptr26) + 0x30)) = 0xFF;
                    ptr22 = (*(void **)((s8 *)(g_space_ship_target_moby) + 0x68));
                    (*(s8 *)((s8 *)(ptr22) + 8)) = 0;
                    (*(s8 *)((s8 *)(ptr22) + 0xA)) = 0;
                    (*(s8 *)((s8 *)(ptr22) + 0xC)) = -1;
                }
            }
            (*(s8 *)((s8 *)((*(void **)((s8 *)(g_space_ship_target_moby) + 0x68))) + 8)) = 0;
            moby_set_flag_bit(g_space_ship_target_moby, 1);
            moby_set_state(moby, 0x27, 0xB);
            FadeToBlack(0);
            (moby->flags) = (u16) ((moby->flags) | 0x41);
            return;
        }
        if ((moby->state) == 0x27) {
            for (ptr27 = g_trigger_event_list_head; ptr27 != NULL; ptr27 = (*(void **)((s8 *)(ptr27) + 0x28))) {
                if ((*(s16 *)((s8 *)(ptr27) + 0xAA)) == 0xF6E) {
                    return;
                }
            }
            g_space_ship_target_moby = NULL;
            g_space_ship_init_flag = 1;
            moby_set_state(moby, 0, -1);
            (moby->flags) = (u16) ((moby->flags) & 0xFFBE);
            return;
        }
    }
    {
        vars = (moby->pvars);
        fast_dec_word_timer(&g_space_ship_boost_timer);
        if (g_space_ship_boost_timer != 0) {
            (moby->hit_slot) = 0xFF;
        }
        probe = moby_get_hit(moby, 0x30000, 1);
        space_ship_init_and_update_pal(moby);
        if (g_space_ship_timer >= 0xC9) {
            space_ship_align_parts_at_end(moby);
        } else {
            if (g_space_ship_timer == 0) {
                g_space_ship_difficulty += 1;
            }
            if ((moby->state) != 0) {
                {
                    f32 x = (vars->quat_x);
                    f32 y = (vars->quat_y);
                    f32 z = (vars->quat_z);
                    f32 w = (vars->quat_w);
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
            val16 = (s32) (vars->info.health);
            g_space_ship_active_flag = 0;
            (vars->is_hurt) = (val16 < ((s32) (g_space_ship_max_health * 2) / 3)) && (((s32) g_space_ship_max_health / 6) < val16);
            if ((probe != NULL) && ((*(s32 *)((s8 *)(probe) + 0x20)) != (s32)g_hero.moby)) {
                (vars->needs_levitator) = 0;
            }
            if (((u32) ((moby->behavior) - 4) < 2U) && (((u32) ((moby->next_seq) - 0xB) < 2U) == 0)) {
                val18 = moby_check_target_point_from_offset(moby, (VecQuad *)&g_hero.motion);
                (vars->facing_hero) = val18;
            } else {
                FastVecSub(&scratch[0].q, (VecQuad *)g_hero.motion.pos, moby->position);
                flt5 = moby_measure_step_angle(moby, &scratch[0].q, NULL);
                (vars->can_attack) = 0;
                (vars->facing_hero) = 0;
                if (flt5 <= 0.7853982f) {
                    (vars->facing_hero) = 1;
                }
                if (flt5 <= 1.0471976f) {
                    (vars->can_attack) = 1;
                }
            }
            if ((probe != NULL) && ((vars->facing_hero) == 0)) {
                (vars->attack_kind) = 0;
            }
            vec2 = (VecQuad *)&g_hero.motion;
            ptr18 = ((void *)vars->last_position);
            (*(VecQuad *)vars->last_position) = (VecQuad) (*(VecQuad *)((s8 *)(vec2) + 0));
            ptr15 = ((void *)vars->current_position);
            arena_push_point_out(ptr18, 0.0f);
            (*(VecQuad *)vars->current_position) = *(VecQuad *)moby->position;
            arena_push_point_out(ptr15, 0.0f);
            (vars->center_distance) = gravity_get_center_distance(moby->position);
            (vars->hero_center_distance) = gravity_get_center_distance((*(s32 *)((s8 *)(vec2) + 0x2210)) + 0x10);
            (vars->flt) = fast_vec_dist(vec2, moby->position);
            (vars->range) = fast_vec_dist(ptr18, ptr15);
            if ((vars->flt) < 50.0f) {
                (vars->path_is_clear) = WalkPathIsClear(moby, moby->position, vec2);
            } else {
                (vars->path_is_clear) = 0;
            }
            if ((vars->has_new_goal) != 0) {
                game = &g_hero;
                game->invulnerable_frames = 0x7D00;
                moby_set_state(moby, 0x26, 0xA);
                game->state.current = HERO_STATE_IDLE;
                cancel_hero_item_animation_pal();
                release_moby_animation_slot(game->moby, &game->vehicle_hp);
                game->giant_clank_high_jump = 0;
                hero_l22_set_move_state_pal(HERO_STATE_IDLE, 1);
                (vars->has_new_goal) = 0;
            }
            val43 = (*(u16 *)&vars->hurt_stage);
            if (((vars->hurt_stage) == 0) && ((vars->info.health) < (f32) ((s32) (g_space_ship_max_health * 2) / 3)) && ((vars->hurt_line_said) == 0)) {
                (vars->hurt_stage) = 1;
                g_space_ship_mode = 1;
                g_space_ship_active_flag = 1;
                (vars->hurt_line_said) = 1;
            } else if (((s16) val43 == 1) && ((vars->info.health) < (f32) ((s32) g_space_ship_max_health / 3)) && ((vars->low_health_line_said) == 0)) {
                saved398 = g_space_ship_saved_word;
                (vars->hurt_stage) = 2;
                g_space_ship_mode = 2;
                {
                    s32 one = (s16) val43;
                    g_space_ship_active_flag = one;
                    (vars->has_landed) = (saved398 * 5 + 2) / 6;
                    (vars->low_health_line_said) = one;
                }
            }
            val11 = (vars->child);
            coll_sweep_from_object(val11, val11 + 0x10, 0x04000000, 5.4f, 1.0f, 1.0f, 0, 1, 0);
            val54 = (moby->behavior);
            switch (val54) {                    /* switch 1 */
            case 0:                                 /* switch 1 */
                if (((vars->flt) < 35.0f) && ((vars->can_attack) != 0) && ((vars->path_is_clear) != 0)) {
                    if (((vars->is_leaving) != 0) && ((moby->state) != 0xF)) {
                        moby_set_state(moby, 6, 4);
                    } else if (((vars->has_landed) != 0) && ((vars->hurt_stage) == 2)) {
                        moby_set_state(moby, 0x13, 9);
                    } else if ((vars->is_hurt) == 0) {
                        if (((*(s32 *)((s8 *)(g_space_ship_pickup_slots) + 0xC)) != 0) || ((*(s32 *)((s8 *)(g_space_ship_pickup_slots) + 8)) != 0)) {
                            moby_set_state(moby, 0x1D, 3);
                        } else if (math_random_int_below(2) == 0) {
                            moby_set_state(moby, 0x12, 9);
                        } else if ((vars->hurt_stage) == 0) {
                            moby_set_state(moby, 0x1C, 3);
                        } else {
                            moby_set_state(moby, 0x12, 9);
                        }
                    } else if ((vars->info.health) <= (f32) ((s32) g_space_ship_max_health / 6)) {
                        moby_set_state(moby, 0x12, 9);
                    } else if (((vars->ammo_max) / 2 < (*(s32 *)((s8 *)(g_space_ship_pickup_slots) + 0xC))) || ((vars->second_ammo_max) / 2 < (*(s32 *)((s8 *)(g_space_ship_pickup_slots) + 8)))) {
                        moby_set_state(moby, 0x1D, 3);
                    } else if ((math_random_int_below(2) == 0) && (((*(s32 *)((s8 *)(g_space_ship_pickup_slots) + 0xC)) != 0) || ((*(s32 *)((s8 *)(g_space_ship_pickup_slots) + 8)) != 0))) {
                        moby_set_state(moby, 0x1D, 3);
                    } else if ((math_random_int_below(2) != 0) && ((vars->hurt_stage) == 0)) {
                        moby_set_state(moby, 0x1C, 3);
                    } else if ((vars->flt) < 55.0f) {
                        moby_set_state(moby, 0x12, 9);
                    }
                }
                break;
            case 9:                                 /* switch 1 */
                if (((u16) (moby->state_time) >= 0x26) && (space_ship_is_aligned_with_target_pal(moby) != 0)) {
                    if (((vars->hurt_stage) != 2) || ((vars->has_landed) == 0)) {
                        orbit_update_pal(moby, 0xD, 0, 3, 3, g_space_ship_orbit_arg);
                        moby_set_state(moby, 0x1F, 4);
                    }
                }
                break;
            case 3:                                 /* switch 1 */
                if ((vars->is_leaving) != 0) {
                    moby_set_state(moby, 6, 4);
                } else if ((vars->info.health) <= (f32) ((s32) g_space_ship_max_health / 6)) {
                    moby_set_state(moby, 0x12, 9);
                }
                break;
            case 4:                                 /* switch 1 */
                if ((vars->is_leaving) != 0) {
                    moby_set_state(moby, 6, 4);
                } else if ((((vars->has_landed) != 0) && ((vars->hurt_stage) == 2))
                        || ((vars->info.health) <= (f32) ((s32) g_space_ship_max_health / 6))
                        || ((g_hero.air_frames >= 0x12) && ((moby->state) == 0x1E))) {
                    moby_set_state(moby, 0x12, 9);
                }
                break;
            case 6:                                 /* switch 1 */
                if ((vars->is_leaving) == 0) {
                    moby_set_state(moby, 0x1E, 4);
                }
                break;
            case 5:                                 /* switch 1 */
                part_spray_thruster_pal(moby, 2, 1);
                part_spray_thruster_pal(moby, 3, 0);
                break;
            case 8:                                 /* switch 1 */
                len8 = FastVecLength(((VecQuad *)vars->reaction.velocity));
                if (len8 > 0.0f) {
                    vec7 = 0;
                    if ((vars->center_distance) < g_planet_radius) {
                        arena_push_point_out(moby->position, 0.0f);
                        vec7 = 0;
                    }
                    scratch[2].q = vec7;
                    scratch[2].f[2] = (vars->reaction.height);
                    vec7 = scratch[2].q;
                    scratch[1].q = vec7;
                    matrix_mul_vec3(&scratch[1].q, &scratch[1].q, moby->rot_rows);
                    FastVecAdd(&scratch[1].q, &scratch[1].q, moby->position);
                    vec_scale_to_length(&scratch[0].q, ((VecQuad *)vars->reaction.velocity), 4.0f);
                    FastVecAdd(&scratch[1].q, &scratch[1].q, &scratch[0].q);
                    coll_sweep_from_object((s32) moby, (s32) &scratch[1].q, 0x90000, 5.0f, 100.0f, 0.0f, 0, 1, 0);
                }
                if (flag_set_second_pending(moby) != 0) {
                    (vars->info.hit_timer) = 0x19;
                    if (probe != NULL) {
                        if ((FastVecLength(((VecQuad *)vars->reaction.velocity)) > 0.0f) && (((vars->info.health) - (*(f32 *)((s8 *)(probe) + 0x2C))) <= 0.0f)) {
                            vec_scale_to_length(((VecQuad *)vars->reaction.velocity), ((VecQuad *)vars->reaction.velocity), 0.6f);
                        }
                        if ((*(f32 *)((s8 *)(probe) + 0x2C)) == 50.0f) {
                            snd_start_in_slot(0x13, 0, 0);
                        }
                        if (((g_hero.moby->next_seq) == 4) && ((*(s32 *)((s8 *)(probe) + 0x20)) == (s32)g_hero.moby)) {
                            FastVecSub(&scratch[0].q, vars->current_position, vars->last_position);
                            vec_scale_to_length(((VecQuad *)vars->reaction.velocity), &scratch[0].q, g_space_ship_move_length);
                            SpawnExplosion_pal((vars->child) + 0x10, 1, 0xA, 0xA, 0xA, 0x14, 0x32, 0, 1.2f, 20.0f, 0, 1, 0, 0);
                        }
                    }
                    orbit_update_pal(moby, (s32) (moby->next_seq), 0, 3, 2, 1.0f);
                    anim_start_blended_pal(vars->wreck_part, 6, 0, 3);
                    (*(f32 *)((s8 *)((vars->child)) + 0x48)) = 0.9f;
                    (moby->anim_speed) = 0.9f;
                    val51 = (moby->next_seq);
                    if ((val51 == 4) || (val51 == 8)) {
                        player_slot_clear_object((s32) moby);
                    }
                } else if (((*(u8 *)((s8 *)(vars->wreck_part) + 0x60)) & 2) && (math_random_int_below(3) == 0)) {
                    anim_start_blended_pal(vars->wreck_part, 7, 0, 3);
                }
                if ((vars->has_child_hit) == 0) {
                    (vars->attack_kind) = 0;
                }
                (vars->steer_yaw) = (vars->steer_speed) = 0.0f;
                val21 = moby_dispatch_action_by_kind(moby, &vars->reaction.fade.timer);
                if (val21 & 1) {
                    (vars->has_new_goal) = 1;
                } else if (val21 & 2) {
                    (vars->delay) = 0xc8;
                    moby_set_state(moby, 5, 0);
                    orbit_update_pal(moby, 0, 0, 3, 3, 1.0f);
                }
                break;
            case 10:                                /* switch 1 */
                game10 = &g_hero;
                game10->move_lock_timer = 0x8;
                ptr23 = (vars->end_effect);
                (*(u16 *)((s8 *)(ptr23) + 0x34)) = (u16) ((*(u16 *)((s8 *)(ptr23) + 0x34)) | 0x41);
                if (flag_set_first_pending(moby) != 0) {
                    if (((vars->needs_levitator) != 0) && (g_item_enabled_flags[ITEM_LEVITATOR] == 0)) {
                        g_item_enabled_flags[ITEM_LEVITATOR] = 1;
                        snd_play_from_global_bank(1, 0, NULL);
                        value_set_entry_by_index_pal(0x1233, -1);
                        g_trigger_event_flag = 1;
                    }
                    FadeToBlack(g_space_ship_fade_time);
                    goto block_183;
                }
                val44 = (moby->state_time);
                val22 = (s32) g_space_ship_fade_time / 2;
                if (val22 < (s32) val44) {
                    if ((math_is_value_within_step_pal(moby, 27.0f) != 0) && (((moby->flags) ^ 1) & 1) && ((((s32) g_space_ship_fade_time / 2) - 4) < (s32) (moby->state_time))) {
                        coll_sweep_from_object((s32) moby, (s32) moby->position, 0x90000, 25.0f, 100.0f, 0.0f, 0, 1, 0);
                        moby_aim_at_target_offset_pal(moby, &game10->motion);

                        SetDeathBits_pal(moby, 0, 3);
                        part_spawn_explosion_with_sparks_pal(moby, moby->position, 2.0f, 7.0f, -1);
                        for (val36 = 0; val36 < 5; val36++) {
                            vec_random_direction(&scratch[0].q, g_space_ship_random_dir_a * 0.020000001f, g_space_ship_random_dir_b * 0.020000001f);
                            scratch[0].f[2] = math_fabs(scratch[0].f[2]) * g_space_ship_z_scale;
                            matrix_mul_vec3(&scratch[0].q, &scratch[0].q, (vars->child) + 0xC0);
                            val9 = (vars->child);
                            ptr1 = cam_moby_create_pal((void *) val9, 1, (s32) (*(s16 *)((s8 *)(val9) + 0xAA)), val36, val9 + 0x10, val9 + 0xF0, &scratch[0].q, 0xFF, 30.0f, 15.0f);
                            *(s32 **)((s8 *)ptr1 + 0x64) = &g_ship_model_marker;
                        }
                        for (val37 = 0; val37 < 2; val37++) {
                            vec_random_direction(&scratch[0].q, g_space_ship_random_dir_a * 0.020000001f, g_space_ship_random_dir_b * 0.020000001f);
                            scratch[0].f[2] = math_fabs(scratch[0].f[2]) * g_space_ship_z_scale;
                            matrix_mul_vec3(&scratch[0].q, &scratch[0].q, ((void *) moby->rot_rows));
                            ptr2 = cam_moby_create_pal(moby, 1, (s32) (moby->oclass), val37, moby->position, ((void *) moby->rot), &scratch[0].q, 0xFF, 30.0f, 15.0f);
                            *(s32 **)((s8 *)ptr2 + 0x64) = &g_ship_model_marker;
                        }
                        SpawnExplosion_pal((vars->child) + 0x10, 0, 0x73, 0x50, 0x46, 0x4E, 0x4B, 1, 7.5f, 20.0f, 1, 1, 0, 0);
                        SpawnExplosion_pal(moby->position, 1, 0x2D, 0x28, 0x28, 0x28, 0x3A, 1, 3.0f, 20.0f, 1, 1, 0, 0);
                        (moby->flags) = (u16) ((moby->flags) | 0x41);
                        ptr8 = (vars->end_effect);
                        (*(u16 *)((s8 *)(ptr8) + 0x34)) = (u16) ((*(u16 *)((s8 *)(ptr8) + 0x34)) | 0x41);
                        val24 = (vars->child);
                        (*(u16 *)((s8 *)(val24) + 0x34)) = (u16) ((*(u16 *)((s8 *)(val24) + 0x34)) | 0x41);
                        ptr9 = (vars->second_part);
                        (*(u16 *)((s8 *)(ptr9) + 0x34)) = (u16) ((*(u16 *)((s8 *)(ptr9) + 0x34)) | 0x41);
                        ptr10 = vars->wreck_part;
                        (*(VecQuad *)((s8 *)(ptr10) + 0x10)) = *(VecQuad *)moby->position;
                        anim_start_blended_pal(ptr10, 6, 0, 3);
                        {
                            f32 v = g_space_ship_float_param_a;
                            (*(f32 *)((s8 *)(vars->wreck_part) + 0x48)) = 3.2f;
                            g_space_ship_speed_param = v;
                            arena_push_point_out(vars->wreck_part + 0x10, v);
                        }
                        goto block_183;
                    }
                    val48 = (moby->state_time);
                    if (val48 >= 0x12d) {
                        DeleteMoby((vars->end_effect));
                        (vars->end_effect) = NULL;
                        DeleteMoby((void *) (vars->child));
                        (vars->child) = 0;
                        DeleteMoby((vars->second_part));
                        (vars->second_part) = NULL;
                        DeleteMoby(vars->wreck_part);
                        vars->wreck_part = NULL;
                        level_store_value_pair_pal(0, 0);
                        g_space_ship_flag = 1;
                        level_set_dependent_value();
                        DeleteMoby(moby);
                        return;
                    } else {
                        if ((val48 >= 0xda) && ((moby->flags) & 1) && (ptr11 = vars->wreck_part, ((((*(u16 *)((s8 *)(ptr11) + 0x34)) ^ 1) & 1) != 0))) {
                            flt4 = g_space_ship_speed_param - g_space_ship_float_param_b;
                            g_space_ship_speed_param = flt4;
                            if (flt4 > 0.0f) {
                                arena_push_point_out(ptr11 + 0x10, flt4);
                                (*(f32 *)((s8 *)(vars->wreck_part) + 0x48)) = 3.2f;
                                func_PAL_002A0F68(vars->wreck_part);
                                func_002A0F48(vars->wreck_part);
                            } else {
                                if (((*(u16 *)((s8 *)(ptr11) + 0x34)) ^ 1) & 1) {
                                    FastVecScale(&scratch[0].q, ptr11 + 0xC0, 2.2f);
                                    FastVecAdd(&scratch[0].q, &scratch[0].q, vars->wreck_part + 0x10);
                                    arena_push_point_out(&scratch[0].q, 0.5f);
                                    SpawnExplosion_pal(&scratch[0].q, 1, 0xA, 0xA, 0xA, 0xA, 0x14, 0, 0.9f, 20.0f, 0, 0, 0, 0);
                                    PlayMobySound(g_space_ship_sound_a, 0, moby);
                                    ptr24 = vars->wreck_part;
                                    (*(u16 *)((s8 *)(ptr24) + 0x34)) = (u16) ((*(u16 *)((s8 *)(ptr24) + 0x34)) | 0x41);
                                }
                            }
                        } else {
                            if (!((moby->state_time) & 7) && (((moby->flags) ^ 1) & 1)) {
                                if (math_random_int_below(2) != 0) {
                                    moby_transform_joint_to_world((s32) moby, math_random_int_below(4), (s32) &scratch[0].q);
                                } else {
                                    moby_transform_joint_to_world((vars->child), math_random_int_below(6), (s32) &scratch[0].q);
                                }
                                SpawnExplosion_pal(&scratch[0].q, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 0, math_random_float_range(1.0f, 1.9f), 20.0f, 0, 0, 0, 0);
                            }
                            if (!((moby->state_time) & 0xF) && (((moby->flags) ^ 1) & 1)) {
                                PlayMobySound(g_space_ship_sound_b, 0, moby);
                            }
                        }
                        goto block_183;
                    }
                } else {
                    val19 = val22 - 4;
                    if (val44 == val19) {
                        FadeToBlack(1);
                        arena_push_point_out(moby->position, 0.0f);
                        scratch[4].q = (*(VecQuad *)((s8 *)(g_space_ship_scratch_vectors) + 0));
                        scratch[5].q = (*(VecQuad *)((s8 *)(g_space_ship_scratch_vectors) + 0x10));
                        scratch[6].q = (*(VecQuad *)((s8 *)(g_space_ship_scratch_vectors) + 0x20));
                        qzero_nc(&scratch[7].q);
                        mat_get_euler_angles(&workspace.pair.second, &scratch[0].q);
                        pos_ptr = moby->position;
                        SetCamera5Pose(g_camera_l22_position, &scratch[0].q, 1, 0, 0);
                        orbit_update_pal(moby, 0xE, 0, 3, 3, 0.6f);
                        (vars->move.max_speed) = 0.012f;
                        FastVecSub(&scratch[7].q, vars->last_position, pos_ptr);
                        vec_scale_to_length(&scratch[6].q, &scratch[7].q, -(g_space_ship_scale * 33.0f));
                        FastVecAdd(&scratch[6].q, &scratch[6].q, pos_ptr);
                        arena_push_point_out(&scratch[6].q, 2.0f);
                        vec_scale_to_length(&scratch[5].q, &scratch[7].q, -(g_space_ship_scale * 55.0f));
                        FastVecAdd(&scratch[5].q, &scratch[5].q, pos_ptr);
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
                    } else if (val19 < (s32) val44) {
                        scratch[1].q = (*(VecQuad *)((s8 *)(g_space_ship_scratch_vectors) + 0));
                        scratch[2].q = (*(VecQuad *)((s8 *)(g_space_ship_scratch_vectors) + 0x10));
                        scratch[3].q = (*(VecQuad *)((s8 *)(g_space_ship_scratch_vectors) + 0x20));
                        qzero_nc(&scratch[4].q);
                        mat_get_euler_angles(&workspace.shifted.basis, &workspace.shifted.rotation);
                        SetCamera5Pose(g_camera_l22_position, &scratch[0].q, 1, 0, 0);
                        FastVecSub(&scratch[0].q, moby->position, g_camera_l22_position);
                        vec_scale_to_length(&scratch[0].q, &scratch[0].q, 1.0f);
                        scratch[2].q = (*(VecQuad *)moby->rot_rows[2]);
                        qzero_nc(&scratch[3].q);
                        ptr19 = &g_hero;
                        vec_scale_to_length(&scratch[0].q, &scratch[0].q, 1.0f);
                        vec_scale_to_length(&scratch[2].q, &scratch[2].q, 1.0f);
                        FastVecCross(&scratch[1].q, &scratch[0].q, &scratch[2].q);
                        vec_scale_to_length(&scratch[1].q, &scratch[1].q, 1.0f);
                        mat_get_euler_angles(&workspace.pair.first.matrix, &scratch[4].q);
                        cam_set_state_rotation(&scratch[4].q);
                        FadeToBlack(1);
                        part_init_effect_record(&workspace.collision.query, ((s32)ptr19->moby), 0xB0000, 50.0f);
                        scratch[6].b[8] = 7;
                        scratch[6].b[9] = 1;

                        scratch[6].h[5] = (ptr19->moby->oclass);
                        coll_sweep_from_object((s32) moby, (s32) g_camera_l22_position, 0x90000, 10.0f, 100.0f, 0.0f, 0, 1, 0);
                        ptr20 = g_camera_l22_position + 0x240;
                        CollLine(g_camera_l22_position, (vars->child) + 0x10, 0x10, 0, &workspace.collision.query);
                        ptr21 = g_camera_l22_position + 0x250;
                        FastVecScale(&work_vec_a, ((s32)ptr19->moby) + 0xE0, 4.0f);
                        FastVecAdd(&work_vec_a, &work_vec_a, ptr19->motion.pos);
                        CollLine(&work_vec_a, (vars->child) + 0x10, 0x10, 0, &workspace.collision.query);
                        flt13 = g_space_ship_scale * 6.875f;
                        flt14 = -flt13;
                        FastVecScale(&work_vec_b, ptr20, flt13);
                        FastVecAdd(&work_vec_b, &work_vec_b, g_camera_l22_position);
                        CollLine(&work_vec_b, (vars->child) + 0x10, 0x10, 0, &workspace.collision.query);
                        FastVecScale(&work_vec_b, ptr20, flt14);
                        FastVecAdd(&work_vec_b, &work_vec_b, g_camera_l22_position);
                        CollLine(&work_vec_b, (vars->child) + 0x10, 0x10, 0, &workspace.collision.query);
                        FastVecScale(&work_vec_b, ptr21, flt13);
                        FastVecAdd(&work_vec_b, &work_vec_b, g_camera_l22_position);
                        CollLine(&work_vec_b, (vars->child) + 0x10, 0x10, 0, &workspace.collision.query);
                        FastVecScale(&work_vec_b, ptr21, flt14);
                        FastVecAdd(&work_vec_b, &work_vec_b, g_camera_l22_position);
                        CollLine(&work_vec_b, (vars->child) + 0x10, 0x10, 0, &workspace.collision.query);
                    } else {
                        FadeToBlack(1);
                    }
block_183:
                    qzero_nc(((VecQuad *)vars->reaction.velocity));
                    moby_call_helper_with_blocks_pal(moby);
                    break;
                }
                break;
            }
                val52 = (moby->state);
                switch (val52) {                /* switch 2 */
                case 5:                             /* switch 2 */
                    if (((vars->has_landed) == 0) || ((vars->hurt_stage) != 2)) {
                        if ((vars->hit_delay) != 0) {
                            FastDecTimer((s32)&vars->hit_delay);
                        } else {
                            flt8 = g_space_ship_threshold;
                            ((VecQuad *)vars->lane_target) = (VecQuad *)&g_hero.motion;
                            if (((vars->range) < flt8) && ((vars->hurt_stage) == 0)) {
                                moby_set_state(moby, 6, 0);
                            } else {
                                moby_set_state(moby, 7, 0);
                            }
                        }
                        (vars->move.blocked_frames) = 0;
                        orbit_update_pal(moby, 0xC, 0, 3, 3, 1.0f);
                    } else {
                    case 18:                        /* switch 2 */
                        if (((moby->prev_state) != 0x12) && ((moby->next_seq) != 0xB)) {
                            orbit_update_pal(moby, 0xB, 0, 3, 3, 1.0f);
                        }
                        lane_find_point_ahead_of_ship(moby);
                        moby_set_state(moby, 0x13, 9);
                    }
                    break;
                case 19:                            /* switch 2 */
                    val12 = (vars->child);
                    if ((*(u8 *)((s8 *)(val12) + 0x43)) == 3) {
                        if (((*(u8 *)((s8 *)(val12) + 0x60)) & 2) && (((*(s32 *)((s8 *)(g_space_ship_pickup_slots) + 8)) == 0) || ((vars->flt) > 70.0f))) {
                            orbit_update_pal(moby, 0xB, (s32) moby_get_anim_value(moby), 3, 2, 1.0f);
                        } else if ((moby_get_anim_value((void *) (vars->child)) >= 4.0f) && ((vars->last_child_anim) < 4.0f)) {
                            space_ship_run_attached_part_effect(moby, 1, (s32)g_hero.moby, 0, 0);
                        } else if ((moby_get_anim_value((void *) (vars->child)) >= 2.0f) && ((vars->last_child_anim) < 2.0f)) {
                            space_ship_run_attached_part_effect(moby, 2, (s32)g_hero.moby, 0, 0);
                        }
                    } else if (((vars->flt) < 70.0f) && ((*(s32 *)((s8 *)(g_space_ship_pickup_slots) + 8)) != 0) && ((vars->has_landed) == 0)) {
                        orbit_update_pal(moby, 3, 0, 3, 2, 1.0f);
                        anim_start_blended_pal(vars->wreck_part, 7, 0, 3);
                    }
                    if (fast_vec_dist(moby->position, ((VecQuad *)vars->lane_target)) < 8.0f) {
                        moby_set_state(moby, 0x14, 9);
                        break;
                    }
                    WalkPathUpdate_pal(moby);
                    if (((u16) (moby->state_time) >= 0x1a) && ((vars->walk_limit) <= (vars->move.walk_angle))) {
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
                            (vars->attack_kind) = 0;
                        }
                    }
                    break;
                case 20:                            /* switch 2 */
                    if ((flag_set_first_pending(moby) != 0) && ((moby->next_seq) == 4)) {
                        orbit_update_pal(moby, 0, 0, 0x11, 3, 1.0f);
                    } else if ((u16) (moby->state_time) >= 0x1a) {
                        if (pickup_find_nearest_needed(moby, &scratch[0].q) != 0) {
                            (*(VecQuad *)vars->lane_position) = (VecQuad) scratch[0].q;
                            ((VecQuad *)vars->lane_target) = (VecQuad *)vars->lane_position;
                            moby_set_state(moby, 0x15, 9);
                            orbit_update_pal(moby, 0xB, 0, 3, 3, 1.0f);
                        } else {
                            stat_restore_random(moby);
                            if ((((f32) ((s32) (g_space_ship_max_health * 2) / 3) <= (vars->info.health)) || ((vars->info.health) <= (f32) ((s32) g_space_ship_max_health / 6))
                                    || ((math_random_int_below(2) == 0) && (((*(s32 *)((s8 *)(g_space_ship_pickup_slots) + 0xC)) != 0) || ((*(s32 *)((s8 *)(g_space_ship_pickup_slots) + 8)) != 0))))
                                && (((vars->has_landed) == 0) || ((vars->hurt_stage) != 2))) {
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
                        orbit_update_pal(moby, 0, 0, 0x11, 3, 1.0f);
                        break;
                    }
                    WalkPathUpdate_pal(moby);
                    break;
                case 22:                            /* switch 2 */
                    if ((u16) (moby->state_time) >= 0x1a) {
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
                        WalkPathUpdate_pal(moby);
                    }
                    break;
                case 6:                             /* switch 2 */
                    flt8 = (vars->range);
                    if ((vars->is_leaving) != 0) {
                        if (flt8 < 20.0f) {
                            moby_set_state(moby, 0xF, 6);
                        } else {
                            WalkPathUpdate_pal(moby);
                        }
                    } else if (flt8 < g_space_ship_threshold) {
                        moby_set_state(moby, 0x1E, 4);
                    } else {
                        WalkPathUpdate_pal(moby);
                    }
                    break;
                case 28:                            /* switch 2 */
                    if (flag_set_first_pending(moby) != 0) {
                        orbit_update_pal(moby, 0xB, 0, 5, 3, 1.0f);
                    }
                    if (((vars->range) < g_space_ship_threshold) && ((vars->path_is_clear) != 0)) {
                        moby_set_state(moby, 0x1E, 4);
                    }
                    ((VecQuad *)vars->lane_target) = (VecQuad *)&g_hero.motion;
                    WalkPathUpdate_pal(moby);
                    break;
                case 29:                            /* switch 2 */
                    if (flag_set_first_pending(moby) != 0) {
                        orbit_update_pal(moby, 0xC, 0, 0x11, 3, 1.0f);
                    }
                    if (((vars->range) < 29.0f) && ((vars->path_is_clear) != 0)) {
                        moby_set_state(moby, 0x1E, 4);
                    }
                    ((VecQuad *)vars->lane_target) = (VecQuad *)&g_hero.motion;
                    WalkPathUpdate_pal(moby);
                    break;
                case 31:                            /* switch 2 */
                    val55 = (moby->next_seq);
                    switch (val55) {            /* switch 3; irregular */
                    case 9:                         /* switch 3 */
                        if ((moby_get_anim_value((void *) (vars->child)) > 7.0f) && (moby_get_anim_value((void *) (vars->child)) < 12.0f)) {
                            (moby->collision) = 0;
                            coll_test_hit_at_bone((void *) (vars->child), 3, 4.0f, 10.0f, 0x10007, 1.0f, 0, 2, 0);
                            (moby->collision) = (s32) (moby->pclass->collision);
                        }
                        if ((moby->anim_flags) & 2) {
                            WalkPathUpdate_pal(moby);
                            orbit_update_pal(moby, 0xA, 0, 3, 3, g_space_ship_orbit_arg);
                        }
                        if ((moby_get_anim_value(moby) > 0.0f) && (moby_get_anim_value(moby) < 23.0f)) {
                            moby_aim_at_target_offset_pal(moby, (VecQuad *)&g_hero.motion);
                        }
                        break;
                    case 10:                        /* switch 3 */
                        if ((moby_get_anim_value((void *) (vars->child)) > 7.0f) && (moby_get_anim_value((void *) (vars->child)) < 12.0f)) {
                            (moby->collision) = 0;
                            coll_test_hit_at_bone((void *) (vars->child), 4, 4.0f, 10.0f, 0x10007, 1.0f, 0, 2, 0);
                            (moby->collision) = (s32) (moby->pclass->collision);
                        }
                        if ((moby->anim_flags) & 2) {
                            orbit_update_pal(moby, 0xD, 0, 3, 3, g_space_ship_orbit_arg);
                        }
                        moby_aim_at_target_offset_pal(moby, (VecQuad *)&g_hero.motion);
                        break;
                    case 13:                        /* switch 3 */
                        if (flag_set_first_pending(moby) != 0) {
                            g_space_ship_boost_timer = 0;
                        }
                        if ((moby->anim_flags) & 2) {
                            if ((g_space_ship_boost_timer != 0) && ((math_random_int_below(4) == 0) || ((f32) (g_hero.vehicle_hud_time * 7) < (vars->info.health)))) {
                                if (((vars->info.health) == (f32) (vars->start_health)) && (g_hero.vehicle_hud_time < 0x64)) {
                                    moby_set_state(moby, 4, 2);
                                } else {
                                    moby_set_state(moby, 3, 2);
                                }
                            } else if (space_ship_is_aligned_with_target_pal(moby) != 0) {
                                orbit_update_pal(moby, 0xD, 0, 3, 3, g_space_ship_orbit_arg);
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
                                (moby->collision) = 0;
                                coll_sweep_from_object((s32) moby, (s32) &scratch[2].q, 0x10007, 4.0f, 100.0f, 14.5f, 0, 2, 0);
                                {
                                    Hero *g = &g_hero;
                                    f32 reach = g_space_ship_reach;
                                    (moby->collision) = (s32) (moby->pclass->collision);
                                    FastVecScale(&scratch[3].q, g->moby->rot_rows[2], reach);
                                    FastVecAdd(&scratch[3].q, &scratch[3].q, g->motion.pos);
                                }

                                if (fast_vec_dist(&scratch[2].q, &scratch[3].q) < g_space_ship_trigger_distance) {
                                    actuator_play_pattern(0x2B);
                                    g_space_ship_boost_timer = (g_space_ship_state_default * 5 + 2) / 6;
                                }
                            }
                        }
                        moby_set_controller_speed_limits(moby, g_space_ship_speed_limit_a * 0.00040000002f, g_space_ship_speed_limit_b * 0.020000001f, g_orbit_param_e * 6.981318e-06f, g_orbit_param_f * 0.0003490659f);
                        moby_aim_at_target_offset_pal(moby, (VecQuad *)&g_hero.motion);
                        break;
                    }
                    if (((moby->behavior) != 6) && ((vars->flt) > g_space_ship_threshold) && (g_space_ship_boost_timer == 0)) {
                        moby_set_state(moby, 0x12, 9);
                    }
                    break;
                case 15:                            /* switch 2 */
                    moby_aim_at_target_offset_pal(moby, (VecQuad *)&g_hero.motion);
                    FastVecScale(&scratch[0].q, moby->rot_rows, 3.0f);
                    FastVecAdd(&scratch[0].q, &scratch[0].q, moby->position);
                    if (WalkPathIsClear(moby, moby->position, &scratch[0].q) == 0) {
                        orbit_update_pal(moby, 9, 0, 3, 3, g_space_ship_orbit_arg);
                        moby_set_state(moby, 0x1F, 6);
                        break;
                    }
                    break;
                case 32:                            /* switch 2 */
                    if (flag_set_first_pending(moby) != 0) {
                        orbit_update_pal(moby, 3, 0, 3, 2, 1.0f);
                        anim_start_blended_pal(vars->wreck_part, 1, 0, 3);
                        (vars->attack_delay) = math_random_int_range(0x64, 0xc8);
                        (vars->turn_delay) = 0;
                    } else if ((*(u8 *)((s8 *)(vars->wreck_part) + 0x60)) & 2) {
                        if (math_random_int_below(4) == 0) {
                            anim_start_blended_pal(vars->wreck_part, 7, 0, 3);
                        } else {
                            anim_start_blended_pal(vars->wreck_part, 1, 0, 3);
                        }
                    }
                    if (((vars->attack_delay) <= 0) || ((*(s32 *)((s8 *)(g_space_ship_pickup_slots) + 8)) == 0) || ((vars->path_is_clear) == 0)
                        || ((flt9 = (vars->flt)) > 60.0f)
                        || ((val13 = (vars->child), ((*(u8 *)((s8 *)(val13) + 0x60)) & 2)) && (flt9 < g_space_ship_threshold))) {
                        moby_set_state(moby, 5, 0);
                    } else if ((*(u8 *)((s8 *)(val13) + 0x60)) & 2) {
                        (vars->turn_delay) = 0;
                    } else if ((*(u8 *)((s8 *)(val13) + 0x43)) == 3) {
                        if ((moby_get_anim_value((void *) val13) >= 4.0f) && ((vars->last_child_anim) < 4.0f)) {
                            space_ship_run_attached_part_effect(moby, 1, (s32)g_hero.moby, 0, 0);
                        } else if ((moby_get_anim_value((void *) (vars->child)) >= 2.0f) && ((vars->last_child_anim) < 2.0f)) {
                            space_ship_run_attached_part_effect(moby, 2, (s32)g_hero.moby, 0, 0);
                        }
                    } else {
                        FastDecTimer((s32)&vars->turn_delay);
                        if ((vars->turn_delay) <= 0) {
                            orbit_update_pal(moby, 3, 0, 3, 2, 1.0f);
                            anim_start_blended_pal(vars->wreck_part, 1, 0, 3);
                        }
                    }
                    if ((vars->range) < g_space_ship_threshold) {
                        orbit_update_pal(moby, 0xD, 0, 3, 3, g_space_ship_orbit_arg);
                        moby_set_state(moby, 0x1F, 4);
                        break;
                    }
                    val56 = (moby->next_seq);
                    if (val56 == 0xC) {
                        if ((vars->flt) < 37.0f) {
                            orbit_update_pal(moby, 0, 0, 3, 1, 1.0f);
                        } else {
                            WalkPathUpdate_pal(moby);
                        }
                    } else if (val56 == 0xB) {
                        if (((*(s32 *)((s8 *)(g_space_ship_pickup_slots) + 8)) >= (vars->ammo_needed)) && ((vars->flt) > 32.0f)) {
                            orbit_update_pal(moby, 0, 0, 3, 1, 1.0f);
                        } else {
                            WalkPathUpdate_pal(moby);
                        }
                    } else {
                        if ((*(s32 *)((s8 *)(g_space_ship_pickup_slots) + 8)) < (vars->ammo_needed)) {
                            orbit_update_pal(moby, 0xB, 0, 3, 1, 1.0f);
                            ((VecQuad *)vars->lane_target) = (VecQuad *)&g_hero.motion;
                            (vars->ammo_needed) = 0x3E8;
                        }
                        flt10 = (vars->flt);
                        if (flt10 > 42.0f) {
                            orbit_update_pal(moby, 0xC, 0, 3, 1, 1.0f);
                            ((VecQuad *)vars->lane_target) = (VecQuad *)&g_hero.motion;
                        } else if (flt10 < 25.0f) {
                            orbit_update_pal(moby, 0xB, 0, 3, 1, 1.0f);
                            vec1 = ((void *)vars->lane_position);
                            FastVecSub(&scratch[0].q, moby->position, (VecQuad *)g_hero.motion.pos);
                            FastVecScale(&scratch[0].q, &scratch[0].q, 20.0f);
                            FastVecAdd(&scratch[0].q, moby->position, &scratch[0].q);
                            lane_find_nearest_point(moby, vec1, &scratch[0].q, 1);
                            ((VecQuad *)vars->lane_target) = vec1;
                        } else {
                            moby_call_helper_with_blocks_pal(moby);
                        }
                    }
                    break;
                case 33:                            /* switch 2 */
                    if (flag_set_first_pending(moby) != 0) {
                        orbit_update_pal(moby, 5, 0, 3, 3, 1.0f);
                        anim_start_blended_pal(vars->wreck_part, 0, 0, 3);
                    }
                    lane_store_nearest_point_as_current(moby, 1);
                    ptr16 = ((void *)vars->approach_point);
                    (*(VecQuad *)vars->approach_point) = (VecQuad) (*(VecQuad *)((s8 *)((((vars->entry_end) * 0x10) + g_ship_path_table[((OwnerD708 *) vars)->paths[(vars->previous_lane)]])) + 0x10));
                    arena_push_point_out(ptr16, 8.0f);
                    (vars->approach_distance) = fast_vec_dist(moby->position, ptr16);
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
                    ptr17 = ((void *)vars->approach_point);
                    if (fast_vec_dist(moby->position, ptr17) < 2.0f) {
                        *(VecQuad *)moby->position = (*(VecQuad *)vars->approach_point);
                        moby_set_state(moby, 0x23, 5);
                        orbit_update_pal(moby, 6, 0, 0x11, 3, 1.0f);
                        (vars->attack_delay) = math_random_int_range(0x12c, 0x1f4);
                        (vars->turn_delay) = 0;
                        (vars->approach_speed) = 0.0f;
                    } else {
                        FastVecSub(&scratch[0].q, ptr17, moby->position);
                        work_int0 = 0;
                        flt18 = FastVecLength(&scratch[0].q);
                        math_step_value_toward_target(&work_int0, &vars->approach_speed, flt18, 0.016f, 0.008f, 0.40000004f);
                        vec_scale_to_length(&scratch[0].q, &scratch[0].q, (vars->approach_speed));
                        FastVecAdd(moby->position, moby->position, &scratch[0].q);
                        if (((moby->anim_flags) & 2) && ((moby->next_seq) == 5)) {
                            orbit_update_pal(moby, 6, 0, 0x11, 3, 1.0f);
                        }
                    }
                    break;
                case 35:                            /* switch 2 */
                    if (((vars->attack_delay) <= 0) || ((vars->path_is_clear) == 0) || ((vars->is_leaving) != 0)
                        || (((vars->has_landed) != 0) && ((vars->hurt_stage) == 2))
                        || ((val45 = (u16) (vars->reload_attack_mode), ((vars->reload_attack_mode) == 1))
                            && (((*(s32 *)((s8 *)(g_space_ship_pickup_slots) + 8)) == 0) || ((u16) (moby->state_time) >= 0x65)))) {
                        ptr6 = moby->rot_rows[2];
                        moby_set_state(moby, 0x24, 5);
                        orbit_update_pal(moby, 2, 0, 3, 2, 1.0f);
                        (vars->approach_speed) = 0.0f;
                    } else {
                                val14 = (vars->child);
                                if ((*(u8 *)((s8 *)(val14) + 0x60)) & 2) {
                                    mode3A6 = (s16) val45;
                                    if (mode3A6 == 0) {
                                        if ((*(s32 *)((s8 *)(g_space_ship_pickup_slots) + 0xC)) == 0) {
                                            ptr6 = moby->rot_rows[2];
                                            moby_set_state(moby, 0x24, 5);
                                            orbit_update_pal(moby, 6, 0, 3, 3, 1.0f);
                                            (vars->approach_speed) = 0.0f;
                                        } else {
                                        ptr6 = moby->rot_rows[2];
                                        table_decrement_timer();
                                        }
                                    } else if (mode3A6 == 1) {
                                        orbit_update_pal(moby, 2, 0, 3, 2, 1.0f);
                                        ptr6 = moby->rot_rows[2];
                                        (vars->turn_delay) = 0;
                                    } else {
                                        ptr6 = moby->rot_rows[2];
                                        if (mode3A6 == 2) {
                                            if ((vars->flt) > 30.0f) {
                                                moby_set_state(moby, 0x24, 5);
                                                (vars->approach_speed) = 0.0f;
                                            }
                                        }
                                    }
                                } else {
                                    val57 = (*(u8 *)((s8 *)(val14) + 0x43));
                                    if (val57 == 3) {
                                        if ((moby_get_anim_value((void *) val14) >= 4.0f) && ((vars->last_child_anim) < 4.0f)) {
                                            space_ship_run_attached_part_effect(moby, 1, (s32)g_hero.moby, 0, 0);
                                            ptr6 = moby->rot_rows[2];
                                        } else {
                                            ptr6 = moby->rot_rows[2];
                                            if ((moby_get_anim_value((void *) (vars->child)) >= 2.0f) && ((vars->last_child_anim) < 2.0f)) {
                                                space_ship_run_attached_part_effect(moby, 2, (s32)g_hero.moby, 0, 0);
                                            }
                                        }
                                    } else if (val57 == 14) {
                                        if ((moby_get_anim_value((void *) val14) > 22.0f) && (moby_get_anim_value((void *) (vars->child)) < 55.0f)) {
                                            ptr6 = moby->rot_rows[2];
                                            (*(f32 *)((s8 *)((vars->child)) + 0x48)) = 1.0f;
                                        } else {
                                            ptr6 = moby->rot_rows[2];
                                            if (moby_get_anim_value((void *) (vars->child)) >= 10.0f) {
                                                f32 t = moby_get_anim_value((void *) (vars->child));
                                                VecQuad *d = &scratch[0].q;
                                                if (t <= 22.0f) {
                                                *d = *(VecQuad *)moby->position;
                                                vec_scale_to_length(&scratch[1].q, ptr6, 3.0f);
                                                FastVecAdd(&scratch[1].q, &scratch[1].q, moby->rot_rows);
                                                FastVecAdd(d, d, &scratch[1].q);
                                                keyed_object_place(moby, d, 0);
                                                (*(f32 *)((s8 *)((vars->child)) + 0x48)) = 0.35f;
                                                }
                                            }
                                        }
                                    } else {
                                        ptr6 = moby->rot_rows[2];
                                        FastDecTimer((s32)&vars->turn_delay);
                                        if ((vars->turn_delay) <= 0) {
                                            val3 = (vars->reload_attack_mode);
                                            if (val3 == 1) {
                                                orbit_update_pal(moby, 3, 0, 3, 2, 1.0f);
                                                anim_start_blended_pal(vars->wreck_part, 5, 0, 3);
                                            } else if (val3 == 0) {
                                                val20 = (*(s32 *)((s8 *)(g_space_ship_pickup_slots) + 0xC));
                                                if (val20 > 0) {
                                                    (*(s32 *)((s8 *)(g_space_ship_pickup_slots) + 0xC)) = (s32) (val20 - 1);
                                                }
                                                orbit_update_pal(moby, 0xE, 0, 3, 2, 1.0f);
                                                anim_start_blended_pal(vars->wreck_part, 5, 0, 3);
                                            }
                                        }
                                    }
                                }
                    }
                    if (((vars->flt) >= 38.0f) || ((vars->flt) <= 32.0f)) {
                        work_int1 = 0;
                        if ((vars->flt) > 32.0f) {
                            val34 = 3;
                            flt16 = math_fabs((vars->flt) - 35.0f);
                            if ((u16) (vars->range_side) >= 2U) {
                                work_int1 = 1;
                                (vars->path_step) = (u16) -(s32) (vars->path_step);
                            }
                            val49 = 1;
                        } else {
                            val34 = 2;
                            flt16 = math_fabs((vars->flt) - 35.0f);
                            val2 = (s16) (vars->range_side);

                            if ((val2 != 0) && (val2 != 2)) {
                                work_int1 = 1;
                                (vars->path_step) = (u16) -(s32) (vars->path_step);
                            }
                            val49 = 2;
                        }
                        (vars->range_side) = val49;
                        if ((u16) (moby->state_time) < 0x32) {
                            ptr3 = (s32 *) g_ship_path_table[((OwnerD708 *) vars)->paths[(vars->previous_lane)]];
                            if (work_int1 == 0) {
                                val40 = (vars->entry_end) + 1;
                                if (val40 >= *ptr3) {
                                    val40 = -1;
                                    (vars->path_step) = 1U;
                                } else {
                                    {
                                        VecQuad next = (*(VecQuad *)((s8 *)(((s8 *) ptr3 + (val40 * 0x10))) + 0x10));
                                        scratch[0].q = next;
                                    }
                                    arena_push_point_out(&scratch[0].q, 8.0f);
                                }
                                val39 = (vars->entry_end) - 1;
                                if (val39 < 0) {
                                    val39 = -1;
                                    (*(s16 *)&vars->path_step) = -1;
                                } else {
                                    {
                                        VecQuad prev = (*(VecQuad *)((s8 *)(((s8 *) ptr3 + (val39 * 0x10))) + 0x10));
                                        scratch[1].q = prev;
                                    }
                                    arena_push_point_out(&scratch[1].q, 8.0f);
                                }
                                if (val40 != -1) {
                                    FastVecSub(&scratch[3].q, &scratch[0].q, moby->position);
                                    FastVecSub(&scratch[4].q, (VecQuad *)g_hero.motion.pos, moby->position);
                                    scratch[2].f[0] = FastVecDot(&scratch[3].q, &scratch[4].q);
                                }
                                if (val39 != -1) {
                                    FastVecSub(&scratch[3].q, &scratch[1].q, moby->position);
                                    FastVecSub(&scratch[4].q, (VecQuad *)g_hero.motion.pos, moby->position);
                                    scratch[2].f[1] = FastVecDot(&scratch[3].q, &scratch[4].q);
                                }
                                if (val34 == 3) {
                                    if ((val40 != -1) && (val39 != -1)) {
                                        if ((scratch[2].f[0] > scratch[2].f[1]) && (scratch[2].f[0] > 0.0f)) {
                                            (vars->path_step) = 1;
                                        }
                                    } else if ((val40 == -1) && (scratch[2].f[1] > 0.0f)) {
                                        (*(s16 *)&vars->path_step) = -1;
                                    } else if ((val39 == -1) && (scratch[2].f[0] > 0.0f)) {
                                        (vars->path_step) = 1;
                                    }
                                } else if (val34 == 2) {
                                    if ((val40 != -1) && (val39 != -1)) {
                                        if (scratch[2].f[0] < scratch[2].f[1]) {
                                            (vars->path_step) = 1;
                                        } else {
                                            (*(s16 *)&vars->path_step) = -1;
                                        }
                                    } else if ((val40 == -1) && (scratch[2].f[1] < 0.0f)) {
                                        (*(s16 *)&vars->path_step) = -1;
                                    } else if ((val39 == -1) && (scratch[2].f[0] < 0.0f)) {
                                        (vars->path_step) = 1;
                                    }
                                }
                            }
                        }
                        if ((work_int1 != 0) || (near = ((VecQuad *)vars->approach_point), fast_vec_dist(moby->position, near) < 2.0f)) {
                            val1 = (vars->entry_end) + (*(s16 *)&vars->path_step);
                            ptr14 = g_ship_path_table[((OwnerD708 *) vars)->paths[(vars->previous_lane)]];
                            if (val1 < 0) {
                                WalkPathPickNext(moby, val34, 1, (*(f32 *)((s8 *)(ptr14) + 0x1C)));
                            } else {
                                val25 = (*(s32 *)((s8 *)(ptr14) + 0));
                                if (val1 >= val25) {
                                    WalkPathPickNext(moby, val34, 1, ((PathD708 *) ptr14)->points[val25 - 1].f[3]);
                                } else {
                                    (vars->entry_end) = val1;
                                }
                            }
                            *(VecQuad *)vars->approach_point = (*(VecQuad *)((s8 *)((((vars->entry_end) * 0x10) + g_ship_path_table[((OwnerD708 *) vars)->paths[(vars->previous_lane)]])) + 0x10));
                            arena_push_point_out(((VecQuad *)vars->approach_point), 8.0f);
                        } else {
                            FastVecSub(&scratch[0].q, near, moby->position);
                            flt16 = flt16 * 0.0625f;
                            if (flt16 > 0.5f) {
                                flt16 = 0.5f;
                            }
                            vec_scale_to_length(&scratch[0].q, &scratch[0].q, flt16);
                            FastVecAdd(moby->position, moby->position, &scratch[0].q);
                            arena_push_point_out(moby->position, 8.0f);
                            (*(s32 *)&vars->steer_speed) = 0;
                        }
                    }
                    math_steer_along_direction(moby, &vars->steer_yaw, &vars->steer_speed, ptr6, g_space_ship_steer_param_a, g_space_ship_steer_param_b, -1.0f);
                    break;
                case 36:                            /* switch 2 */
                    if (gravity_get_center_distance(moby->position) <= g_planet_radius) {
                        moby_set_state(moby, 5, 0);
                        (vars->attack_kind) = 0;
                        (vars->steer_yaw) = (vars->steer_speed) = 0.0f;
                    } else {
                        work_float = gravity_get_center_distance(moby->position) - g_planet_radius;
                        scratch[1].q = *(VecQuad *)moby->position;
                        arena_push_point_out(&scratch[1].q, 0.0f);
                        FastVecSub(&scratch[0].q, &scratch[1].q, moby->position);
                        math_step_value_toward_target(&work_float, &vars->approach_speed, 0.0f, 0.016f, 0.016f, 0.40000004f);
                        vec_scale_to_length(&scratch[0].q, &scratch[0].q, -(vars->approach_speed));
                        FastVecAdd(moby->position, moby->position, &scratch[0].q);
                    }
                    break;
                case 30:                            /* switch 2 */
                    if ((moby->state) == 0x1E) {
                        if (((vars->facing_hero) != 0) && ((vars->path_is_clear) != 0)) {
                            flt11 = (vars->flt);
                            if (flt11 < g_space_ship_threshold) {
                                if ((math_random_int_below(5) == 0) && ((*(s32 *)((s8 *)(g_space_ship_pickup_slots) + 8)) != 0)) {
                                    moby_set_state(moby, 0x21, 5);
                                    (vars->reload_attack_mode) = 3;
                                } else {
                                    orbit_update_pal(moby, 0xD, 0, 3, 3, g_space_ship_orbit_arg);
                                    moby_set_state(moby, 0x1F, 4);
                                }
                            } else if (flt11 < 33.0f) {
                                val38 = 0;
                                val35 = (*(s32 *)((s8 *)(g_space_ship_pickup_slots) + 8)) != 0;
                                if ((vars->hurt_stage) > 0) {
                                    val38 = (*(s32 *)((s8 *)(g_space_ship_pickup_slots) + 0xC)) != 0;
                                }
                                if ((val35 != 0) && (val38 != 0)) {
                                    if (math_random_int_below(2) != 0) {
                                        val35 = 0;
                                    } else {
                                        val38 = 0;
                                    }
                                }
                                if (val35 != 0) {
                                    val17 = (*(s32 *)((s8 *)(g_space_ship_pickup_slots) + 8));
                                    if (val17 >= 0x32) {
                                        (vars->ammo_needed) = (s16) ((u16) (*(s32 *)((s8 *)(g_space_ship_pickup_slots) + 8)) - math_random_int_below(0x23));
                                    } else {
                                        if (val17 >= 3) {
                                            (vars->ammo_needed) = (s16) math_random_int_below(val17 / 2);
                                        } else {
                                            (vars->ammo_needed) = 1;
                                        }
                                    }
                                    if (math_random_int_below(4) != 0) {
                                        moby_set_state(moby, 0x20, 4);
                                    } else {
                                        moby_set_state(moby, 0x21, 5);
                                        (vars->reload_attack_mode) = 1;
                                    }
                                } else if (val38 != 0) {
                                    moby_set_state(moby, 0x21, 5);
                                    (vars->reload_attack_mode) = 0;
                                } else {
                                    moby_set_state(moby, 0x12, 9);
                                }
                            } else {
                                WalkPathUpdate_pal(moby);
                            }
                        } else {
                            WalkPathUpdate_pal(moby);
                        }
                    }
                    break;
                case 1:                             /* switch 2 */
                    if (g_space_ship_timer < 0xC8) {
                        moby_check_target_point_from_offset(moby, (VecQuad *)&g_hero.motion);
                        if (flag_set_first_pending(moby) != 0) {
                            orbit_update_pal(moby, 0, 0, 0, 3, 1.0f);
                            anim_start_blended_pal(vars->wreck_part, 7, 0, 0);
                        }
                        if ((vars->move.ground_frames) == 0) {
                            moby_call_helper_with_blocks_pal(moby);
                        }
                    }
                    break;
                case 2:                             /* switch 2 */
                    moby_check_target_point_from_offset(moby, (VecQuad *)&g_hero.motion);
                    if (flag_set_first_pending(moby) != 0) {
                        orbit_update_pal(moby, 0, 0, 3, 3, 1.0f);
                        anim_start_blended_pal(vars->wreck_part, 4, 0, 3);
                    } else if ((vars->attack_delay) <= 0) {
                        orbit_update_pal(moby, 0, 0, 0x11, 3, 1.0f);
                        (vars->attack_delay) = (s16) (math_random_int_below(7) + 0x16);
                    }
                    FastDecTimer((s32)&vars->attack_delay);
                    if ((vars->move.ground_frames) == 0) {
                        moby_call_helper_with_blocks_pal(moby);
                    }
                    break;
                case 3:                             /* switch 2 */
                    moby_check_target_point_from_offset(moby, (VecQuad *)&g_hero.motion);
                    if (flag_set_first_pending(moby) != 0) {
                        orbit_update_pal(moby, 0, 0, 3, 3, 1.0f);
                        anim_start_blended_pal(vars->wreck_part, 4, 0, 3);
                    }
                    if ((u16) (moby->state_time) >= 0x77) {
                        moby_set_state(moby, 0x12, 9);
                    } else if ((vars->attack_delay) <= 0) {
                        orbit_update_pal(moby, 0, 0, 0x11, 3, 1.0f);
                        (vars->attack_delay) = (s16) (math_random_int_below(7) + 0x16);
                    }
                    FastDecTimer((s32)&vars->attack_delay);
                    if ((vars->move.ground_frames) == 0) {
                        moby_call_helper_with_blocks_pal(moby);
                    }
                    break;
                case 4:                             /* switch 2 */
                    if (flag_set_first_pending(moby) != 0) {
                        orbit_update_pal(moby, 0, 0, 3, 3, 1.0f);
                        anim_start_blended_pal(vars->wreck_part, 4, 0, 3);
                    }
                    if ((u16) (moby->state_time) >= 0x4B1U) {
                        moby_set_state(moby, 0x12, 9);
                    } else if ((vars->attack_delay) <= 0) {
                        orbit_update_pal(moby, 0, 0, 0x11, 3, 1.0f);
                        (vars->attack_delay) = (s16) (math_random_int_below(7) + 0x16);
                    }
                    FastDecTimer((s32)&vars->attack_delay);
                    if ((vars->move.ground_frames) == 0) {
                        moby_call_helper_with_blocks_pal(moby);
                    }
                    break;
                case 37:                            /* switch 2 */
                    break;
                }
                ptr13 = (vars->end_effect);

                if (ptr13 == NULL) {
                    (vars->end_effect) = effect_create_attached(moby, moby->position);
                } else {
                    moby_store_position_private(ptr13, moby->position);
                }
                (vars->anim_value) = moby_get_anim_value(moby);
                (vars->last_child_anim) = moby_get_anim_value((void *) (vars->child));
                space_ship_align_parts_at_end(moby);
                pickup_update_spawned(moby);
                moby_update_timed(moby);
                space_ship_tilt_attached_part_pal(moby);
                if ((vars->attack_kind) == 3) {
                if ((list_has_key((s32) moby, (s32) (vars->previous_lane)) != 0) && ((u32) ((moby->next_seq) - 0xB) < 2U)) {
                    val15 = (vars->child);
                    val58 = (*(u8 *)((s8 *)(val15) + 0x43));
                    switch (val58) {
                    case 0xA:
                        if ((moby_get_anim_value((void *) val15) > 7.0f) && (moby_get_anim_value((void *) (vars->child)) < 12.0f)) {
                            (moby->collision) = 0;
                            coll_test_hit_at_bone((void *) (vars->child), 3, 4.0f, 50.0f, 0x8B0000, 0.0f, 0, 2, 0);
                            (moby->collision) = (s32) (moby->pclass->collision);
                        }
                        if ((*(u8 *)((s8 *)((vars->child)) + 0x60)) & 2) {
                            (vars->was_hit) = 0;
                            orbit_update_pal(moby, 9, 0, 3, 2, 1.0f);
                            (vars->was_hit) = 1;
                        }
                        break;
                    case 9:
                        if ((moby_get_anim_value((void *) val15) > 7.0f) && (moby_get_anim_value((void *) (vars->child)) < 12.0f)) {
                            (moby->collision) = 0;
                            coll_test_hit_at_bone((void *) (vars->child), 4, 4.0f, 50.0f, 0x8B0000, 0.0f, 0, 2, 0);
                            (moby->collision) = (s32) (moby->pclass->collision);
                        }
                        if ((*(u8 *)((s8 *)((vars->child)) + 0x60)) & 2) {
                            (vars->was_hit) = 0;
                            orbit_update_pal(moby, 0xA, 0, 3, 2, 1.0f);
                            (vars->was_hit) = 1;
                        }
                        break;
                    default:
                        (vars->was_hit) = 0;
                        orbit_update_pal(moby, 9, 0, 3, 2, 1.0f);
                        (vars->was_hit) = 1;
                        break;
                    }
                    (vars->has_child_hit) = 1;
                } else if (((vars->has_child_hit) != 0) && ((*(u8 *)((s8 *)((vars->child)) + 0x60)) & 2)) {
                    (vars->has_child_hit) = 0;
                    (vars->was_hit) = 0;
                    frame = moby_get_anim_value(moby);
                    orbit_update_pal(moby, (s32) (moby->next_seq), (s32) frame, 3, 2, 1.0f);
                }
                } else {
                    (vars->has_child_hit) = 0;
                    (vars->was_hit) = 0;
                }
                ptr7 = vars->wreck_part;
                if ((*(u8 *)((s8 *)(ptr7) + 0x60)) & 2) {
                    val53 = (moby->behavior);
                    if ((u32) (val53 - 4) >= 2U) {
                        val23 = val53 & 0xFF;
                        if ((val23 != 8) && (val23 != 1) && (val23 != 2) && ((moby->state) != 0x26)) {
                            if (math_random_int_below(5) != 0) {
                                anim_start_blended_pal(vars->wreck_part, 0, 0, 0x8);
                            } else {
                                anim_start_blended_pal(vars->wreck_part, 7, 0, 0x8);
                            }
                        }
                    }
                } else if (((*(u8 *)((s8 *)(ptr7) + 0x43)) == 6) && ((moby->behavior) != 8) && ((moby->state) != 0x26)) {
                    anim_start_blended_pal(ptr7, 7, 0, 0x8);
                }
                if ((u32) ((moby->next_seq) - 0xB) < 2U) {
                    VecQuad *d = &scratch[0].q;
                    qcopy(d, (VecQuad *)moby->position);
                    vec_scale_to_length(&scratch[1].q, vars->ship_up, 12.0f);
                    FastVecAdd(&scratch[1].q, &scratch[1].q, d);
                    if (CollLine(d, &scratch[1].q, 0x12, 0, 0) != 0) {
                        *(VecQuad *)moby->position = g_spawn_point;
                    }
                }
                if ((moby->state) != 0x26) {
                    flt12 = (f32) ((s16) (vars->info.max_health) / 3);
                    flt1 = (vars->info.health);
                    if (flt1 < flt12) {
                        if (g_space_ship_blended_value == 0) {
                            {
                                f32 ratio = flt1 / (f32) ((s16) (vars->info.max_health) / 3);
                                g_space_ship_blended_value = g_space_ship_value_min + (s32) ((f32) (g_space_ship_value_max - g_space_ship_value_min) * ratio);
                            }
                            if (math_random_int_below(2) != 0) {
                                part_spawn_scatter_pal((s32) moby, math_random_int_below(4), 0, g_space_ship_scatter_param);
                            } else {
                                part_spawn_scatter_pal((vars->child), math_random_int_below(6), 0, g_space_ship_scatter_param);
                            }
                        } else {
                            fast_dec_word_timer(&g_space_ship_blended_value);
                        }
                    }
                }
        }
    }
}
