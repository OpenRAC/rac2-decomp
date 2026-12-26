#ifndef GAME_MATH_H
#define GAME_MATH_H

/* Vectors, matrices, angles and random numbers that vector_math.h does not have. */

#include "common.h"

struct GornArmedEnemyVars;
struct Moby;

extern void ApproachHeroVelocity(float rate);
extern f32 ApproachValue(void *value, float target, float step);
extern void BuildOffsetVectorPair(void *, void *, int, float, float);
extern int ComputeRegionRouteHeading(void *position, void *target, void *heading, void *nodes, int count,
    void *source_node, void *target_node, float override, float margin);
extern float FastArcSin(float);
extern float FastDiffRots(float, float);
extern void FastMemCopy(void *, void *, int);
extern void FastMemSet(void *, int, int);
extern void FastMemZero16(void *, int);
extern float FastNormalizeAngle(float);
extern f32 IntegerPower(int power, float base);
extern int IsPointInCuboid(void *point, int cuboid_index);
extern void RemoveMobyFromIndexList(void *, void *);
extern void clamp_vector_length(void *, void *, float);
extern void euler_rotation_basis(void *, void *);
extern void euler_to_matrix(void *, void *);
extern void euler_to_matrix_ee(void *, void *);
extern int fast_bsphere_check(void *, float);
extern int fast_dec_byte_timer(void *);
extern int fast_dec_float_timer(void *);
extern int fast_dec_word_timer(void *);
extern float fast_fmod(float, float);
extern float fast_subtract_rotations(float, float);
extern void lerp_vector(void *, void *, void *, float);
extern int level_has_pending_inner_flag(void *object);
extern void mat_align_to_dir(void *rotation, void *direction, void *out_matrix);
extern void mat_build_rotation_from_angles(void *out, void *angles);
extern void mat_build_rotation_toward_vector(void *dst, void *, void *, int normalized, float scale);
extern void mat_get_euler_angles(void *source, void *angles);
extern void mat_normalize_columns(void *);
extern void mat_transform_offset_two_matrices(void *source, void *result, void *origin, void *rotation_a,
    void *rotation_b);
extern void mat_transform_via_copy(void *quaternion, void *matrix);
extern void math_approach_target_with_braking(void *value, float target, float accel, float brake, float limit);
extern f32 math_blend_table_entries_by_clock(int, int);
extern void math_build_axis_angle_quat(void *, void *, float);
extern int math_closest_point_on_polygon_edge(void *out, void *, void *pts, int n);
extern float math_closest_point_on_segment(void *out, void *start, void *end, void *point);
extern void math_compute_aim_direction(void *result, void *target, float blend, float look_ahead, float max_angle);
extern float math_cosine_blend(float, float, float);
extern f32 math_ease_out_quad(float t);
extern f32 math_interpolate_between_limits(int low_limit, int high_limit, float low_value, float high_value);
extern int math_is_below_plane_within_depth(float value);
extern int math_is_value_within_step(struct Moby *moby, float mark);
extern void math_l00_interpolate_cubic_vector(void *out, struct GornArmedEnemyVars *start, void *end, void *previous,
    void *next, float ratio);
extern int math_l00_return_argument(int);
extern f32 math_lerp_float(float start, float end, float t);
extern int math_lerp_int(int from, int to, float fraction);
extern int math_lerp_int_fraction(int from, int to, float fraction);
extern float math_move_angle_toward_target(float angle, float target, float factor);
extern int math_ping_pong_blend_values(int first, int second, int span, int mode, int reset);
extern void math_random_planar_offset(void *out_vec, float radius);
extern f32 math_shortest_angle_delta(int, float, float);
extern f32 math_square(float value);
extern f32 math_step_int_toward_target(void *number, int target, int max_step);
extern float math_step_spring_damper_clamped(void *velocity, float current, float target, float spring, float damping,
    float limit);
extern float math_step_spring_damper_stored(void *velocity, float current, float target, float spring, float damping,
    float limit);
extern float math_step_value_toward_target(void *value, void *velocity, float target, float step, float acceleration,
    float maximum);
extern void math_store_angle_update_result(struct Moby *object, void *angle, int arg_a, int arg_b, float delta);
extern float math_turn_angle_toward_target(void *speed, float angle, float target, float acceleration, float damping,
    float limit);
extern int math_update_angle_and_blend(int, int, int, float);
extern float math_wrap_angle_to_pi(float);
extern void matrix_from_basis_rows(void *, void *);
extern void multiply_matrix(void *, void *, void *);
extern void multiply_matrix3x3(void *, void *, void *);
extern void multiply_quaternions(void *, void *, void *);
extern int point_in_path_xy(void *point, void *verts, int count);
extern int point_in_path_xy_by_id(void *, int, int);
extern void quaternion_nlerp(void *, void *, void *, float);
extern void quaternion_to_rotation_basis(void *, void *);
extern void vec_add_object_direction_scaled(void *object, void *destination, float scale);
extern void vec_add_offset(int, int, float, float, float);
extern void vec_add_transformed_or_copy(void *dest, void *source, void *extra);
extern void vec_add_transformed_point(void *, void *, float, float, float);
extern void vec_clamp_length(void *vector, float max_length);
extern void vec_compute_flat_direction_from_point(void *point, void *direction, int toward);
extern void vec_compute_object_to_target(struct Moby *object, void *target, void *result, float scale);
extern void vec_copy5_blend_first(void *dst, void *src, float angle);
extern float vec_dist_squared(void *origin, void *point);
extern float vec_distance_squared_xy(void *, void *);
extern void vec_fast_to_int_helper(void *, void *);
extern float vec_get_heading_angle(void *object, void *vector, void *extra);
extern float vec_get_horizontal_offset_length(void *object, void *vector, void *matrix);
extern float vec_get_vertical_offset(void *object, void *vector, void *matrix);
extern void vec_local_offset_to_world(struct Moby *object, void *out, float, float y, float z);
extern void vec_negate_and_forward(void *, void *, int);
extern void vec_pack_to_word(void *direction, void *packed_out);
extern void vec_set_direction_with_complement(void *out, void *dir, float length);
extern void vec_set_length_xy(void *, void *, float);
extern f32 vec_step_toward_target_limited(void *position, void *target, float max_step);
extern void vec_store_helper(void *);
extern void vec_store_transformed_entry(struct Moby *self, int idx, void *, float, float y);
extern void vec_transform_or_copy(void *dest, void *source);
extern void vec_unpack_from_word(void *result, void *source);

#endif /* GAME_MATH_H */
