#include "common.h"
#include "structs/ui.h"

/* func_00349D58: initialises the HUD widget's text, sprites and fade keys. A unit of its own for
 * -frac2-keep-float-pun-source (config/cflags.txt): a colour read twice keeps its word in $v0, set
 * after the previous call, with one mtc1 into a saved FPR; a colour read once folds to li.s
 * (docs/build/compiler-notes.md). WriteBits is the one spelling for every colour. Same-file C calls and
 * prototypes differ from 00345358.c, so it cannot live there. */
static __inline__ float WriteBits(unsigned int bits)
{
    float f;
    *(unsigned int *)&f = bits;
    return f;
}

extern void *pool_alloc_cell(void *);
extern void *ui_use_cell(int, void *);
extern void sprite_init(void *,void *,void *);
extern void bar_init(void *,int,int,void *,void *);
extern void sprite_set_image(void *,void *,int);
extern void bar_set_fill_colors(void *,unsigned int,unsigned int);
extern void bar_set_other_colors(void *,unsigned int,unsigned int);
extern void bar_set_back_color(void *,unsigned int);
extern void bar_set_max(void *,int);
extern void bar_set_height(void *,int);
extern int *widget_get_colors(void *);
extern float *widget_get_scale(void *);
extern void keyframes_init(void *,void *);
extern void keyframes_set_count(void *,int);
extern void keyframes_set_target(void *,void *);
extern void keyframes_set_setter(void *,void *);
extern void keyframes_set_speed(void *,float);
extern void keyframes_set_loop(void *,int);
extern void keyframes_set_key(void *,int,float,float,float,float,float);
extern void keyframes_set_tangents(void *,int,float,float);
extern void keyframes_start(void *,int);
extern int keyframes_set_running(void *,int);
extern char g_hud_fade_widget_data_a[],g_hud_fade_widget_data_b[],g_hud_fade_widget_data_c[],g_hud_fade_label_data[];
extern float g_hud_scale __attribute__((sda));
extern int g_hud_mode __attribute__((sda));
extern int g_is_pal_video __attribute__((sda));
extern int g_player_stats __attribute__((sda));

