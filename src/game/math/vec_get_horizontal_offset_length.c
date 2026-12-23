#include "include_asm.h"
#include "names.h"

/* Qwen draft (branch qwen/autonomy, 9650d156), checked by tools/check.py */
// Helper function declarations, using exact symbol names from externals
void vec_transform_by_object_or_given(char *, char *, char *, char *);

float vec_length_xy(unsigned char (*)[16]);

/* Transforms a vector by the given matrix, or into the object's local axes when there is none,
   and returns its horizontal length. */
float vec_get_horizontal_offset_length(char *object, char *vector, char *matrix) {
    unsigned char offset[16];

    vec_transform_by_object_or_given(object, (char *)offset, vector, matrix);
    return vec_length_xy((unsigned char (*)[16])offset);
}

/* Transforms a vector by the given matrix, or into the object's local axes when there is none,
   and returns its z component. */
float vec_get_vertical_offset(char *object, char *vector, char *matrix) {
    float offset[4];
    vec_transform_by_object_or_given(object, (char *)offset, vector, matrix);
    return offset[2];
}

/* D_001A8CB0 is `sda`: cc1 emits its address as one `la` insn, which changes the schedule so
   that parameter a is copied to $v0 on entry and moved to $a2 in the call's delay slot, as in
   retail. Without `sda` the copy is coalesced and the function is 116 bytes. */
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecScale(void *, void *, float);
extern char g_origin_vector[] __attribute__((sda));

/* Writes the level unit vector between a point and the position in g_origin_vector. It points
   from the point toward that position when toward is nonzero, and the other way when it is 0. */
void vec_compute_flat_direction_from_point(char *point, char *direction, int toward)
{
    FastVecSub(direction, g_origin_vector, point);
    *(int *)(direction + 8) = 0;
    vec_scale_to_length(direction, direction, 1.0f);
    if (toward == 0)
        FastVecScale(direction, direction, -1.0f);
}
