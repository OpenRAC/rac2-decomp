#include "common.h"
#include "structs/camera.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/render.h"
#include "structs/world_quad.h"

/* The private data of the object, as far as this file uses it. */
typedef struct RacerDraw2Vars {
    /* 0x00 */ u8 pad_00[0x32];
    /* 0x32 */ s16 point_count;
    /* 0x34 */ u8 pad_34[0x4];
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 unk_3C;
} RacerDraw2Vars;

extern Vec4 g_zero_vector_alt __attribute__((sda));
extern CameraSystem g_camera_l04;
extern void part_compute_ribbon_point_offset(void *, void *, void *);

/* Draws the trail behind the object: up to 30 points, each the previous one less the drifting
   offset at +0x00 of the state, and two strips of quads on both sides of them, widening from 0
   at the head to the width at +0x3C, fading out to the tail.

   The spelling of each access picks retail's addresses: `p + i` keeps the frame offset out of
   the index sum, `&p[i + 1]` folds it into the base, and one `side` array (left edge, then right
   edge) shares its base, so the right-edge store joins the points' induction variable. */
void racer_draw_trail(Moby *obj)
{
    WorldQuad pkt;
    float cam[12];
    Vec4 head;
    Vec4 pts[30];
    Vec4 side[60];   /* [0, 30): left edge, [30, 60): right edge */
    Vec4 off;
    Vec4 eye;
    Vec4 normal;
    Vec4 tangent;
    Vec4 d;
    RacerDraw2Vars *vars = obj->pvars;
    int point_count;
    int i;
    int j;
    int k;
    float t;
    u32 line_color;

    if (vars->point_count < 3)
        return;
    set_identity_matrix(cam);
    head.q = g_zero_vector_alt.q;
    point_count = vars->point_count;
    if (point_count > 30)
        point_count = 30;
    pts[0].q = *(VecQuad *)obj->position;
    off.q = *(VecQuad *)vars;
    for (j = 1; j < point_count; j++) {
        (pts + j)->q = (VecQuad)pts[j - 1].q;
        off.f[2] += vars->unk_38;
        part_compute_ribbon_point_offset(&eye, &pts[j], &off);
    }
    for (i = 0; i < point_count - 1; i++) {
        Vec4 *left_point = &side[i];

        t = IntToFloat(point_count - i) / IntToFloat(point_count);
        if (t > 1.0f)
            t = 1.0f;
        t *= vars->unk_3C;
        if (i == 0)
            t = 0.0f;
        FastVecSub(&d, &pts[i + 1], &pts[i]);
        tangent.q = (VecQuad)d.q;
        FastVecSub(&d, g_camera_l04.pos, &pts[i]);
        eye.q = (VecQuad)d.q;
        FastVecCross(&normal, &eye, &tangent);
        vec_scale_to_length(left_point, &normal, t);
        FastVecSub(&d, &pts[i], left_point);
        side[i + 30].q = (VecQuad)d.q;
        add_vectors(&d, left_point, &pts[i]);
    }
    pkt.tex0 = GetEffectTextureDescriptor(0x16);
    pkt.tex1 = GS_TEX1_SMOOTH;
    pkt.alpha = GS_BLEND_ADD | GS_BLEND_FIXED(128);
    pkt.clamp = GS_CLAMP_REPEAT;
    pkt.uv[0][0] = 0.5f;
    pkt.uv[1][0] = 0.7f;
    pkt.uv[2][0] = 0.5f;
    pkt.uv[3][0] = 0.7f;
    for (k = 0; k < point_count - 2; k++) {
        pkt.uv[0][1] = IntToFloat(k) / IntToFloat(point_count);
        pkt.uv[1][1] = IntToFloat(k) / IntToFloat(point_count);
        pkt.uv[2][1] = IntToFloat(k + 1) / IntToFloat(point_count);
        pkt.uv[3][1] = IntToFloat(k + 1) / IntToFloat(point_count);
        line_color = ((point_count - k) * 0x60 / point_count) << 24 | 0x30FF;
        pkt.colors[3] = 0x8080;
        pkt.colors[1] = 0x8080;
        pkt.colors[2] = line_color;
        pkt.colors[0] = line_color;
        *(VecQuad *)pkt.corners[0] = (VecQuad)(pts + k)->q;
        *(VecQuad *)pkt.corners[1] = (VecQuad)(side + k)->q;
        *(VecQuad *)pkt.corners[2] = (VecQuad)(&pts[k + 1])->q;
        *(VecQuad *)pkt.corners[3] = (VecQuad)(&side[k + 1])->q;
        draw_world_quad(&pkt, cam, 0);
        *(VecQuad *)pkt.corners[0] = (VecQuad)(pts + k)->q;
        *(VecQuad *)pkt.corners[1] = (VecQuad)(side + k + 30)->q;
        *(VecQuad *)pkt.corners[2] = (VecQuad)(&pts[k + 1])->q;
        *(VecQuad *)pkt.corners[3] = (VecQuad)(&side[k + 31])->q;
        draw_world_quad(&pkt, cam, 0);
    }
}
