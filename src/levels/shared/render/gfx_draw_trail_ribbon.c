#include "common.h"
#include "structs/camera.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/render.h"
#include "vector_math.h"
#include "structs/gs_packet.h"
#include "structs/world_quad.h"

extern CameraSystem g_camera_l00;
extern int g_trail_ribbon_shade;
extern void curve_compute_next_neighbour_point_any(void *,int), effect_init_transform_record_any(void *);
/* Draws a glowing trail as two ribbons through a list of points. The second one is wider and fainter. */
void gfx_draw_trail_ribbon_l00(Moby *object,int alpha,Vec4 *points,int count)
{
    /* As in the resident trail renderer, retail never initializes wide.color[1].
       The assembly consumer transfers that packet word unchanged. The caller
       does not read it as narrow C value or claim narrow fully initialized packet. */
    WorldQuad narrow,wide;
    Vec4 frame[4], inner,outer;
    unsigned color;
    Vec4 *previous;
    int i;
    float u_start,u_end;
    if(*(int *)(object->pvars+4)==0) color=0x800000ff;
    else { int shade=g_trail_ribbon_shade*10; color=((unsigned)alpha<<24)|((unsigned)shade<<16)|(unsigned)(255-shade); }
    narrow.tex0=GetEffectTextureDescriptor(43);
    narrow.tex1=GS_TEX1_SMOOTH;
    narrow.alpha=((unsigned long long)alpha<<32)|0x68;
    previous=points+1;
    narrow.colors[0]=narrow.colors[1]=0x7fffffff;
    narrow.clamp=0;
    wide.tex0=GetEffectTextureDescriptor(43);
    wide.tex1=GS_TEX1_SMOOTH;
    wide.clamp=0;
    wide.alpha=((unsigned long long)(alpha/3)<<32)|0x68;
    inner.q=0; outer.q=0;
    inner.f[2]=.04f; outer.f[2]=.16f;
    narrow.colors[1]=color; wide.colors[0]=color;
    inner.f[3]=1; outer.f[3]=1;
    curve_compute_next_neighbour_point_any(points,count);
    effect_init_transform_record_any(&narrow);
    effect_init_transform_record_any(&wide);
    narrow.uv[0][0]=0; narrow.uv[0][1]=0; narrow.uv[1][0]=0;
    narrow.uv[1][1]=1; narrow.uv[2][0]=1; narrow.uv[2][1]=0;
    narrow.uv[3][0]=1; narrow.uv[3][1]=1;
    wide.uv[0][0]=0; wide.uv[0][1]=0; wide.uv[1][0]=0;
    wide.uv[1][1]=1; wide.uv[2][0]=.33f; wide.uv[2][1]=0;
    wide.uv[3][0]=.33f;wide.uv[3][1]=1;
    FastVecSub(frame,previous,points);
    vec_scale_to_length(frame,frame,1);
    FastVecSub(&frame[1],(char *)g_camera_l00.pos,points);
    FastVecCross(&frame[2],&frame[1],frame);
    vec_scale_to_length(&frame[2],&frame[2],1);
    FastVecCross(&frame[1],frame,&frame[2]);
    qcopy(&frame[3],points);
    qcopy(narrow.corners[0],&inner);
    FastVecScale(narrow.corners[1],narrow.corners[0],-1);
    transform_vector(narrow.corners[0],narrow.corners[0],frame);
    transform_vector(narrow.corners[1],narrow.corners[1],frame);
    qcopy(wide.corners[0],&outer);
    FastVecScale(wide.corners[1],wide.corners[0],-1);
    transform_vector(wide.corners[0],wide.corners[0],frame);
    transform_vector(wide.corners[1],wide.corners[1],frame);
    for(i=1;i<count-1;i++) {
        qcopy(narrow.corners[2],&inner);
        FastVecScale(narrow.corners[3],narrow.corners[2],-1);
        qcopy(wide.corners[2],&outer);
        FastVecScale(wide.corners[3],wide.corners[2],-1);
        FastVecSub(frame,&points[i+1],&points[i]);
        vec_scale_to_length(frame,frame,1);
        FastVecSub(&frame[1],(char *)g_camera_l00.pos,&points[i]);
        FastVecCross(&frame[2],&frame[1],frame);
        vec_scale_to_length(&frame[2],&frame[2],1);
        FastVecCross(&frame[1],frame,&frame[2]);
        qcopy(&frame[3],&points[i]);
        transform_vector(narrow.corners[2],narrow.corners[2],frame);
        transform_vector(narrow.corners[3],narrow.corners[3],frame);
        transform_vector(wide.corners[2],wide.corners[2],frame);
        transform_vector(wide.corners[3],wide.corners[3],frame);
        narrow.colors[2]=narrow.colors[3]=0x7f7f7f7f;
        wide.colors[2]=wide.colors[3]=color;
        draw_world_quad(&narrow,0,0);draw_world_quad(&wide,0,0);
        u_start=IntToFloat(i)*.33f;u_end=u_start+.33f;
        if(u_start>=1){u_start-=1;u_end-=1;}
        wide.uv[1][0]=wide.uv[0][0]=u_start;
        wide.uv[3][0]=wide.uv[2][0]=u_end;
        qcopy(narrow.corners[0],narrow.corners[2]);qcopy(narrow.corners[1],narrow.corners[3]);
        qcopy(wide.corners[0],wide.corners[2]);qcopy(wide.corners[1],wide.corners[3]);
    }
}
