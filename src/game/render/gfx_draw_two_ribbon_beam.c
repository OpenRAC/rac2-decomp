/* gfx_draw_two_ribbon_beam in its own unit (flags in config/cflags.txt: -O2 -G0 -ffunction-sections -frac2-qcopy -frac2-qcopy-barrier). */
#include "common.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/moby.h"
#include "game/math.h"
#include "structs/camera.h"
#include "structs/world_quad.h"

typedef int EffectWord __attribute__((mode(TI)));

extern void gfx_init_effect_packet(char *);
extern void gfx_init_effect_packet_2(char *);
extern void gfx_draw_facing_glow_small(void *, float *);
extern void gfx_draw_facing_glow(void *, float *);
extern void gfx_draw_facing_glow_2(void *, float *);
#define EFFECT_COPY(destination, source) (*(EffectWord *)(destination) = *(EffectWord *)(source))

extern CameraSystem g_ribbon_beam_camera_view;

/* Construct two camera-facing ribbons with independently sized end caps. */
void gfx_draw_two_ribbon_beam(char *owner, float *start, float *end)
{
    WorldQuad narrow, wide;
    Vec4A basis[4];
    Vec4A *startPoint = (Vec4A *)start;
    Vec4A *endPoint = (Vec4A *)end;
    Vec4A thinWidth, wideWidth;
    float widthRatio = 5.5f;
    narrow.tex0 = GetEffectTextureDescriptor(14);
    narrow.tex1 = 0x0000ff9000000260UL;
    narrow.alpha = 0x0000008000000048UL;
    narrow.colors[0] = narrow.colors[1] = 0x7f7f7f7f;
    narrow.clamp = GS_CLAMP_REPEAT;
    wide.tex0 = GetEffectTextureDescriptor(14);
    wide.tex1 = 0x0000ff9000000260UL;
    wide.alpha = 0x0000008000000048UL;
    wide.clamp = GS_CLAMP_REPEAT;
    wide.colors[1] = 0x7f000080;
    wide.colors[0] = 0x7f000080;
    *(EffectWord *)&thinWidth = 0;
    *(EffectWord *)&wideWidth = 0;
    thinWidth.w=1.0f; wideWidth.w=1.0f;
    thinWidth.z=0.015f; wideWidth.z=thinWidth.z*widthRatio;
    gfx_init_effect_packet((char *)&narrow);
    gfx_init_effect_packet((char *)&wide);
    gfx_draw_facing_glow_small(owner,start);
    narrow.uv[0][0]=0; narrow.uv[0][1]=0;
    narrow.uv[1][0]=0; narrow.uv[1][1]=1.0f;
    narrow.uv[2][0]=1.0f; narrow.uv[2][1]=0;
    narrow.uv[3][0]=1.0f; narrow.uv[3][1]=1.0f;
    wide.uv[0][0]=0; wide.uv[0][1]=0;
    wide.uv[1][0]=0; wide.uv[1][1]=1.0f;
    wide.uv[2][0]=1.0f; wide.uv[2][1]=0;
    wide.uv[3][0]=1.0f; wide.uv[3][1]=1.0f;
    FastVecSub(&basis[0],endPoint,startPoint);
    vec_scale_to_length(&basis[0],&basis[0],1.0f);
    FastVecSub(&basis[1],&g_ribbon_beam_camera_view.pos,startPoint);
    FastVecCross(&basis[2],&basis[1],&basis[0]);
    vec_scale_to_length(&basis[2],&basis[2],1.0f);
    FastVecCross(&basis[1],&basis[0],&basis[2]);
    EFFECT_COPY(&basis[3],startPoint);
    EFFECT_COPY(narrow.corners[0],&thinWidth);
    EFFECT_COPY(wide.corners[0],&wideWidth);
    FastVecScale(narrow.corners[1],narrow.corners[0],-1.0f);
    FastVecScale(wide.corners[1],wide.corners[0],-1.0f);
    transform_vector(narrow.corners[0],narrow.corners[0],basis);
    transform_vector(narrow.corners[1],narrow.corners[1],basis);
    transform_vector(wide.corners[0],wide.corners[0],basis);
    transform_vector(wide.corners[1],wide.corners[1],basis);
    EFFECT_COPY(&basis[3],endPoint);
    narrow.colors[2] = narrow.colors[3] = 0x007f7f7f;
    wide.colors[2] = wide.colors[3] = 0x00000080;
    thinWidth.z *= 0.25f;
    wideWidth.z = thinWidth.z*widthRatio;
    EFFECT_COPY(narrow.corners[2],&thinWidth);
    EFFECT_COPY(wide.corners[2],&wideWidth);
    FastVecScale(narrow.corners[3],narrow.corners[2],-1.0f);
    FastVecScale(wide.corners[3],wide.corners[2],-1.0f);
    transform_vector(narrow.corners[2],narrow.corners[2],basis);
    transform_vector(narrow.corners[3],narrow.corners[3],basis);
    transform_vector(wide.corners[2],wide.corners[2],basis);
    transform_vector(wide.corners[3],wide.corners[3],basis);
    draw_world_quad(&narrow,0,0);
    draw_world_quad(&wide,0,0);
}
