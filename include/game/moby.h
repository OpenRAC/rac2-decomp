#ifndef GAME_MOBY_H
#define GAME_MOBY_H

/* Mobys: states, hits, movement, links. See docs/game/mobys.md. */

#include "common.h"

struct BobbingSpinningObjectVars;
struct HitInfo;
struct HitReaction;
struct Manipulator;
struct Moby;
struct MobyTrail;
struct SparkBurst2Vars;
struct UiSprite;

extern void AttachManipulator(struct Moby *moby, u32 joint_id, struct Manipulator *part);
extern void BuildObjectAttachmentTransforms(void *, void *, int, int, int, int, int, int);
extern void DeleteMoby(void *object);
extern int GetFirstMobyInGroup(void *out, int group, int include_inactive, int only_inactive);
extern int GetNextMobyInGroup(void *out_moby, struct Moby *moby, int include_inactive, int only_inactive);
extern void QueueMobyImpact(struct Moby *moby, struct HitInfo *request);
extern void RebuildRegionObjectMembership(void);
extern void ScatterObjectPieces(void *, void *, void *, void *, int, int, int, int, int, int, int);
extern void SetDeathBits(struct Moby *moby, int flags, int);
extern void *SpawnEA7Moby(void *owner, void *direction, void *position, int, float speed);
extern void SpawnExplosionEffects(void *, void *, void *, float, float, int, int, int, float, float, float, float,
    int, float, int, int, int, int, int);
extern void *SpawnJointFollowParticle(struct Moby *target, int color, u32 duration, u32 joint, float value);
extern float cubic_hermite_scalar(float before, float start, float end, float after, float t);
extern unsigned int follower_get_state(void *owner);
extern int follower_has_reached_target(void *owner);
extern void follower_set_push_vector(void *owner, void *src);
extern void follower_set_state(void *owner, unsigned int value);
extern void global_object_start(void *, int value);
extern int group_count_alive(void *self);
extern void group_destroy_attached_parts(void *object, void *entries);
extern int group_pass_lead_token(struct Moby *self);
extern void group_sync_counter(void *object, void *field);
extern int list_is_key_missing(int key);
extern int moby_aim_at_target_offset(struct Moby *object, void *target);
extern int moby_aim_move_record_at_target(struct Moby *moby, void *target_position, float horizontal_speed,
    float gravity);
extern int moby_apply_damage_to_object(struct Moby *object, struct HitReaction *state, int special);
extern void moby_bob(struct Moby *moby_words, struct BobbingSpinningObjectVars *phase, void *previous_offset,
    float amplitude, float phase_step, float base_height);
extern void moby_check_player_in_view_and_range(struct Moby *moby, int require_on_screen, float max_distance);
extern int moby_check_target_point_from_offset(void *object, void *target);
extern int moby_class_id_to_table_index(int class_id);
extern void moby_compute_local_point(void *moby, void *out, float, float y, float z);
extern void moby_copy_color(void *object, void *target);
extern void moby_copy_hero_light(struct Moby *moby);
extern void moby_copy_joint_transform_to_object(struct Moby *source, struct Moby *dest, int joint_index,
    int flip_mask);
extern int moby_count_group_not_in_state(int index, int value);
extern int moby_count_group_side_from_object(void *, int, int);
extern void moby_destroy_linked(struct Moby *object);
extern void moby_detach_manipulator(struct Moby *moby, struct Manipulator *part);
extern int moby_dispatch_action_by_kind(void *, void *);
extern void *moby_find_linked_object(struct Moby *src_obj);
extern void *func_00270280(int record_id);
extern void moby_finish_release_child(struct Moby *moby);
extern void moby_forward_position_call(struct Moby *object, void *output, int mode);
extern int moby_fuse_linked_objects(struct Moby *moby, void *position, void *rotation, void *linked_mobys, int count);
extern void moby_get_anim_entry_count(struct Moby *object, void *count, void *value);
extern float moby_get_anim_value(struct Moby *moby);
extern int moby_get_attachment_rotation_angles(void *, struct Moby *platform, void *world_position,
    void *world_angles, void *local_position, void *local_angles);
extern int moby_get_busy_flag(struct Moby *moby);
extern void *moby_get_controller(struct Moby *moby);
extern void moby_get_facing_direction(void *object, void *destination);
extern void *moby_get_hit(struct Moby *moby, u32 flag_mask, int keep_hit);
extern void *moby_get_hit_reaction(struct Moby *moby);
extern void *moby_get_motion_data(struct Moby *);
extern struct Moby *moby_get_or_find_target(void *, void *, float, float, float, float, float, int);
extern void *moby_get_ride(struct Moby *moby);
extern void *moby_get_target_info(struct Moby *moby);
extern void *moby_get_vars_word_18(struct Moby *object);
extern int moby_handle_request_slot_state(int index);
extern int moby_has_free_child_slot_state2(struct Moby *moby);
extern void moby_init_child_from_parent(struct Moby *child, struct Moby *parent);
extern void moby_init_instance(void *object, int class_id);
extern void moby_init_spawned_sub_object(struct Moby *object, int flag);
extern int moby_is_class_71(struct Moby *object);
extern int moby_is_first_state(struct Moby *moby);
extern int moby_is_in_selected_zone(void *object);
extern int moby_is_in_special_class_range(struct Moby *moby);
extern int moby_is_in_use(void *moby);
extern int moby_is_state_six(void *moby);
extern int moby_is_state_two(struct Moby *object);
extern void *moby_l00_spawn_child(struct Moby *parent, int kind, int state);
extern int moby_l01_turn_toward_target(void *moby, void *target);
extern void moby_mark_flag_and_append_to_list(int index);
extern void moby_mark_table_entry_flagged(unsigned int index);
extern float moby_measure_step_angle(void *object, void *input, void *transform);
extern void moby_mix_on_inner_data(struct Moby *object, void *first, void *second, float amount);
extern int moby_move_and_collide(struct Moby *object, void *movement, int flags, float height, float radius,
    float offset);
