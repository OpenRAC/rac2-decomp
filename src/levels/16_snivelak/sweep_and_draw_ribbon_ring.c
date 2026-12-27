#include "common.h"
#include "structs/hit_info.h"
#include "units.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/collision.h"
#include "game/moby.h"
#include "globals/particle_template.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SweepAndDrawRibbonRingVars {
    /* 0x00 */ u8 pad_00[0x28];
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
} SweepAndDrawRibbonRingVars;

typedef union { VecQuad q; struct { f32 x, y, z, w; } v; } RingPoint;
extern f32 g_ribbon_inner_uv_start __attribute__((sda));
extern u32 g_ribbon_inner_color_l16 __attribute__((sda));
extern s32 g_ribbon_param_a_l16 __attribute__((sda));
extern u32 g_ribbon_outer_color_l16[] MACRO_ADDR;
extern s32 g_ribbon_param_b_l16[] MACRO_ADDR;
extern f32 g_ribbon_inner_uv_end[] MACRO_ADDR;
extern f32 g_ribbon_outer_uv_start[] MACRO_ADDR;
extern f32 g_ribbon_outer_uv_end[] MACRO_ADDR;
extern Vec4 g_zero_vector_l16 MACRO_ADDR;
/* Integer-bank order: request, owner, flags, vector; independent f12: distance. */

/* Constructs and clips the expanding ring, then draws its two surfaces. */
void SweepAndDrawRibbonRing(Moby *self) {
    RingPoint points[33];
    RingPoint *point;
    /* The query copies 40 bytes. Retail initializes through +0x23 here;
     * +0x24..+0x27 is transported opaquely to the queue, not assumed padding. */
    HitInfo collision;
    SweepAndDrawRibbonRingVars *st = self->pvars;
    f32 angle;
    u32 inner, outer;
    s32 i, j, k;
    for (i = 0, point = points; i < 32; i++, point++) {
        angle = (f32)(i << 1) * 0.09817477f - PI;
        point->v.x = FastCos(angle) * st->unk_2C;
        point->v.y = FastSin(angle) * st->unk_2C;
        point->v.z = 0;
        FastVecAdd(point, point, self->position);
        point->v.w = g_ribbon_inner_uv_start;
    }
    qcopy(&points[32], points);
    for (j = 0; j < 32; j++) {
        make_hit_descriptor(&collision, self, 1, &g_zero_vector_l16, st->unk_28);
        collision.kind = 0;
        collision.strength = 1;
        collision.source_class = (u16)self->oclass;
        CollLine((char *)&points[j], (char *)&points[j + 1], 9, self, &collision);
    }
    inner = FastTweenColor(g_ribbon_inner_color_l16 & 0xFFFFFF, g_ribbon_inner_color_l16, st->unk_30);
    outer = FastTweenColor(g_ribbon_outer_color_l16[0] & 0xFFFFFF, g_ribbon_outer_color_l16[0], st->unk_30);
    DrawTwoLayerPolylineRibbon(points, g_ribbon_param_a_l16, g_ribbon_param_b_l16[0], 33, inner, outer,
                      g_ribbon_inner_uv_start, g_ribbon_inner_uv_end[0], st->unk_34);
    for (k = 31; k >= 0; k--) points[k].v.w = g_ribbon_outer_uv_start[0];
    DrawTwoLayerPolylineRibbon(points, g_ribbon_param_a_l16, g_ribbon_param_b_l16[0], 33, inner, outer,
                      g_ribbon_outer_uv_start[0], g_ribbon_outer_uv_end[0], -st->unk_34);
}
