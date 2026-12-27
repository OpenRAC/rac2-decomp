#include "names.h"
/* gfx_draw_ribbon_along_points: Yeedil's own copy of gfx_draw_ribbon_strip (same C); needs -frac2-sticky-volatile-refs, see docs/build/compiler-notes.md. */
#include "common.h"
#include "structs/camera.h"
#include "structs/gs_packet.h"
#include "vector_math.h"
#include "game/render.h"
#include "structs/vector.h"
#include "structs/world_quad.h"

extern CameraSystem g_camera_l20;

/* Draws a ribbon along a loop of points, with a second narrower bevel strip drawn on the inside edge. */
void gfx_draw_ribbon_along_points(Vec4 *points,int count,int texture1,int texture2,
    unsigned int colorEnd1,unsigned int colorStart1,unsigned int colorEnd2,unsigned int colorStart2,
    int first,int last,int segments,float width1,float width2,float inset)
{
    WorldQuad strip, bevel;
    Vec4 cross, scaledCross, radial, tangent, left, right, nextRadial, previousRadial, scaledRadial, equalRadial1, equalRadial2, offset;
    float step, fraction, previousLength, nextLength;
    int current, previous, next;
    gfx_init_quad_packet_state(&strip,texture1,1,128);
    strip.colors[0]=strip.colors[1]=strip.colors[2]=strip.colors[3]=colorStart1;
    strip.uv[0][0]=0; strip.uv[0][1]=0; strip.uv[1][0]=0; strip.uv[1][1]=1;
    strip.uv[2][0]=1; strip.uv[2][1]=0; strip.uv[3][0]=1; strip.uv[3][1]=1;
    gfx_init_quad_packet_state(&bevel,texture2,1,128);
    bevel.colors[0]=bevel.colors[1]=bevel.colors[2]=bevel.colors[3]=colorStart2;
    bevel.uv[0][0]=0; bevel.uv[0][1]=0; bevel.uv[1][0]=0; bevel.uv[1][1]=1;
    bevel.uv[2][0]=1; bevel.uv[2][1]=0; bevel.uv[3][0]=1; bevel.uv[3][1]=1;
    next=(first+1)%count;
    FastVecSub(&radial,&points[first],(Vec4 *)g_camera_l20.pos);
    FastVecSub(&tangent,&points[next],&points[first]);
    FastVecCross(&cross,&tangent,&radial);
    vec_scale_to_length(&cross,&cross,width1);
    FastVecAdd(strip.corners[0],&points[first],&cross);
    FastVecSub(strip.corners[1],&points[first],&cross);
    step=1.0f/IntToFloat(segments-1);
    fraction=step;
    current=next;
    previous=first;
    while (current!=last) {
        FastVecSub(&radial,&points[current],(Vec4 *)g_camera_l20.pos);
        FastVecSub(&tangent,&points[current],&points[previous]);
        FastVecCross(&cross,&tangent,&radial);
        vec_scale_to_length(&cross,&cross,width1);
        FastVecAdd(strip.corners[2],&points[current],&cross);
        FastVecSub(strip.corners[3],&points[current],&cross);
        strip.colors[2]=strip.colors[3]=FastTweenColor(colorStart1,colorEnd1,fraction);
        draw_world_quad(&strip,0,0);
        qcopy(strip.corners[0],strip.corners[2]);
        qcopy(strip.corners[1],strip.corners[3]);
        strip.colors[0]=strip.colors[1]=strip.colors[2];
        fraction+=step;
        previous=current;
        current=(previous+1)%count;
    }
    FastVecSub(&previousRadial,&points[first],(Vec4 *)g_camera_l20.pos);
    previousLength=FastVecLength(&previousRadial);
    fraction=step;
    current=next;
    while (current!=last) {
        FastVecSub(&nextRadial,&points[current],(Vec4 *)g_camera_l20.pos);
        nextLength=FastVecLength(&nextRadial);
        if (previousLength<nextLength) {
            if (previousLength==0.0f) qcopy(&equalRadial1,&nextRadial);
            else FastVecScale(&equalRadial1,&previousRadial,nextLength/previousLength);
            FastVecAdd(&left,(Vec4 *)g_camera_l20.pos,&nextRadial);
            FastVecAdd(&right,(Vec4 *)g_camera_l20.pos,&equalRadial1);
        } else {
            if (nextLength==0.0f) qcopy(&equalRadial2,&previousRadial);
            else FastVecScale(&equalRadial2,&nextRadial,previousLength/nextLength);
            FastVecAdd(&left,(Vec4 *)g_camera_l20.pos,&equalRadial2);
            FastVecAdd(&right,(Vec4 *)g_camera_l20.pos,&previousRadial);
        }
        FastVecSub(&tangent,&right,&left);
        FastVecScale(&offset,&tangent,inset);
        FastVecSub(&left,&left,&offset);
        FastVecAdd(&right,&right,&offset);
        FastVecSub(&scaledRadial,(Vec4 *)g_camera_l20.pos,&left);
        FastVecCross(&cross,&scaledRadial,&tangent);
        vec_scale_to_length(&scaledCross,&cross,width2);
        FastVecAdd(bevel.corners[0],&left,&scaledCross);
        FastVecSub(bevel.corners[1],&left,&scaledCross);
        FastVecAdd(bevel.corners[2],&right,&scaledCross);
        FastVecSub(bevel.corners[3],&right,&scaledCross);
        bevel.colors[2]=bevel.colors[3]=FastTweenColor(colorStart2,colorEnd2,fraction);
        draw_world_quad(&bevel,0,0);
        qcopy(&previousRadial,&nextRadial);
        bevel.colors[0]=bevel.colors[1]=bevel.colors[2];
        current=(current+1)%count;
        fraction+=step;
        previousLength=nextLength;
    }
    VU1_addGSregister(GS_REG_TEST, GS_TEST_ALPHA(96) | GS_FAIL_COLOUR | GS_DEPTH_CLOSER);
}
