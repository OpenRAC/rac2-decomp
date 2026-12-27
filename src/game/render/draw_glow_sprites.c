#include "common.h"
#include "structs/camera.h"
#include "structs/gs_packet.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "globals/view_params.h"
typedef struct { float position[4]; short life,alpha; int unused; float angle,size; } Glow;
extern Glow g_glow_table[];
extern CameraSystem g_camera;
extern char g_glow_packet_template[];
extern char g_clip_matrix[];
extern ViewParams g_view_params;
/* The packet cursor: retail rereads it after every store through it, as for an array element. */
extern int *g_dma_packet_cursor[] __attribute__((section(".sdata")));
extern void multiply_vector_components(void *,void *,void *);
/* Draws the 16 glow slots as rotated quads, clearing any slot that clips. */
void DrawGlowSprites(void) {
    float v[4],clip[4];
    int i;
    Glow *g,*table;
    float distance,radius;
    unsigned long center,color;
    long x,y;
    int dx,dy;
    int *base;
    unsigned long *packet;
    VU1_addGSregister(GS_REG_ALPHA, GS_BLEND_ADD | GS_BLEND_FIXED(128));
    for(i=0;i<16;i++) {
        table=g_glow_table;
        g=&table[i];
        if(g->life<=0) continue;
        FastVecSub(v,g,(char *)g_camera.pos);
        v[3]=1.0f;
        distance=FastVecLength(v);
        FastVecScale(v,v,1024.0f);
        transform_vector(v,v,(char *)g_camera.view_matrix[0]);
        multiply_vector_components(clip,v,g_clip_matrix);
        if(is_vector_outside_clip(clip)) { FastMemSet(g,0,32); continue; }
        FastVecScale(v,v,g_view_params.fog_mul/v[3]);
        color=(g->alpha<<24)|0x808080;
        x=FloatToInt(v[0]*16.0f)+0x8000;
        y=FloatToInt(v[1]*16.0f)+0x8000;
        center=((unsigned long)FloatToInt(v[2]*0.9997f+g_view_params.screen_bias.f[2])<<32)|((unsigned long)y<<16)|(unsigned long)x;
        if(distance>18.0f) distance=18.0f;
        else if(distance<2.0f) distance=2.0f;
        radius=g->size*0.015625f*IntToFloat(g->alpha+16);
        radius=radius*16.0f*(24.0f-distance);
        dx=FloatToInt(radius*FastSin(g->angle));
        dy=FloatToInt(radius*FastCos(g->angle));
        g_dma_packet_cursor[0][0]=DMA_CNT(9); g_dma_packet_cursor[0][1]=0; g_dma_packet_cursor[0][2]=0; g_dma_packet_cursor[0][3]=VIF_DIRECT(9);
        base=g_dma_packet_cursor[0];
        g_dma_packet_cursor[0]=base+4;
        qcopy(base+4,g_glow_packet_template);
        packet=(unsigned long *)(base+8);
        g_dma_packet_cursor[0]=(int *)packet;
        packet[0]=5;
        packet[1]=GetEffectTextureDescriptor(19);
        packet[2]=0x154;
        packet[3]=color;
        packet[4]=0;
        packet[5]=center+(dy<<16)+dx;
        packet[6]=color;
        packet[7]=0x200;
        packet[8]=center+((-dx)<<16)+dy;
        packet[9]=color;
        packet[10]=0x2000000;
        packet[11]=center+(dx<<16)-dy;
        packet[12]=color;
        packet[13]=0x2000200;
        packet[14]=center+((-dy)<<16)-dx;
        packet[15]=0;
        g_dma_packet_cursor[0]+=32;
    }
    VU1_addGSregister(GS_REG_ALPHA, GS_BLEND_MIX | GS_BLEND_FIXED(128));
}
