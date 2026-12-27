#include "common.h"
#include "structs/camera.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/render.h"
#include "structs/gs_packet.h"
#include "structs/world_quad.h"

extern void gfx_extrapolate_curve_end(void *, int);
extern void gfx_init_draw_packet_defaults(void *);
extern CameraSystem g_camera;
/* Draws a lightning ribbon along the given points, facing the camera, as a thin bright band over a wider dim one. */
void gfx_draw_lightning_ribbon(int unused, int color, Vec4f *points, int count)
{
    /* Retail leaves b.color[1] untouched. The assembly renderer transfers the
       packet representation, including that indeterminate word; do not invent
       a color store here. This caller never evaluates that word as a C value. */
    WorldQuad thin_band,wide_band;
    Vec4f basis[4];
    union { VecQuad q; Vec4f v; } thin_edge, wide_edge;
    int green;
    Vec4f *second_point = points + 1;
    int i;
    thin_band.tex0=GetEffectTextureDescriptor(43);
    thin_band.alpha=((unsigned long long)(unsigned int)color << 32)|0x68;
    green=-2147418368;
    thin_band.tex1=GS_TEX1_SMOOTH;
    thin_band.colors[0]=thin_band.colors[1]=0x7FFFFFFF;
    thin_band.clamp=0;
    wide_band.tex0=GetEffectTextureDescriptor(43);
    wide_band.tex1=GS_TEX1_SMOOTH;
    wide_band.clamp=0;
    wide_band.alpha=((unsigned long long)(unsigned int)(color/3)<<32)|0x68;
    thin_edge.q=0;
    wide_edge.q=0;
    thin_band.colors[1]=green; wide_band.colors[0]=green;
    thin_edge.v.z=0.05f; wide_edge.v.z=0.2f; thin_edge.v.w=1; wide_edge.v.w=1;
    gfx_extrapolate_curve_end(points,count);
    gfx_init_draw_packet_defaults(&thin_band);
    gfx_init_draw_packet_defaults(&wide_band);
    thin_band.uv[0][0]=0; thin_band.uv[0][1]=0; thin_band.uv[1][0]=0; thin_band.uv[1][1]=1;
    thin_band.uv[2][0]=1; thin_band.uv[2][1]=0; thin_band.uv[3][0]=1; thin_band.uv[3][1]=1;
    wide_band.uv[0][0]=0; wide_band.uv[0][1]=0; wide_band.uv[1][0]=0; wide_band.uv[1][1]=1;
    wide_band.uv[2][0]=0.33f; wide_band.uv[2][1]=0; wide_band.uv[3][0]=0.33f; wide_band.uv[3][1]=1;
    FastVecSub(basis,second_point,points);
    vec_scale_to_length(basis,basis,1);
    FastVecSub(&basis[1],(Vec4f *)g_camera.pos,points);
    FastVecCross(&basis[2],&basis[1],basis);
    vec_scale_to_length(&basis[2],&basis[2],1);
    FastVecCross(&basis[1],basis,&basis[2]);
    qcopy(&basis[3],points);
    qcopy(thin_band.corners[0],&thin_edge);
    FastVecScale(thin_band.corners[1],thin_band.corners[0],-1);
    transform_vector(thin_band.corners[0],thin_band.corners[0],basis);
    transform_vector(thin_band.corners[1],thin_band.corners[1],basis);
    qcopy(wide_band.corners[0],&wide_edge);
    FastVecScale(wide_band.corners[1],wide_band.corners[0],-1);
    transform_vector(wide_band.corners[0],wide_band.corners[0],basis);
    transform_vector(wide_band.corners[1],wide_band.corners[1],basis);
    /* Each step builds the next edge pair across the path, draws the quad from the previous
       pair, then carries the new pair over. */
    for(i=1;i<count-1;i++) {
        float u_start,u_end;
        qcopy(thin_band.corners[2],&thin_edge);
        FastVecScale(thin_band.corners[3],thin_band.corners[2],-1);
        qcopy(wide_band.corners[2],&wide_edge);
        FastVecScale(wide_band.corners[3],wide_band.corners[2],-1);
        FastVecSub(basis,&points[i+1],&points[i]);
        vec_scale_to_length(basis,basis,1);
        FastVecSub(&basis[1],(Vec4f *)g_camera.pos,points+i);
        FastVecCross(&basis[2],&basis[1],basis);
        vec_scale_to_length(&basis[2],&basis[2],1);
        FastVecCross(&basis[1],basis,&basis[2]);
        qcopy(&basis[3],points+i);
        transform_vector(thin_band.corners[2],thin_band.corners[2],basis);
        transform_vector(thin_band.corners[3],thin_band.corners[3],basis);
        transform_vector(wide_band.corners[2],wide_band.corners[2],basis);
        transform_vector(wide_band.corners[3],wide_band.corners[3],basis);
        thin_band.colors[2]=thin_band.colors[3]=0x7F7F7F7F;
        wide_band.colors[2]=wide_band.colors[3]=green;
        draw_world_quad(&thin_band,0,0);
        draw_world_quad(&wide_band,0,0);
        u_start=IntToFloat(i)*0.33f;
        u_end=u_start+0.33f;
        if(u_start>=1) {u_start-=1;u_end-=1;}
        wide_band.uv[0][0]=u_start;wide_band.uv[2][0]=u_end;wide_band.uv[1][0]=u_start;wide_band.uv[3][0]=u_end;
        qcopy(thin_band.corners[0],thin_band.corners[2]);
        qcopy(thin_band.corners[1],thin_band.corners[3]);
        qcopy(wide_band.corners[0],wide_band.corners[2]);
        qcopy(wide_band.corners[1],wide_band.corners[3]);
    }
}
