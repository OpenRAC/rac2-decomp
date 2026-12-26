#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct AranosGfxDrawVars {
    /* 0x00 */ u8 pad_00[0x200];
    /* 0x200 */ f32 unk_200;
} AranosGfxDrawVars;

typedef unsigned int VecBits __attribute__((mode(TI)));
typedef union { VecBits bits; float f[4]; } LocalVec;
extern void FastVecAdd(void *,void *,void *);
extern float FastCos(float);
extern float FastSin(float);
extern float IntToFloat(int);
extern void math_build_axis_angle_quat(void *,void *,float);
extern void vec_rotate_by_quaternion(void *,void *,void *);
extern void DrawTwoLayerPolylineRibbon(void *,int,int,int,int,int,float,float,float);

/* Draws two rings of glowing points around the object that scroll slowly. */
void gfx_draw_scrolling_rings(Moby *obj) {
    struct { LocalVec initial, axis, offset; VecBits ring[32]; } frame;
    AranosGfxDrawVars *ctx=obj->pvars;
    char *point=ctx;
    float angle=0.0f, step;
    int n=8;
    int i;
    frame.initial.bits=0;
    frame.initial.f[3]=1.0f;
    frame.initial.f[2]=3.0f;
    frame.axis.f[0]=FastCos(obj->rot[2]);
    frame.axis.f[1]=FastSin(obj->rot[2]);
    frame.axis.f[2]=0.0f;
    frame.axis.f[3]=1.0f;
    step=6.283186f/(IntToFloat(9)-1.0f);
    do {
        math_build_axis_angle_quat(&frame.offset,&frame.axis,angle);
        angle+=step;
        vec_rotate_by_quaternion(point,&frame.initial,&frame.offset);
        FastVecAdd(point,point,obj->position);
        *(float *)(point+12)=0.6f;
        point+=16;
    } while(--n>=0);
    ctx->unk_200+=-0.1f;
    if(ctx->unk_200<=-7.0f) ctx->unk_200+=7.0f;
    DrawTwoLayerPolylineRibbon(ctx,0x2B,0x2B,9,0x10400000,0x10400000,0.3f,0.6f,ctx->unk_200);
    i=0;
    point=(char *)frame.ring;
    frame.offset.f[0]=FastCos(obj->rot[2]+3.141593f)*0.65f;
    frame.offset.f[1]=FastSin(obj->rot[2]+3.141593f)*0.65f;
    frame.offset.f[2]=0;
    { char *input=ctx;
    for(;i<9;i++) {
        qcopy(&frame.ring[i],input);
        FastVecAdd(point,&frame.offset,point);
        ((float *)point)[3]=1.0f;
        point+=16; input+=16;
    }
    }
    DrawTwoLayerPolylineRibbon(frame.ring,0x2B,0x2B,9,0x2200000,0x2200000,0.3f,0.6f,ctx->unk_200);
}
