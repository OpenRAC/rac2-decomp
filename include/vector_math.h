#ifndef VECTOR_MATH_H
#define VECTOR_MATH_H

/* The vector and number helpers most of the game calls. A vector is four floats; w is often unused. */

extern void FastVecAdd(void *out, void *a, void *b);
extern void FastVecSub(void *out, void *a, void *b);
extern void FastVecScale(void *out, void *vector, float scale);
extern float FastVecLength(void *vector);
extern float FastVecDot(void *a, void *b);
extern float fast_vec_dist(void *a, void *b);
extern void vec_clear_128(void *out);
extern float vec_length_xy(void *vector);
extern void FastVecCross(void *out, void *a, void *b);
extern float vec_distance_xy(void *a, void *b);
extern void vec_add_random_offset(void *vector, float amount);
extern void vec_random_direction(void *out, float min_length, float max_length);
/* A vector from a length and two angles. */
extern void vec_build_spherical_offset(void *out, float length, float yaw, float pitch);
extern void vec_rotate_by_quaternion(void *out, void *vector, void *quaternion);
/* Turns a vector around an axis. */
extern void math_apply_axis_rotation_to_quat(void *out, void *vector, void *axis, float angle);
extern void matrix_mul_vec3(void *out, void *vector, void *matrix);
extern void transform_vector(void *out, void *vector, void *matrix);
/* out = vector with its length set to length. */
extern void vec_scale_to_length(void *out, void *vector, float length);

extern float IntToFloat(int value);
extern int FloatToInt(float value);

/* Angles are in radians. */
extern float FastAddRotations(float a, float b);
extern float math_random_float_range(float low, float high);
extern int math_random_int_range(int low, int high);
extern int math_random_int_below(int limit); /* 0 to limit - 1 */
extern float math_random_signed_float_range(float low, float high); /* low to high, or the same below 0 */
extern float math_random_angle(void); /* -pi to pi */
extern float math_fast_sin_or_cos_a(float angle); /* the cosine (rac1-decomp's meaning, assumed) */
extern float math_fast_sin_or_cos_b(float angle); /* the sine (the same) */
extern float mat_fast_helper_a(float x, float y); /* the angle of a direction, like atan2(y, x) (assumed) */
extern float math_fabs(float value);
extern int gfx_pack_color_floats(float red, float green, float blue, float alpha); /* each 0 to 1 */
/* A colour between two; amount 0 is from, 1 is to. */
extern int FastTweenColor(int from, int to, float amount);

#endif /* VECTOR_MATH_H */
