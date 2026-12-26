#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct JobaGfxDraw3Vars {
    /* 0x00 */ u8 pad_00[0x60];
    /* 0x60 */ f32 unk_60;
} JobaGfxDraw3Vars;

typedef struct { float vertex[4][4]; u32 color[4]; float uv[8]; u64 reserved,texture,setup,state; } QuadPacket;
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
    QuadPacket packet;
    float transform[16];
    float rotation[4];
    JobaGfxDraw3Vars *state=object->pvars;
    float size;
    u32 color;
    ref_L11_0045A3C8_00((char *)&packet);
    packet.texture=GetEffectTextureDescriptor(11);
    packet.setup=0xFF9000000260ULL;
    packet.state=0x8000000048ULL;
    packet.reserved=0;
    color=(g_effect_quad_color&0xFFFFFF)+(math_random_int_range(32,48)<<24);
    packet.color[3]=color; packet.color[2]=color; packet.color[1]=color; packet.color[0]=color;
    rotation[3]=0;
    rotation[2]=fast_arc_tan(g_camera_l11_state.position[0]-object->position[0],g_camera_l11_state.position[1]-object->position[1]);
    rotation[1]=-fast_arc_tan(vec_distance_xy(object->position,g_camera_l11_state.position),g_camera_l11_state.position[2]-object->position[2]);
    rotation[0]=math_random_angle();
    euler_to_matrix(transform,rotation);
    transform[12]=object->position[0]; transform[13]=object->position[1]; transform[14]=object->position[2]; transform[15]=1;
    size=math_random_float_range(0.35f,0.45f)*state->unk_60;
    FastVecScale(packet.vertex[0],packet.vertex[0],size);
    FastVecScale(packet.vertex[1],packet.vertex[1],size);
    FastVecScale(packet.vertex[2],packet.vertex[2],size);
    FastVecScale(packet.vertex[3],packet.vertex[3],size);
    draw_world_quad(&packet,transform,0);
}
