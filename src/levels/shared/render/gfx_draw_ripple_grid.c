#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct GfxDraw17Vars {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ u8 pad_10[0x24];
    /* 0x34 */ s32 unk_34;
} GfxDraw17Vars;

/* Draws the scrolling mesh grid as textured quads, fading each column by age.
 * Corresponds to RAC1 render_data_processor_linked_effect; the packet layout,
 * loop lifetimes and matrix copies follow the measured RAC2 body.
 */
typedef int QuadWord __attribute__((mode(TI)));
typedef struct { float x,y,z,w; } __attribute__((aligned(16))) RenderVec;
typedef struct { RenderVec points[4]; u32 colors[4]; float uv[4][2]; u64 r70,texture,flags,blend; } RenderQuad;
extern char *g_moby_l06_table;
extern char g_hero_l06_position[];
extern float g_ripple_uv_init_table[] MACRO_ADDR;
extern s32 g_ripple_blend_a __attribute__((sda));
extern s32 g_ripple_blend_b __attribute__((sda));
extern s32 g_ripple_blend_c __attribute__((sda));
extern s32 g_ripple_blend_d __attribute__((sda));
extern u32 g_ripple_color_start __attribute__((sda));
extern u32 g_ripple_color_end __attribute__((sda));
extern float g_ripple_uv_table[8] __attribute__((sda));
extern RenderVec g_ripple_quad_offsets[4] __attribute__((sda));
extern float g_texture_scroll_step;
extern s32 g_ripple_grid_fade_start;
extern s32 g_ripple_grid_duration;
extern float g_ripple_fade_duration __attribute__((sda));
extern float fast_vec_dist(void *,void *);
extern void set_scale_matrix(void *,float);
extern void euler_to_matrix(void *,void *);
extern void multiply_matrix(void *,void *,void *);
extern float IntToFloat(s32);
extern s32 FloatToInt(float);
extern u64 GetEffectTextureDescriptor(s32);
extern u32 FastTweenColor(u32,u32,float);
extern void FastVecAdd(void *,void *,void *);
extern void draw_world_quad(void *,void *,s32);
/* Draws an animated grid of textured quads (four groups of 19) once for each of the stacked
   copies given at vars+4, with a scrolling texture and a color blended by each group's timer.
   The effect fades out between 48 and 80 units from the hero, and in moby state 2 it also scales
   with vars+0x34. */
void gfx_draw_ripple_grid(Moby *moby)
{
    RenderQuad quad[2];
    RenderVec rotation[4];
    GfxDraw17Vars *vars = moby->pvars;
    char *mesh = *(char **)(g_moby_l06_table + vars->unk_0C*256+0x68);
    char *matrices = __builtin_alloca((u32)(vars->unk_04<<9)>>3);
    float fade;
    float distance;
    s32 copy,corner,i,j,k;
    u8 *order;
    s32 groupAge;
    char *ageBase, *ages;
    s32 groupVertices;
    float *quad0_u;
    s32 nextGroup, nextRow;
    float *quad1_u, *quad0_v, *quad1_v;
    s32 matrix_index;
    u64 blend;
    u64 texture;
    float scroll;
    u32 color;
    s32 opacity;

    distance = fast_vec_dist(moby->position,g_hero_l06_position);
    if (distance>48.0f) fade=(80.0f-distance)*0.03125f;
    else fade=1.0f;
    set_scale_matrix(rotation,vars->unk_00*0.5f);
    quad0_u=&quad[0].uv[0][0];
    quad1_u=&quad[1].uv[0][0];
    quad0_v=quad0_u+1;
    quad1_v=quad1_u+1;
    for (matrix_index=0;matrix_index<vars->unk_04;matrix_index++) {
        char *matrix=matrices+matrix_index*64;
        euler_to_matrix(matrix,moby->rot);
        multiply_matrix(matrix,matrix,rotation);
        *(QuadWord *)(matrix+0x30) = *(QuadWord *)moby->position;
        *(float *)((u8 *)matrix + 0x38)+=IntToFloat(matrix_index+1)*vars->unk_08;
    }
    texture=GetEffectTextureDescriptor(14);
    blend=(u64)g_ripple_blend_a | ((u64)g_ripple_blend_b<<2);
    blend |= ((u64)g_ripple_blend_c<<4);
    blend |= ((u64)g_ripple_blend_d<<6);
    blend |= 0x8000000000ULL;
    quad[1].texture=texture;
    quad[0].texture=texture;
    quad[1].flags=0xFF9000000260ULL;
    quad[0].flags=0xFF9000000260ULL;
    quad[0].r70=quad[1].r70=0;
    quad[0].blend=quad[1].blend=blend;
    {
        s32 initialUV;
        for(initialUV=0;initialUV<4;initialUV++) {
            quad0_v[initialUV*2]=quad1_v[initialUV*2]=g_ripple_uv_init_table[initialUV*2];
        }
    }
    i=0;
    do {
        nextGroup=i+1;
        scroll=0.0f;
        j=0;
        do {
            s32 next_copy;
            scroll+=g_texture_scroll_step;
            if(scroll>1.0f) scroll-=1.0f;
            nextRow=j+1;
            for(corner=0;corner<4;corner++) {
                float uv=g_ripple_uv_table[corner*2]+scroll+*(float *)((u8 *)mesh + 0x12DE0);
                quad0_u[corner*2]=quad1_u[corner*2]=uv;
            }
            for(copy=0;copy<vars->unk_04;copy=next_copy) {
                s32 offset;
                float progress;
                float alpha;
                s32 time;
                order=(char *)vars+0x10;
                groupAge=i*120;
                ageBase=mesh+0x10000;
                ages=ageBase+0x2C00;
                time=*(s32 *)((u8 *)ages + (order[copy]*4+groupAge));
                groupVertices=i*0x2580;
                if(time>g_ripple_grid_fade_start) progress=IntToFloat(time-g_ripple_grid_fade_start)/IntToFloat(g_ripple_grid_duration-g_ripple_grid_fade_start);
                else progress=1.0f-IntToFloat(time)/IntToFloat(g_ripple_grid_fade_start);
                color=FastTweenColor(g_ripple_color_start,g_ripple_color_end,progress);
                alpha=IntToFloat((s32)color>>24);
                opacity=FloatToInt(fade*fade*alpha);
                color=(color&0xFFFFFF)+(opacity<<24);
                if((u8)(s8)moby->state==2) {
                    alpha=IntToFloat(opacity)*IntToFloat(vars->unk_34);
                    color=(color&0xFFFFFF)+(FloatToInt(alpha/(g_ripple_fade_duration*60.0f))<<24);
                }
                k=0;
                offset=copy*64;
                next_copy=copy+1;
                quad[1].colors[3]=color;
                quad[1].colors[2]=color;
                quad[1].colors[1]=color;
                quad[1].colors[0]=color;
                for(;k<4;k++) {
                    FastVecAdd(&quad[1].points[k],&g_ripple_quad_offsets[k],&((RenderVec (*)[20])(mesh+groupVertices))[j+(k>>1)][order[copy]]);
                }
                draw_world_quad(&quad[1],matrices+offset,0);
            }
            j=nextRow;
        } while(j<19);
        i=nextGroup;
    } while(i<4);
}
