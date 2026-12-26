#include "common.h"
#include "structs/hero.h"

typedef int Quad __attribute__((mode(TI)));
typedef union { Quad q; float f[4]; } Vector;
typedef struct {
    Vector point[4];
    unsigned int color[4];
    float uv[4][2];
    u64 reserved, texture, setup, state;
} EffectPacket;
extern int g_teleporter_effect_texture_id __attribute__((sda));
extern int g_teleporter_effect_blend_a __attribute__((sda));
extern int g_teleporter_effect_blend_b __attribute__((sda));
extern int g_teleporter_effect_blend_c __attribute__((sda));
extern int g_teleporter_effect_blend_d __attribute__((sda));
extern float g_teleporter_effect_fade_level __attribute__((sda));
extern unsigned int g_teleporter_effect_strip_colors[2] __attribute__((sda));
extern float g_teleporter_effect_uv_u[][2] SDATA(ref_L02_00410F68_7);
extern float g_teleporter_effect_z_offset __attribute__((sda));
extern float g_teleporter_effect_strip_half_width __attribute__((sda));
extern float g_teleporter_effect_uv_v[][2] MACRO_ADDR;
extern void copy_matrix_rotation(void *,void *);
extern u64 GetEffectTextureDescriptor(int);
extern void FastVecSub(void *,void *,void *);
extern void vec_clamp_length(void *,float);
extern unsigned int FastTweenColor(unsigned int,unsigned int,float);
extern void vec_store_helper(void *);
extern void euler_rotation_basis(void *,void *);
extern void gfx_transform_and_draw_entries(void *,int,void *,int,void *);

/* GS ALPHA register. */
static __inline__ u64 GsField(int value,int shift)
{
    return (u64)(long long)value<<shift;
}

/* Packs a GS ALPHA register value: the four blend input selectors and the fixed alpha. */
static __inline__ u64 GsAlpha(int input_a,int input_b,int input_c,int input_d,int fixed_alpha)
{
    u64 fixed_field=GsField(fixed_alpha,32);
    u64 value=GsField(input_a,0)|GsField(input_b,2);
    value |= GsField(input_c,4);
    value |= GsField(input_d,6);
    value |= fixed_field;
    return value;
}

/* Reads the float at a byte offset from base. */
static __inline__ float GetFloat(u8 *base,int offset)
{
    return *(float *)(base+offset);
}

/* Reads the 32-bit integer at a byte offset from base. */
static __inline__ int GetInt(u8 *base,int offset)
{
    return *(int *)(base+offset);
}

/* Reads the pointer at a byte offset from base. */
static __inline__ u8 *GetPointer(u8 *base,int offset)
{
    return *(u8 **)(base+offset);
}

/* Returns the effect's word at +0x38; a negative value lets the draw code write the fade level. */
static __inline__ int EffectState(u8 *effect)
{
    return GetInt(effect,0x38);
}

/* Returns the effect's time value at +0x34, probably in seconds. */
static __inline__ float EffectTime(u8 *effect)
{
    return GetFloat(effect,0x34);
}

/* Assemble four animated strips in the object's coordinate frame. */
void DrawAnimatedEffectQuads(u8 *object)
{
    EffectPacket packet[4];
    Vector frame[4];
    Vector rotation[3];
    Vector angle;
    u8 *effect=GetPointer(object,0x68);
    Hero *resident;
    float alpha,spread,shrink,time;
    int k;
    copy_matrix_rotation(frame,object+0xC0);
    qcopy(&frame[3],object+0x10);
    for(k=0;k<4;k++) {
        packet[k].texture=GetEffectTextureDescriptor(g_teleporter_effect_texture_id);
        packet[k].setup=0xFF9000000260ULL;
        packet[k].reserved=0;
        packet[k].state=GsAlpha(g_teleporter_effect_blend_a,g_teleporter_effect_blend_b,g_teleporter_effect_blend_c,g_teleporter_effect_blend_d,0x80);
    }
    spread=0.1f;
    alpha=(1.95f-EffectTime(effect))*2.0f;
    if(alpha>1.0f) alpha=1.0f;
    else if(alpha<0.0f) alpha=0.0f;
    if(EffectTime(effect)<1.15f) {
        FastVecSub(g_hero.motion.platform_delta,object+0x10,g_hero.motion.pos);
        resident=&g_hero;
        resident->motion.platform_delta[2]=0;
        vec_clamp_length(g_hero.motion.platform_delta,0.016666668f);
        time=EffectTime(effect);
        shrink=1.15f-time;
        if(shrink<0) shrink=0;
        {
            float fade=(0.2f-time)*5.0f;
            if(fade<0) fade=0;
            if(EffectState(effect)<0) g_teleporter_effect_fade_level=fade;
        }
        spread=shrink+0.1f;
        if(time<0.65f) {
            float scale=time*1.538461566f;
            resident->scale_sequence_step=1;
            *(float *)((char *)(u8 *)resident + 0x2024)=scale;
            *(float *)((char *)(u8 *)resident + 0x2020)=scale;
            *(float *)((char *)(u8 *)resident + 0x2028)=2.0f-scale;
        } else resident->scale_sequence_step=0;
    }
    {
    unsigned int color;
    float x;
    int j,i;
    for(i=0;i<4;i++) {
        j=0;
        do {
            packet[i].uv[j][0]=g_teleporter_effect_uv_u[j][0];
            packet[i].uv[j][1]=g_teleporter_effect_uv_v[j][0];
            color=g_teleporter_effect_strip_colors[i!=0];
            packet[i].color[j]=color;
            packet[i].color[j]=FastTweenColor(color&0xFFFFFF,color,alpha);
            vec_store_helper(&packet[i].point[j]);
            x=*(float *)(effect+0x34);
            if(i!=0) x+=0.01f;
            packet[i].point[j].f[0]=x;
            if(j&1) {
                switch(i) {
                case 0: { Vector *v=packet[0].point; float z=g_teleporter_effect_z_offset+spread; v[j].f[2]+=z; } break;
                case 1: { Vector *v=packet[1].point; float z=g_teleporter_effect_z_offset+g_teleporter_effect_strip_half_width; v[j].f[2]+=z; } break;
                case 2: { Vector *v=packet[2].point; float z=(g_teleporter_effect_z_offset-spread*0.8f)+g_teleporter_effect_strip_half_width; v[j].f[2]+=z; } break;
                case 3: { Vector *v=packet[3].point; float z=(g_teleporter_effect_z_offset+spread*0.8f)+g_teleporter_effect_strip_half_width; v[j].f[2]+=z; } break;
                }
            } else {
                switch(i) {
                case 0: { Vector *v=packet[0].point; float z=g_teleporter_effect_z_offset-spread; v[j].f[2]+=z; } break;
                case 1: { Vector *v=packet[1].point; float z=g_teleporter_effect_z_offset-g_teleporter_effect_strip_half_width; v[j].f[2]+=z; } break;
                case 2: { Vector *v=packet[2].point; float z=(g_teleporter_effect_z_offset-spread*0.8f)-g_teleporter_effect_strip_half_width; v[j].f[2]+=z; } break;
                case 3: { Vector *v=packet[3].point; float z=(g_teleporter_effect_z_offset+spread*0.8f)-g_teleporter_effect_strip_half_width; v[j].f[2]+=z; } break;
                }
            }
            j++;
        } while (j<4);
    }
    }
    angle.q=0; angle.f[2]=0.19634955f;
    euler_rotation_basis(rotation,&angle);
    gfx_transform_and_draw_entries(packet,4,rotation,32,frame);
}
