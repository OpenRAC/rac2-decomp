#include "common.h"

typedef int TrailQuad __attribute__((mode(TI)));
typedef struct { float x,y,z,w; } TrailVector;
typedef struct {
    TrailVector vertices[4];
    unsigned int color[4];
    union { float f[4][2]; unsigned int bits[4][2]; } uv;
    unsigned long long tag[4];
} TrailPacket;
extern unsigned long long GetEffectTextureDescriptor(int);
extern void gfx_extrapolate_curve_end(void *, int);
extern void gfx_init_draw_packet_defaults(void *);
extern void FastVecSub(void *,void *,void *);
extern void FastVecCross(void *,void *,void *);
extern void vec_scale_to_length(void *,void *,float);
extern void FastVecScale(void *,void *,float);
extern void transform_vector(void *,void *,void *);
extern void draw_world_quad(void *,int,int);
extern float IntToFloat(int);
extern TrailVector g_camera_eye_state;
/* Draws a lightning ribbon along the given points, facing the camera, as a thin bright band over a wider dim one. */
void gfx_draw_lightning_ribbon(int unused, int color, TrailVector *points, int count)
{
    /* Retail leaves b.color[1] untouched. The assembly renderer transfers the
       packet representation, including that indeterminate word; do not invent
       a color store here. This caller never evaluates that word as a C value. */
    TrailPacket thin_band,wide_band;
    TrailVector basis[4];
    union { TrailQuad q; TrailVector v; } thin_edge, wide_edge;
    int green;
    TrailVector *second_point = points + 1;
    int i;
    thin_band.tag[1]=GetEffectTextureDescriptor(43);
    thin_band.tag[3]=((unsigned long long)(unsigned int)color << 32)|0x68;
    green=-2147418368;
    thin_band.tag[2]=0xFF9000000260ULL;
    thin_band.color[0]=thin_band.color[1]=0x7FFFFFFF;
    thin_band.tag[0]=0;
    wide_band.tag[1]=GetEffectTextureDescriptor(43);
    wide_band.tag[2]=0xFF9000000260ULL;
    wide_band.tag[0]=0;
    wide_band.tag[3]=((unsigned long long)(unsigned int)(color/3)<<32)|0x68;
    thin_edge.q=0;
    wide_edge.q=0;
    thin_band.color[1]=green; wide_band.color[0]=green;
    thin_edge.v.z=0.05f; wide_edge.v.z=0.2f; thin_edge.v.w=1; wide_edge.v.w=1;
    gfx_extrapolate_curve_end(points,count);
    gfx_init_draw_packet_defaults(&thin_band);
    gfx_init_draw_packet_defaults(&wide_band);
    thin_band.uv.bits[0][0]=0; thin_band.uv.bits[0][1]=0; thin_band.uv.bits[1][0]=0; thin_band.uv.f[1][1]=1;
    thin_band.uv.f[2][0]=1; thin_band.uv.bits[2][1]=0; thin_band.uv.f[3][0]=1; thin_band.uv.f[3][1]=1;
    wide_band.uv.bits[0][0]=0; wide_band.uv.bits[0][1]=0; wide_band.uv.bits[1][0]=0; wide_band.uv.f[1][1]=1;
    wide_band.uv.f[2][0]=0.33f; wide_band.uv.bits[2][1]=0; wide_band.uv.f[3][0]=0.33f; wide_band.uv.f[3][1]=1;
    FastVecSub(&basis[0],second_point,points);
    vec_scale_to_length(&basis[0],&basis[0],1);
    FastVecSub(&basis[1],&g_camera_eye_state,points);
    FastVecCross(&basis[2],&basis[1],&basis[0]);
    vec_scale_to_length(&basis[2],&basis[2],1);
    FastVecCross(&basis[1],&basis[0],&basis[2]);
    qcopy(&basis[3],points);
    qcopy(&thin_band.vertices[0],&thin_edge);
    FastVecScale(&thin_band.vertices[1],&thin_band.vertices[0],-1);
    transform_vector(&thin_band.vertices[0],&thin_band.vertices[0],&basis[0]);
    transform_vector(&thin_band.vertices[1],&thin_band.vertices[1],&basis[0]);
    qcopy(&wide_band.vertices[0],&wide_edge);
    FastVecScale(&wide_band.vertices[1],&wide_band.vertices[0],-1);
    transform_vector(&wide_band.vertices[0],&wide_band.vertices[0],&basis[0]);
    transform_vector(&wide_band.vertices[1],&wide_band.vertices[1],&basis[0]);
    /* Each step builds the next edge pair across the path, draws the quad from the previous
       pair, then carries the new pair over. */
    for(i=1;i<count-1;i++) {
        float u_start,u_end;
        qcopy(&thin_band.vertices[2],&thin_edge);
        FastVecScale(&thin_band.vertices[3],&thin_band.vertices[2],-1);
        qcopy(&wide_band.vertices[2],&wide_edge);
        FastVecScale(&wide_band.vertices[3],&wide_band.vertices[2],-1);
        FastVecSub(&basis[0],&points[i+1],&points[i]);
        vec_scale_to_length(&basis[0],&basis[0],1);
        FastVecSub(&basis[1],&g_camera_eye_state,points+i);
        FastVecCross(&basis[2],&basis[1],&basis[0]);
        vec_scale_to_length(&basis[2],&basis[2],1);
        FastVecCross(&basis[1],&basis[0],&basis[2]);
        qcopy(&basis[3],points+i);
        transform_vector(&thin_band.vertices[2],&thin_band.vertices[2],&basis[0]);
        transform_vector(&thin_band.vertices[3],&thin_band.vertices[3],&basis[0]);
        transform_vector(&wide_band.vertices[2],&wide_band.vertices[2],&basis[0]);
        transform_vector(&wide_band.vertices[3],&wide_band.vertices[3],&basis[0]);
        thin_band.color[2]=thin_band.color[3]=0x7F7F7F7F;
        wide_band.color[2]=wide_band.color[3]=green;
        draw_world_quad(&thin_band,0,0);
        draw_world_quad(&wide_band,0,0);
        u_start=IntToFloat(i)*0.33f;
        u_end=u_start+0.33f;
        if(u_start>=1) {u_start-=1;u_end-=1;}
        wide_band.uv.f[0][0]=u_start;wide_band.uv.f[2][0]=u_end;wide_band.uv.f[1][0]=u_start;wide_band.uv.f[3][0]=u_end;
        qcopy(&thin_band.vertices[0],&thin_band.vertices[2]);
        qcopy(&thin_band.vertices[1],&thin_band.vertices[3]);
        qcopy(&wide_band.vertices[0],&wide_band.vertices[2]);
        qcopy(&wide_band.vertices[1],&wide_band.vertices[3]);
    }
}