/* Sets up one HUD gauge: its texts, sprites and the fade animations that show, hide and pulse them. */
void meter_init(char *object,UiState *data,UiPool *context)
{
    int *zeroBlock;
    void *parent;
    char *label;
    char *anim0,*anim1,*anim2,*anim3,*anim4;
    float scaledSize;
    *(void **)(object+0x13c)=context;
    if(context) {
        zeroBlock=ui_use_cell(16,pool_alloc_cell(context));
        *(int **)(object+8)=zeroBlock;
        parent=*(void **)(object+0x13c);
        zeroBlock[1]=0;zeroBlock[2]=0;zeroBlock[3]=0;zeroBlock[0]=0;
        zeroBlock=ui_use_cell(16,pool_alloc_cell(parent));
        *(int **)(object+0x1c8)=zeroBlock;
        zeroBlock[1]=0;zeroBlock[2]=0;zeroBlock[3]=0;zeroBlock[0]=0;
    }
    sprite_init(object+0x10,g_hud_fade_widget_data_a,context);
    sprite_init((object+0x5c),g_hud_fade_widget_data_b,context);
    sprite_init((object+0xa8),g_hud_fade_widget_data_c,context);
    label=object+0xf4;
    bar_init(label,146,0,g_hud_fade_label_data,context);
    sprite_set_image((object+0x5c),data->images,17);
    sprite_set_image((object+0xa8),data->images,18);
    bar_set_fill_colors(label,0x8049c1ff,0x80001eff);
    bar_set_other_colors(label,0x50f0c070,0x50f0c070);
    bar_set_back_color(label,0x60442d00);
    bar_set_max(label,100);
    scaledSize=3.0f*g_hud_scale+0.5f;
    bar_set_height(label,g_hud_mode==1?(int)(scaledSize+1.0f):(int)scaledSize);
    *((int *)widget_get_colors((object+0x5c)))=0x60442d00;
    *((int *)widget_get_colors((object+0xa8)))=0x55f0c070;
    anim0=object+0x140;
    keyframes_init(anim0,context);
    keyframes_set_count(anim0,2);
    keyframes_set_target(anim0,*(void **)(object+0x1c8));
    keyframes_set_setter(anim0,object+0x1cc);
    keyframes_set_speed(anim0,0.005f);
    keyframes_set_loop(anim0,2);
    /* 50.0f: a literal or its own local; a local shared with the colours swaps $f20/$f21. */
    keyframes_set_key(anim0,0,0.0f,WriteBits(0x80f0c070),50.0f,0.0f,0.0f);
    keyframes_set_key(anim0,1,1.0f,WriteBits(0x80f0f0f0),50.0f,0.0f,0.0f);
    keyframes_set_tangents(anim0,0,0.0f,0.0f);
    keyframes_start(anim0,1);
    anim1=object+0x1d4;
    keyframes_init(anim1,context);
    keyframes_set_count(anim1,3);
    keyframes_set_key(anim1,0,0.0f,WriteBits(0x442d00),0.0f,0.0f,0.0f);
    keyframes_set_key(anim1,1,0.3f,WriteBits(0x60442d00),0.0f,0.0f,0.0f);
    keyframes_set_key(anim1,2,1.0f,WriteBits(0x60442d00),0.0f,0.0f,0.0f);
    keyframes_set_tangents(anim1,1,0.0f,2.0f);
    keyframes_set_target(anim1,((int *)widget_get_colors((object+0x5c))));
    keyframes_set_loop(anim1,0);
    keyframes_set_setter(anim1,object+0x1cc);
    keyframes_start(anim1,-1);
    keyframes_set_speed(anim1,g_is_pal_video?0.14f:0.11666667461395264f);
    anim2=object+0x25c;
    keyframes_init(anim2,context);
    keyframes_set_count(anim2,3);
    keyframes_set_key(anim2,0,0.0f,0.0f,0.0f,0.0f,0.0f);
    keyframes_set_key(anim2,1,0.3f,1.0f,1.0f,0.0f,0.0f);
    keyframes_set_key(anim2,2,1.0f,1.0f,1.0f,0.0f,0.0f);
    keyframes_set_target(anim2,((void *)widget_get_scale((object+0x5c))));
    keyframes_set_loop(anim2,0);
    keyframes_set_setter(anim2,object+0x1d0);
    keyframes_start(anim2,-1);
    keyframes_set_speed(anim2,g_is_pal_video?0.14f:0.11666667461395264f);
    keyframes_set_running(anim2,0);
    anim3=object+0x2e4;
    keyframes_init(anim3,context);
    keyframes_set_count(anim3,3);
    keyframes_set_key(anim3,0,0.0f,WriteBits(0xf0c070),0.0f,0.0f,0.0f);
    keyframes_set_key(anim3,1,0.3f,WriteBits(0x55f0c070),0.0f,0.0f,0.0f);
    keyframes_set_key(anim3,2,1.0f,WriteBits(0x55f0c070),0.0f,0.0f,0.0f);
    keyframes_set_tangents(anim3,1,0.0f,3.0f);
    keyframes_set_target(anim3,((int *)widget_get_colors((object+0xa8))));
    keyframes_set_loop(anim3,0);
    keyframes_set_setter(anim3,object+0x1cc);
    keyframes_start(anim3,-1);
    keyframes_set_speed(anim3,g_is_pal_video?0.14f:0.11666667461395264f);
    anim4=object+0x36c;
    keyframes_init(anim4,context);
    keyframes_set_count(anim4,3);
    keyframes_set_key(anim4,0,0.0f,1.2000000476837158f,1.2000000476837158f,0.0f,0.0f);
    keyframes_set_key(anim4,1,0.3f,1.0f,1.0f,0.0f,0.0f);
    keyframes_set_key(anim4,2,1.0f,1.0f,1.0f,0.0f,0.0f);
    keyframes_set_target(anim4,((void *)widget_get_scale((object+0xa8))));
    keyframes_set_loop(anim4,0);
    keyframes_set_setter(anim4,object+0x1d0);
    keyframes_start(anim4,-1);
    keyframes_set_speed(anim4,g_is_pal_video?0.14f:0.11666667461395264f);
    *(int *)(object+0x3f4)=0;
    *(int *)(object+0x400)=-1;
    *(int *)(object+0x3f8)=0;
    /* +4 before +0xC: swapped, sw $zero,0xC issues before the D_001A7A00 load, retail's after. */
    *(int *)(object+4)=g_player_stats;
    *(int *)(object+0xc)=0;
}