extern int moby_move_over_ground(void *, void *, void *, float, float, float, float, int);
extern int moby_move_to_target_temp_limits(void *moby, void *target, int flags, float step_amount, float max_speed,
    float acceleration);
extern void moby_play_anim_and_link(struct Moby *moby, int anim_id, int, int, int target_bits, float);
extern int moby_process_collision_hit(void *, int, int, int);
extern void moby_push_axis_to_linked_node(float, float y);
extern void moby_queue_knockback_for_nodes(struct Moby *attacker, void *center, void *targets, int count,
    int skip_moby, int hit_flags, int t2, int t3, float damage, float push_speed, float lift_speed);
extern void moby_release_from_group(void *moby);
extern void moby_reset_action_state(struct Moby *moby);
extern void moby_reset_matching_effects(struct Moby *moby);
extern void moby_reset_vars_defaults(void *vars);
extern void moby_ride_from_poses(void *info, void *movement, void *old_rotation, void *rotation);
extern void moby_rotate_about_point(struct Moby *self, void *point, float, float y, float z);
extern void moby_scatter_group_on_radius(struct Moby *moby, void *center, float radius);
extern void moby_set_anim_type_three(void *moby, int unused_a1, int unused_a2);
extern void moby_set_animation_and_speed(struct Moby *moby, int anim_index, int unused_param, int blend_frames);
extern void moby_set_byte_on_group(int group, int value);
extern void moby_set_controller_speed_limits(void *object, float, float y, float z, float w);
extern void moby_set_flag_bit(struct Moby *object, int enable);
extern void moby_set_group_enabled(int group_id, int enabled);
extern void moby_set_group_random_push(void *moby, void *center, float radius);
extern void moby_set_light_color(void *moby, int color);
extern int moby_set_path(void *, int, int);
extern void moby_set_state(struct Moby *moby, int new_state, int sub_state);
extern void *moby_spawn_bolt_pickup(void *source, void *position, void *velocity, u32 flags, int value, int kind);
extern struct Moby *moby_spawn_class_a(struct Moby *object);
extern struct Moby *moby_spawn_class_b(struct Moby *object);
extern struct Moby *moby_spawn_class_c(struct Moby *object);
extern void *moby_spawn_scaled_effect(void *data, float scale);
extern void *moby_spawn_shot_effect(struct Moby *owner, void *pos, void *dir, int color1, int color2, int orient,
    int kind, int value, float scale);
extern int moby_start_effect_from_entry(void *, float);
extern void moby_start_or_forward_anim(void *, int, int, float);
extern int moby_step_at_own_position(struct Moby *moby);
extern int moby_step_at_own_position_factor(struct Moby *owner, float factor);
extern int moby_step_controller(struct Moby *self, void *target, float amount);
extern void moby_store_position_in_pvars(struct Moby *moby, void *source);
extern void moby_trail_end(void *owner);
extern void moby_trail_start(void *target, struct MobyTrail *object);
extern void moby_trail_update(int, int);
extern void moby_transform_joint_point(struct Moby *moby, int joint_index, void *out);
extern int moby_transform_point_and_rotation_by_parent(void *, struct Moby *object, struct SparkBurst2Vars *position,
    void *rotation, struct SparkBurst2Vars *out_position, void *out_rotation);
extern int moby_transform_point_by_attachment(void *, struct Moby *platform, void *point, void *delta);
extern float moby_turn_toward_position(void *object, void *target, void *value, float speed, float damping,
    float limit);
extern int moby_turn_toward_target_and_step(struct Moby *self, void *target, float amount);
extern float moby_update_aim_target_strength(void *, void *);
extern void moby_update_attached_transforms(struct Moby *parent, void *entries);
extern void moby_update_ground_check(struct Moby *moby);
extern void moby_update_movement_state(struct Moby *moby);
extern void moby_wander_around_home_point(void *object_ptr, void *state_ptr, float speed, float slope_limit);
extern void moby_wobble(struct Moby *moby_words, void *tilt_phase, struct Moby *turn_phase, float amplitude,
    float tilt_step, float turn_step);
extern void object_copy_vector_to_selected(void *vec);
extern int path_measure_moby_against_entry(void *object, int index, float base);
extern int route_check_points(u32 pool_index, void *first, void *second);
extern void route_set_node_enabled_flag(u32 pool_index, void *point, int enabled);
extern void sprite_draw(struct UiSprite *object);
extern void table_reset_working_values(void);
extern void tracked_moby_set_state(int use_first_state, int slot_value);
extern void func_002B0A18(int first, int second);

#endif /* GAME_MOBY_H */
