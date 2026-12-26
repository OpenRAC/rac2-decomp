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
extern int CollLine(char *, char *, int, char *, void *);

/* Casts a collision line from start to end for an object, aimed along the way the object faces, and returns what it hit. */
int coll_cast_object_line(void *owner, void *start, void *end, s32 queryMode,
                     f32 distance, f32 scale, s32 first, s32 second, s32 mode) {
    Moby *object = owner;
    Vec4 direction;
    HitInfo query;
    if (object->flags & MOBY_OWN_MATRIX) {
        qcopy(&direction, object->rot_rows);
    } else {
        direction.f[0] = FastCos(object->rot[2]);
        direction.f[1] = FastSin(object->rot[2]);
        direction.f[2] = 0.0f;
    }
    FastVecScale(&direction, &direction, scale);
    direction.f[2] = 1.0f;
    direction.f[3] = HIT_PUSH_MARK;
    make_hit_descriptor((char *)&query, (int)object, queryMode, distance, (Quad16 *)&direction);
    query.kind = first;
    query.strength = second;
    query.source_class = (u16)object->oclass;
    return CollLine(start, end, mode | 9, object, &query);
}
