#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/hit_info.h"


typedef struct { int a,b,c,d; } __attribute__((aligned(16))) Quad16;
/* Known 36-byte query fields; alignment supplies the measured 48-byte slot. */
extern float FastCos(float);
extern float FastSin(float);
extern void FastVecScale(void *, void *, float);
extern void make_hit_descriptor(char *, int, int, float, Quad16 *);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
/* The radius is loaded after the first pointer: it sits second in the parameter list. */
extern int coll_process_hit(void *, float, int, char *, void *);

/* The func_L01_003120A8 query with the facing taken from the object's frame (its +0xE0 row
   at a quarter, from its position) and a sweep through func_00277F48. */
int coll_sweep_from_object(void *owner, void *start, s32 queryMode, s32 first, s32 second, s32 mode,
                  f32 radius, f32 distance, f32 scale) {
    Moby *object = owner;
    Vec4 direction;
    HitInfo query;
    if (object->flags & MOBY_OWN_MATRIX) {
        vec_scale_to_length(&direction, object->rot_rows[2], 0.25f);
        FastVecAdd(&direction, &direction, object->rot_rows);
    } else {
        direction.f[0] = FastCos(object->rot[2]);
        direction.f[1] = FastSin(object->rot[2]);
        direction.f[2] = 1.0f;
    }
    FastVecScale(&direction, &direction, scale);
    direction.f[3] = HIT_PUSH_MARK;
    make_hit_descriptor((char *)&query, (int)object, queryMode, distance, (Quad16 *)&direction);
    query.kind = first;
    query.strength = second;
    query.source_class = (u16)object->oclass;
    return coll_process_hit(start, radius, mode, object, &query);
}
