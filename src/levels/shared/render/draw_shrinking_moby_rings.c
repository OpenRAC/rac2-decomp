#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct DrawShrinkingMobyRingsVars {
    /* 0x00 */ u8 pad_00[0x34];
    /* 0x34 */ f32 ring_radius;
} DrawShrinkingMobyRingsVars;

extern void FastVecSub(void *, void *, void *);
typedef int TI __attribute__((mode(TI)));
typedef float RingVec[4] __attribute__((aligned(16)));
typedef struct {RingVec v[4]; unsigned c[4]; float uv[4][2]; long g[4];} RingQuad;
extern int g_shrink_ring_bits_a __attribute__((sda));
extern int g_shrink_ring_bits_b __attribute__((sda));
extern int g_shrink_ring_bits_c __attribute__((sda));
extern int g_shrink_ring_bits_d __attribute__((sda));
extern int g_shrink_ring_texture_id __attribute__((sda));
extern int g_shrink_ring_color_table[] SDATA(D_L01_001AF5F0);
extern float g_shrink_ring_u_table[] SDATA(D_L01_001AF5F8);
extern float g_shrink_ring_base_height __attribute__((sda));
extern float g_shrink_ring_height_offset __attribute__((sda));
extern float g_shrink_ring_v_table[] MACRO_ADDR;
extern float g_hero_l01_reach_timer_a;
extern void copy_matrix_rotation(void *,void *);
extern long GetEffectTextureDescriptor(int);
extern void vec_clamp_length(void *,float);
extern unsigned FastTweenColor(unsigned,unsigned,float);
extern void vec_store_helper(void *);
extern void euler_rotation_basis(void *,void *);
extern void gfx_transform_and_draw_entries(void *,int,void *,int,void *);
/* Draws the moby's fading ring: four quads, one per row, repeated 32 times around it by the
 * batched draw, fading and growing as the radius in its vars shrinks. Row 0 takes the first
 * colour and the others the second. Adapted from RAC1 draw_moby_radius_ring (GPL-3.0). */
void DrawShrinkingMobyRings(Moby *moby)
{
    RingQuad quads[4];
    float moby_rotation[12];
    float moby_position[4];
    float transform[12];
    float rot[4];
    DrawShrinkingMobyRingsVars *pvars=moby->pvars;
    float alpha,half_height;
    int j,k;
    copy_matrix_rotation(moby_rotation,moby->rot_rows);
    qcopy(moby_position,moby->position);
    for(j=0;j<4;j++) {
        quads[j].g[1]=GetEffectTextureDescriptor(g_shrink_ring_texture_id);
        quads[j].g[2]=0xFF9000000260L;
        quads[j].g[3]=(long)g_shrink_ring_bits_a|((long)g_shrink_ring_bits_b<<2);
        quads[j].g[3]|=(long)g_shrink_ring_bits_c<<4;
        quads[j].g[3]|=(long)g_shrink_ring_bits_d<<6;
        quads[j].g[3]|=0x8000L<<24;
        quads[j].g[0]=0;
    }
    half_height=0.1f;
    alpha=(1.95f-pvars->ring_radius)*2.0f;
    if(alpha>1) alpha=1; else if(alpha<0) alpha=0;
    if(pvars->ring_radius<1.15f) {
        float t, ring_radius;
        char *g;
        FastVecSub(g_hero.motion.platform_delta,moby->position,((char *)&g_hero + 0x100)-0x80);
        g=((char *)&g_hero + 0x100)-0x100;
        *(int *)((u8 *)g + 0x108)=0;
        vec_clamp_length(g_hero.motion.platform_delta,0.01666666753590107f);
        ring_radius=pvars->ring_radius;
        t=1.15f-ring_radius; if(t<0)t=0;
        {float fade=(0.2f-ring_radius)*5; if(fade<0)fade=0; g_hero_l01_reach_timer_a=fade;}
        half_height=t+0.1f;
        if(moby->state!=7 && moby->state!=8) {
            if(ring_radius<0.65f) {
                float stretch=ring_radius*1.5384615659713745f;
                *(short *)(g+0x2500)=1;
                *(float *)((u8 *)g + 0x2024)=stretch;*(float *)((u8 *)g + 0x2020)=stretch;*(float *)((u8 *)g + 0x2028)=2-stretch;
            } else *(short *)(g+0x2500)=0;
        }
    }
    {
    float scale=0.8f;
    int i;
    RingQuad *row;
    for(i=0;i<4;i++) {
        for(k=0;k<4;k++) {
            unsigned c;
            quads[i].uv[k][0]=g_shrink_ring_u_table[k*2];
            quads[i].uv[k][1]=g_shrink_ring_v_table[k*2];
            c=g_shrink_ring_color_table[i!=0];
            quads[i].c[k]=c;
            quads[i].c[k]=FastTweenColor(c&0xffffff,c,alpha);
            vec_store_helper(quads[i].v[k]);
            row=(RingQuad *)quads[0].v[k];
            {float radius=pvars->ring_radius; if(i)radius+=0.01f; quads[i].v[k][0]=radius;}
            if(k&1) {
                switch(i) {
                case 0:row[i].v[0][2]+=g_shrink_ring_base_height+half_height;break;
                case 1:row[i].v[0][2]+=g_shrink_ring_base_height+g_shrink_ring_height_offset;break;
                case 2:row[i].v[0][2]+=(g_shrink_ring_base_height-half_height*scale)+g_shrink_ring_height_offset;break;
                case 3:row[i].v[0][2]+=(g_shrink_ring_base_height+half_height*scale)+g_shrink_ring_height_offset;break;
                }
            } else {
                switch(i) {
                case 0:row[i].v[0][2]+=g_shrink_ring_base_height-half_height;break;
                case 1:row[i].v[0][2]+=g_shrink_ring_base_height-g_shrink_ring_height_offset;break;
                case 2:row[i].v[0][2]+=(g_shrink_ring_base_height-half_height*scale)-g_shrink_ring_height_offset;break;
                case 3:row[i].v[0][2]+=(g_shrink_ring_base_height+half_height*scale)-g_shrink_ring_height_offset;break;
                }
            }
        }
    }
    }
    *(TI *)rot=0;rot[2]=0.19634954631328583f;
    euler_rotation_basis(transform,rot);
    gfx_transform_and_draw_entries(quads,4,transform,32,moby_rotation);
}
