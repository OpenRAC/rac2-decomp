/* gfx_draw_ribbon_strip: needs -frac2-sticky-volatile-refs (keeps the f20=f21 move after the final copy); see docs/build/compiler-notes.md. */
#include "common.h"
#include "structs/gs_packet.h"
#include "vector_math.h"
#include "game/render.h"
#include "structs/world_quad.h"

/* Own unit: -fmove-all-movables lets loop.c hoist the second strip loop's
 * copy-destination address in its first pass (the default threshold leaves it
 * to the rerun pass), which gives retail's preheader order and allocation. */

typedef struct { float f[4]; } Vector __attribute__((aligned(16)));
extern Vector g_ribbon_strip_view_position;

/* Draws a flat ribbon along a list of points, plus a second narrower strip on top of it. */
void gfx_draw_ribbon_strip(Vector *points,int count,int texture1,int texture2,
    unsigned int colorEnd1,unsigned int colorStart1,unsigned int colorEnd2,unsigned int colorStart2,
    int first,int last,int segments,float width1,float width2,float inset)
{
    WorldQuad strip, bevel;
    Vector cross, scaledCross, radial, tangent, left, right, nextRadial, previousRadial, scaledRadial, equalRadial1, equalRadial2, offset;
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
    FastVecSub(&radial,&points[first],&g_ribbon_strip_view_position);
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
        FastVecSub(&radial,&points[current],&g_ribbon_strip_view_position);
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
    FastVecSub(&previousRadial,&points[first],&g_ribbon_strip_view_position);
    previousLength=FastVecLength(&previousRadial);
    fraction=step;
    current=next;
    while (current!=last) {
        FastVecSub(&nextRadial,&points[current],&g_ribbon_strip_view_position);
        nextLength=FastVecLength(&nextRadial);
        if (previousLength<nextLength) {
            if (previousLength==0.0f) qcopy(&equalRadial1,&nextRadial);
            else FastVecScale(&equalRadial1,&previousRadial,nextLength/previousLength);
            FastVecAdd(&left,&g_ribbon_strip_view_position,&nextRadial);
            FastVecAdd(&right,&g_ribbon_strip_view_position,&equalRadial1);
        } else {
            if (nextLength==0.0f) qcopy(&equalRadial2,&previousRadial);
            else FastVecScale(&equalRadial2,&nextRadial,previousLength/nextLength);
            FastVecAdd(&left,&g_ribbon_strip_view_position,&equalRadial2);
            FastVecAdd(&right,&g_ribbon_strip_view_position,&previousRadial);
        }
        FastVecSub(&tangent,&right,&left);
        FastVecScale(&offset,&tangent,inset);
        FastVecSub(&left,&left,&offset);
        FastVecAdd(&right,&right,&offset);
        FastVecSub(&scaledRadial,&g_ribbon_strip_view_position,&left);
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
