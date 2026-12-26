#include "common.h"
#include "structs/moby.h"
#include "structs/world_quad.h"

/* The private data of the object, as far as this file uses it. */
typedef struct JobaGfxDraw3Vars {
    /* 0x00 */ u8 pad_00[0x60];
    /* 0x60 */ f32 unk_60;
} JobaGfxDraw3Vars;

extern void ref_L11_0045A3C8_00(char *);
extern u64 GetEffectTextureDescriptor(int);
extern int math_random_int_range(int,int);
extern float fast_arc_tan(float,float);
extern float vec_distance_xy(void *,void *);
extern float math_random_angle(void);
extern void euler_to_matrix(void *,void *);
extern float math_random_float_range(float,float);
extern void FastVecScale(void *,void *,float);
extern void draw_world_quad(void *,void *,int);
/* Observed target prefix: retail addresses its position at base + 0x140. */
typedef struct { u8 reserved[0x140]; float position[4]; } FlareTargetView;
extern FlareTargetView g_camera_l11_state __attribute__((nosda));
extern u32 g_effect_quad_color __attribute__((sda));

/* Submit one billboarding flare at the object's current endpoint. */
/* Same body as func_L02_00422BB8, with this function's own callees. */
/* Draws a bright flare that always faces the camera. */
void gfx_l11_draw_billboard_flare(Moby *object)
{
    WorldQuad packet;
    float transform[16];
    float rotation[4];
    JobaGfxDraw3Vars *state=object->pvars;
    float size;
    u32 color;
    ref_L11_0045A3C8_00((char *)&packet);
    packet.tex0=GetEffectTextureDescriptor(11);
    packet.tex1=0xFF9000000260ULL;
    packet.alpha=0x8000000048ULL;
    packet.clamp=0;
    color=(g_effect_quad_color&0xFFFFFF)+(math_random_int_range(32,48)<<24);
    packet.colors[3]=color; packet.colors[2]=color; packet.colors[1]=color; packet.colors[0]=color;
    rotation[3]=0;
    rotation[2]=fast_arc_tan(g_camera_l11_state.position[0]-object->position[0],g_camera_l11_state.position[1]-object->position[1]);
    rotation[1]=-fast_arc_tan(vec_distance_xy(object->position,g_camera_l11_state.position),g_camera_l11_state.position[2]-object->position[2]);
    rotation[0]=math_random_angle();
    euler_to_matrix(transform,rotation);
    transform[12]=object->position[0]; transform[13]=object->position[1]; transform[14]=object->position[2]; transform[15]=1;
    size=math_random_float_range(0.35f,0.45f)*state->unk_60;
    FastVecScale(packet.corners[0],packet.corners[0],size);
    FastVecScale(packet.corners[1],packet.corners[1],size);
    FastVecScale(packet.corners[2],packet.corners[2],size);
    FastVecScale(packet.corners[3],packet.corners[3],size);
    draw_world_quad(&packet,transform,0);
}
