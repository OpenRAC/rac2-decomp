#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct UpdateCollisionRingVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ void *unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ u8 pad_30[0x4];
    /* 0x34 */ f32 unk_34;
} UpdateCollisionRingVars;

/* func_L07_003F4578 reads its parameters through $gp, so it has a -G8 unit of its own.
   D_L07_001B0E78_4 is the absolute (macro) form of D_L07_001B0E78's address; retail
   reads E78 through $gp and E7C through lui. `next` takes both the quotient and the
   remainder of `% 32` (expand_divmod's target), which leaves that chain to global-alloc
   as in retail. */

typedef union { s32 q __attribute__((mode(TI))); f32 f[4]; } Vector;
typedef struct {
    Vector direction;
    u8 *owner;
    s32 flags;
    u8 type, count;
    u16 classId;
    f32 amount;
    s32 mode;
    f32 extra;
} Query;
typedef struct {
    Vector points[33];
    union { Query query; struct { Vector point, direction; } particle; } work;
} Frame;
extern f32 FastCos(f32);
extern f32 FastSin(f32);
extern void matrix_mul_vec3(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void make_hit_descriptor(void *, void *, s32, void *, f32);
extern s32 CollLine(void *, void *, s32, void *, void *);
extern u32 FastTweenColor(u32, u32, f32);
extern void DrawTwoLayerPolylineRibbon(void *, s32, s32, s32, u32, u32, f32, f32, f32);
extern s32 level_is_resident_flag_clear(void);
extern s32 math_random_int_range(s32, s32);
extern f32 math_random_signed_float_range(f32, f32);
extern s32 FloatToInt(f32);
extern f32 math_random_float_range(f32, f32);
extern f32 ApproachValue(f32 *, f32, f32);
extern s32 math_random_int_below(s32);
extern void lerp_vector(void *, void *, void *, f32);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, f32);
extern void *part_spawn_cloud(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern u8 g_default_hit_direction[] MACRO_ADDR;
extern s32 g_ring_particle_density __attribute__((sda));
extern u32 g_trail_particle_color __attribute__((sda));
extern s32 g_trail_size_range[] __attribute__((sda));
extern f32 g_trail_growth_rate __attribute__((sda));
extern f32 g_trail_life_range __attribute__((sda));
extern f32 D_L07_001B0E78_4[] MACRO_ADDR;
extern u32 g_ring_color_a __attribute__((sda));
extern u32 g_ring_color_b;
extern s32 g_ring_ribbon_layer_a __attribute__((sda));
extern s32 g_ring_ribbon_layer_b;
extern f32 g_ring_edge_param_a __attribute__((sda));
extern f32 g_ring_edge_param_b;

/* Sample a closed ring, perform its collision passes, then emit its particles. */
/* Draws a ring-shaped wave around the object, hurts whatever it touches and throws sparks off the ring. */
void UpdateCollisionRing(Moby *object)
{
    Frame frame;
    UpdateCollisionRingVars *state = object->pvars;
    u8 *position = object->position;
    s32 i, j, k, segment, next, size, count;
    u32 color0, color1, color;
    f32 angle, life, step;

    for (i = 0; i < 32; i++) {
        angle = (f32)(i * 2) * 0.09817477f - 3.1415927f;
        frame.points[i].f[0] = FastCos(angle) * state->unk_24;
        frame.points[i].f[1] = FastSin(angle) * state->unk_24;
        frame.points[i].f[2] = 0.0f;
        if (state->unk_20 != 0)
            matrix_mul_vec3(&frame.points[i], &frame.points[i], ((u8 *)state->unk_20) + 0xC0);
        FastVecAdd(&frame.points[i], &frame.points[i], object->position);
        frame.points[i].f[3] = g_ring_edge_param_a;
    }
    qcopy(&frame.points[32], &frame.points[0]);
    for (j = 0; j < 32; j++) {
        make_hit_descriptor(&frame.work.query, object, 1, g_default_hit_direction, state->unk_34);
        frame.work.query.type = 0;
        frame.work.query.count = 1;
        frame.work.query.classId = (u16)object->oclass;
        CollLine(&frame.points[j], &frame.points[j + 1], 9, object, &frame.work.query);
    }
    color0 = FastTweenColor(g_ring_color_a & 0xFFFFFF, g_ring_color_a, state->unk_28);
    color1 = FastTweenColor(g_ring_color_b & 0xFFFFFF, g_ring_color_b, state->unk_28);
    DrawTwoLayerPolylineRibbon(frame.points, g_ring_ribbon_layer_a, g_ring_ribbon_layer_b, 33,
                     color0, color1, g_ring_edge_param_a, g_ring_edge_param_b, state->unk_2C);
    if (!level_is_resident_flag_clear())
        return;
    for (k = 0; (f32)k < (f32)g_ring_particle_density * state->unk_24; k++) {
        size = math_random_int_range(g_trail_size_range[0], g_trail_size_range[1]);
        count = FloatToInt(math_random_signed_float_range(1.0f, 2.0f));
        life = math_random_float_range(g_trail_life_range, D_L07_001B0E78_4[1]) * 210000.0f;
        step = g_trail_growth_rate * (1.0f / 60.0f);
        ApproachValue(&step, 0.0f, math_random_float_range(0.0f, 2.0f) * (1.0f / 60.0f));
        segment = math_random_int_below(32);
        next = (segment + 1) % 32;
        lerp_vector(&frame.work.particle.point, &frame.points[segment],
                     &frame.points[next], math_random_float_range(0.0f, 1.0f));
        FastVecSub(&frame.work.particle.direction, &frame.work.particle.point, position);
        frame.work.particle.direction.f[2] = 0.0f;
        vec_scale_to_length(&frame.work.particle.direction, &frame.work.particle.direction, step);
        frame.work.particle.point.f[3] = 2.0f;
        color = g_trail_particle_color;
        FastTweenColor(color & 0xFFFFFF, color, state->unk_28);
        part_spawn_cloud(&frame.work.particle.point, &frame.work.particle.direction,
                     size, (s32)color >> 24, color & 0xFFFFFF,
                     count, life, 500.0f, 1.0f, 0.0f, 1.0f);
    }
}
