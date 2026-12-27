#include "common.h"
#include "structs/camera.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/math.h"
#include "structs/world_quad.h"

extern CameraSystem g_camera_l00;
/* Draws a tapering two-layer ribbon along a list of points, with a fading end. */
void gfx_draw_tapered_ribbon(float tex, float width, float step, void *start, char *points, int color, int count)
{
    char origin[16] __attribute__((aligned(16)));
    WorldQuad core_packet;
    WorldQuad outer_packet __attribute__((aligned(16)));
    float matrix[16];
    Vec4 offsets[2];
    int i;
    int core_color, outer_color;
    char *basis = origin;
    float tex_end, tex_start, last_start, last_end;
    vec_copy(origin, start);
    gfx_init_quad_packet_state(&core_packet,43,1,128);
    gfx_init_quad_packet_state(&outer_packet,43,1,128);
    offsets[0].q=0; offsets[1].q=0;
    width *= .25f;
    *(int *)(core_packet.colors)=*(int *)(&core_packet.colors[1])=color;
    outer_packet.colors[0]=outer_packet.colors[1]=color;
    *(int *)(&core_packet.colors[2])=*(int *)(&core_packet.colors[3])=color;
    outer_packet.colors[2]=outer_packet.colors[3]=color;
    offsets[0].f[3]=1;
    offsets[1].f[3]=1;
    offsets[0].f[2]=width;
    offsets[1].f[2]=width+width;
    if (!(rand()&1)) {
        *(float *)(core_packet.uv)=tex; *(float *)(&core_packet.uv[0][1])=0; *(float *)(core_packet.uv[1])=tex; *(float *)(&core_packet.uv[1][1])=1;
        *(float *)(core_packet.uv[2])=step+tex; *(float *)(&core_packet.uv[2][1])=0; *(float *)(core_packet.uv[3])=step+tex; *(float *)(&core_packet.uv[3][1])=1;
        outer_packet.uv[0][0]=tex; outer_packet.uv[0][1]=0; outer_packet.uv[1][0]=tex; outer_packet.uv[1][1]=1;
        outer_packet.uv[2][0]=step+tex; outer_packet.uv[2][1]=0; outer_packet.uv[3][0]=step+tex; outer_packet.uv[3][1]=1;
    } else {
        *(float *)(core_packet.uv)=tex; *(float *)(&core_packet.uv[0][1])=1; *(float *)(core_packet.uv[1])=tex; *(float *)(&core_packet.uv[1][1])=0;
        *(float *)(core_packet.uv[2])=step+tex; *(float *)(&core_packet.uv[2][1])=1; *(float *)(core_packet.uv[3])=step+tex; *(float *)(&core_packet.uv[3][1])=0;
        outer_packet.uv[0][0]=tex; outer_packet.uv[0][1]=1; outer_packet.uv[1][0]=tex; outer_packet.uv[1][1]=0;
        outer_packet.uv[2][0]=step+tex; outer_packet.uv[2][1]=1; outer_packet.uv[3][0]=step+tex; outer_packet.uv[3][1]=0;
    }
    FastVecSub(matrix,points,basis); vec_scale_to_length(matrix,matrix,1);
    FastVecSub(matrix+4,g_camera_l00.pos,basis);
    FastVecCross(matrix+8,matrix+4,matrix); vec_scale_to_length(matrix+8,matrix+8,1); FastVecCross(matrix+4,matrix,matrix+8);
    qcopy(matrix+12,basis);
    qcopy(&core_packet,offsets); qcopy(&outer_packet,offsets+1);
    FastVecScale(core_packet.corners[1],&core_packet,-1); FastVecScale(outer_packet.corners[1],&outer_packet,-1);
    transform_vector(&core_packet,&core_packet,matrix); transform_vector(core_packet.corners[1],core_packet.corners[1],matrix); transform_vector(&outer_packet,&outer_packet,matrix); transform_vector(outer_packet.corners[1],outer_packet.corners[1],matrix);
    for(i=0;i<count-1;i++) {
        core_color=color|0x7f000000; outer_color=color|0x3f000000;
basis = (char *)matrix;
        FastVecSub(basis,points+(i*16+16),points+i*16); vec_scale_to_length(basis,basis,1);
        FastVecSub(basis+16,g_camera_l00.pos,points+i*16);
        FastVecCross(basis+32,basis+16,basis); vec_scale_to_length(basis+32,basis+32,1); FastVecCross(basis+16,basis,basis+32);
        qcopy(basis+48,points+i*16);
        offsets[0].f[2]*=.7f; offsets[1].f[2]=offsets[0].f[2]+offsets[0].f[2];
        qcopy(core_packet.corners[2],offsets); qcopy(outer_packet.corners[2],offsets+1);
        FastVecScale(core_packet.corners[3],core_packet.corners[2],-1); FastVecScale(outer_packet.corners[3],outer_packet.corners[2],-1);
        transform_vector(core_packet.corners[2],core_packet.corners[2],basis); transform_vector(core_packet.corners[3],core_packet.corners[3],basis); transform_vector(outer_packet.corners[2],outer_packet.corners[2],basis); transform_vector(outer_packet.corners[3],outer_packet.corners[3],basis);
        tex_start=step*IntToFloat(i+1); tex_end=tex_start+step; if(tex_start>=1) {tex_start-=1;tex_end-=1;}
*(float *)(core_packet.uv)=tex_start+tex; *(float *)(core_packet.uv[1])=tex_start+tex; *(float *)(core_packet.uv[2])=tex_end+tex; *(float *)(core_packet.uv[3])=tex_end+tex;
outer_packet.uv[0][0]=tex_start+tex; outer_packet.uv[1][0]=tex_start+tex; outer_packet.uv[2][0]=tex_end+tex; outer_packet.uv[3][0]=tex_end+tex;
        draw_world_quad(&core_packet,0,0); draw_world_quad(&outer_packet,0,0);
         if(i) { *(int *)(&core_packet.colors[1])=core_color; *(int *)(core_packet.colors)=core_color; outer_packet.colors[1]=outer_color; outer_packet.colors[0]=outer_color; }
        *(int *)(&core_packet.colors[3])=core_color; *(int *)(&core_packet.colors[2])=core_color; outer_packet.colors[3]=outer_color; outer_packet.colors[2]=outer_color;
        qcopy(&core_packet,core_packet.corners[2]);qcopy(core_packet.corners[1],core_packet.corners[3]);qcopy(&outer_packet,outer_packet.corners[2]);qcopy(outer_packet.corners[1],outer_packet.corners[3]);
    }
    qcopy(matrix+12,points+(count-1)*16);
    offsets[0].f[2]*=.7f; offsets[1].f[2]=offsets[0].f[2]+offsets[0].f[2];
    qcopy(core_packet.corners[2],offsets);qcopy(outer_packet.corners[2],offsets+1);
    FastVecScale(core_packet.corners[3],core_packet.corners[2],-1);FastVecScale(outer_packet.corners[3],outer_packet.corners[2],-1);
    transform_vector(core_packet.corners[2],core_packet.corners[2],matrix);transform_vector(core_packet.corners[3],core_packet.corners[3],matrix);transform_vector(outer_packet.corners[2],outer_packet.corners[2],matrix);transform_vector(outer_packet.corners[3],outer_packet.corners[3],matrix);
    *(int *)(&core_packet.colors[3])=color; *(int *)(&core_packet.colors[2])=color; outer_packet.colors[3]=color; outer_packet.colors[2]=color;
    last_start=step*IntToFloat(i+1); last_end=last_start+step; if(last_start>=1) {last_start-=1;last_end-=1;}
*(float *)(core_packet.uv)=last_start+tex; *(float *)(core_packet.uv[1])=last_start+tex; *(float *)(core_packet.uv[2])=last_end+tex; *(float *)(core_packet.uv[3])=last_end+tex;
outer_packet.uv[0][0]=last_start+tex; outer_packet.uv[1][0]=last_start+tex; outer_packet.uv[2][0]=last_end+tex; outer_packet.uv[3][0]=last_end+tex;
    draw_world_quad(&core_packet,0,0);draw_world_quad(&outer_packet,0,0);
}
