#ifndef VECTOR_MATH_H
#define VECTOR_MATH_H

/* The vector and number helpers most of the game calls. A vector is four floats; w is often unused. */

extern void FastVecAdd(void *out, void *a, void *b);
extern void FastVecSub(void *out, void *a, void *b);
extern void FastVecScale(void *out, void *vector, float scale);
extern float FastVecLength(void *vector);
extern float FastVecDot(void *a, void *b);
extern float fast_vec_dist(void *a, void *b);
/* out = vector with its length set to length. */
extern void vec_scale_to_length(void *out, void *vector, float length);

extern float IntToFloat(int value);
extern int FloatToInt(float value);

/* Angles are in radians. */
extern float FastAddRotations(float a, float b);
extern float math_random_float_range(float low, float high);
extern int math_random_int_range(int low, int high);
/* A colour between two; amount 0 is from, 1 is to. */
extern int FastTweenColor(int from, int to, float amount);

#endif /* VECTOR_MATH_H */
