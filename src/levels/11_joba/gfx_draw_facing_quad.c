#include "common.h"
#include "structs/camera.h"
#include "structs/moby.h"
#include "structs/world_quad.h"
#include "game/render.h"
#include "vector_math.h"

/* The private data of the object, as far as this file uses it. */
typedef struct JobaGfxDraw4Vars {
    /* 0x00 */ u8 pad_00[0x2C];
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ u32 unk_30;
} JobaGfxDraw4Vars;

extern float g_quad_forward_target_length __attribute__((sda)),g_quad_forward_length __attribute__((sda));
extern float g_quad_side_length MACRO_ADDR,g_quad_up_length MACRO_ADDR;
extern CameraSystem g_camera_l11;
extern char g_billboard_corners_l11[] __attribute__((sda));
/* Builds an oriented quad and submits it with texture IDs 11 and 6. */
/* Draws a flat glowing square that faces the player, using two textures. */
void gfx_draw_facing_quad(Moby *moby) {
 struct { float forward[4],side[4],up[4],position[4],direction[4],offset[4]; WorldQuad draw; } frame;
 JobaGfxDraw4Vars *vars=moby->pvars; int i; float *out,*corners; WorldQuad *draw;
 qcopy(frame.direction,moby->rot_rows[2]);qcopy(frame.position,moby->position);
 corners=(float *)g_billboard_corners_l11;
 FastVecSub(frame.forward,(char *)g_camera_l11.pos,frame.position);
 i=3;
 vec_scale_to_length(frame.forward,frame.forward,1.0f);
 FastVecCross(frame.side,frame.forward,frame.direction);
 vec_scale_to_length(frame.side,frame.side,1.0f);
 FastVecCross(frame.up,frame.side,frame.forward);
 vec_scale_to_length(frame.forward,frame.forward,g_quad_forward_target_length);
 vec_scale_to_length(frame.side,frame.side,g_quad_side_length);
 vec_scale_to_length(frame.up,frame.up,g_quad_up_length);
 FastVecScale(frame.offset,frame.forward,g_quad_forward_length);
 FastVecAdd(frame.position,frame.position,frame.offset);
 draw=&frame.draw;
 frame.draw.alpha=GS_BLEND_ADD | GS_BLEND_FIXED(128);
 frame.draw.tex1=GS_TEX1_SMOOTH;
 frame.draw.clamp=5;
 frame.draw.uv[0][0]=0;frame.draw.uv[0][1]=0;frame.draw.uv[1][0]=0;frame.draw.uv[1][1]=1;
 frame.draw.uv[2][0]=1;frame.draw.uv[2][1]=0;frame.draw.uv[3][0]=1.0f;
 frame.draw.uv[3][1]=1.0f;
 frame.draw.colors[0]=frame.draw.colors[1]=frame.draw.colors[2]=frame.draw.colors[3]=vars->unk_30;
 out=draw->corners[0];
 do {FastVecScale(out,corners,vars->unk_2C);--i;corners+=4;transform_vector(out,out,frame.forward);out+=4;}while(i>=0);
 frame.draw.tex0=GetEffectTextureDescriptor(11);draw_world_quad(draw,0,0);
 frame.draw.tex0=GetEffectTextureDescriptor(6);draw_world_quad(draw,0,0);
}
