#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct GfxDraw7Vars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10[4];
    /* 0x20 */ f32 unk_20[4];
    /* 0x30 */ u8 pad_30[0x30];
    /* 0x60 */ f32 unk_60;
} GfxDraw7Vars;

typedef struct { float vertex[4][4]; u32 color[4]; float uv[8]; u64 reserved,texture,setup,state; } QuadPacket;
extern void ref_L02_00422D68_00(char *);
extern float math_random_float_range(float,float);
extern void lerp_vector(void *,void *,void *,float);
extern u64 GetEffectTextureDescriptor(int);
extern int func_001163B0(void);
extern int math_random_int_range(int,int);
extern float fast_arc_tan(float,float);
extern float vec_distance_xy(void *,void *);
extern float math_random_angle(void);
extern void euler_to_matrix(void *,void *);
extern void FastVecScale(void *,void *,float);
extern void draw_world_quad(void *,void *,int);
extern void gfx_draw_spark_streak(u8 *,void *);
/* Observed target prefix: retail addresses its position at base + 0x140. */
typedef struct { u8 reserved[0x140]; float position[4]; } FlareTargetView;
extern FlareTargetView g_camera_l02_state __attribute__((nosda));
extern u32 g_beam_spark_color __attribute__((sda));
extern u32 g_spark_streak_inner_color __attribute__((sda));

/* Draw a randomly displaced point on the beam, then its smaller inner glow. */
void gfx_draw_beam_spark_point(Moby *object)
{
    QuadPacket packet;
    float transform[16];
    float rotation[4];
    float position[4];
    GfxDraw7Vars *state=object->pvars;
    float size;
    int alpha;
    u32 color;
    ref_L02_00422D68_00((char *)&packet);
    lerp_vector(position,state->unk_10,state->unk_20,math_random_float_range(0.0f,1.0f));
    position[0]+=math_random_float_range(-0.1f,0.1f)*state->unk_60;
    position[1]+=math_random_float_range(-0.1f,0.1f)*state->unk_60;
    position[2]+=math_random_float_range(-0.1f,0.1f)*state->unk_60;
    packet.texture=GetEffectTextureDescriptor(11);
    packet.setup=0xFF9000000260ULL;
    packet.reserved=0;
    packet.state=0x8000000040ULL | ((u64)(func_001163B0()%2+1)<<2);
    alpha=math_random_int_range(64,127);
    color=g_beam_spark_color;
    color&=0xFFFFFF;
    color+=alpha<<24;
    packet.color[3]=color; packet.color[2]=color; packet.color[1]=color; packet.color[0]=color;
    rotation[3]=0;
    rotation[2]=fast_arc_tan(g_camera_l02_state.position[0]-position[0],g_camera_l02_state.position[1]-position[1]);
    rotation[1]=-fast_arc_tan(vec_distance_xy(position,g_camera_l02_state.position),g_camera_l02_state.position[2]-position[2]);
    rotation[0]=math_random_angle();
    euler_to_matrix(transform,rotation);
    transform[12]=position[0];transform[13]=position[1];transform[14]=position[2];transform[15]=1;
    size=math_random_float_range(0.05f,0.15f)*state->unk_60;
    FastVecScale(packet.vertex[0],packet.vertex[0],size);
    FastVecScale(packet.vertex[1],packet.vertex[1],size);
    FastVecScale(packet.vertex[2],packet.vertex[2],size);
    FastVecScale(packet.vertex[3],packet.vertex[3],size);
    draw_world_quad(&packet,transform,0);
    {
        u32 innerColor=(g_spark_streak_inner_color&0xFFFFFF)+(alpha<<24);
        packet.color[3]=innerColor;packet.color[2]=innerColor;packet.color[1]=innerColor;packet.color[0]=innerColor;
    }
    FastVecScale(packet.vertex[0],packet.vertex[0],0.5f);
    FastVecScale(packet.vertex[1],packet.vertex[1],0.5f);
    FastVecScale(packet.vertex[2],packet.vertex[2],0.5f);
    FastVecScale(packet.vertex[3],packet.vertex[3],0.5f);
    draw_world_quad(&packet,transform,0);
    gfx_draw_spark_streak(object,position);
}
