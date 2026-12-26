#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/space_ship_trace.h"

typedef int Quadword __attribute__((mode(TI)));
extern int math_random_int_below(int);
extern void FastVecScale(void *, void *, float);
extern void matrix_mul_vec3(void *, void *, void *);
extern void func_L22_002F3B38(void *, void *, void *);
extern float FastVecDot(void *, void *);
extern Quadword g_trace_axis;
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern int CollLine(void *, void *, int, int, int);
extern float g_planet_radius __attribute__((sda));

/* Sends a short test line ahead of the ship. If it hits a surface, it works out a safe point to steer toward and returns 1. */
int space_ship_trace_safe_point_ahead(Moby *obj) {
    struct { Quadword start, end, axis, direction, projection, epsilon, offset, blended; } v;
    SpaceShipTraceVars *st = obj->pvars;
    v.end = 0;
    *(float *)((char *)&v.end + 8) = st->unk_114 + st->unk_110;
    v.axis = 0;
    *(float *)&v.axis = 4.0f;
    v.start = v.end;
    *(float *)((char *)&v.axis + 4) = (float)math_random_int_below(8) * 0.4285714626312256f + -1.5f;
    *(float *)((char *)&v.axis + 8) = st->unk_114 + st->unk_110;
    v.end = v.axis;
    FastVecScale(&v.start, obj->rot_rows[2], *(float *)((char *)&v.start + 8));
    FastVecAdd(&v.start, &v.start, obj->position);
    matrix_mul_vec3(&v.end, &v.end, obj->rot_rows);
    FastVecAdd(&v.end, &v.end, obj->position);
    if (CollLine(&v.start, &v.end, 0x12, 0, 0)) {
        qcopy(&v.axis, &g_trace_axis);
        v.epsilon = 0;
        *(float *)&v.epsilon = 0.0009765625f;
        *(float *)((char *)&v.epsilon + 4) = 0.0009765625f;
        *(float *)((char *)&v.epsilon + 8) = 0.0009765625f;
        func_L22_002F3B38(&v.axis, &v.axis, &v.epsilon);
        vec_scale_to_length(&v.axis, &v.axis, 1.0f);
        FastVecSub(&v.direction, &v.start, (char *)&g_trace_axis - 0x20);
        {
            float dot = FastVecDot(&v.direction, &v.axis);
            FastVecScale(&v.projection, &v.axis, dot);
        }
        FastVecSub(&v.offset, &v.direction, &v.projection);
        vec_scale_to_length(&v.offset, &v.offset, -30.0f);
        FastVecAdd(st->unk_390, obj->position, &v.offset);
        FastVecSub(&v.blended, st->unk_390, g_hero.motion.gravity_point);
        vec_scale_to_length(&v.blended, &v.blended, g_planet_radius);
        FastVecAdd(&v.blended, &v.blended, g_hero.motion.gravity_point);
        qcopy(st->unk_390, &v.blended);
        st->unk_378 = 1;
        vec_scale_to_length(&v.axis, &v.axis, 10.0f);
        FastVecAdd(&v.axis, &v.axis, (char *)&g_trace_axis - 0x20);
        return 1;
    }
    return 0;
}
