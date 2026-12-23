#include "common.h"

/* func_L00_003769C0: vendor list rows with a colour search. Own unit, default
 * -O2 -G0 -ffunction-sections. The search's do/while(0) group starts with the
 * real `one` argument of the label call, so `top` sits inside the loop notes
 * while `j = 0` stays outside the group (its refs then tie with `wanted`, and
 * the lower pseudo `wanted` takes $a2 as in retail). Incomplete SDA arrays keep
 * the absolute rematerialisation in this G0 unit.
 */
extern float g_menu_slide_scale[] __attribute__((sda));
extern int g_is_pal_video[] __attribute__((sda));
extern int g_screen_width[] __attribute__((sda));
extern int g_screen_height[] __attribute__((sda));
typedef struct { int words[0x744/4]; } Menu705;
extern Menu705 g_purchase_menu_model[];
typedef struct { int key; unsigned int color; } MenuColor;
extern MenuColor g_menu_color_table[];
extern void gfx_set_scissor_clamped(int, int, int, int);
extern int subtract_integer_with_clamp(int);
extern void DrawFramebufferRect(int,int,int,int,int,int,unsigned int);
extern int GetIconFrame(int,int);
extern void hud_draw_sprite_gradient(char *,int,int,int,int,unsigned int *);
#define MW(o) (D_L00_0022F7C0[0].words[(o)/4])
#define MY(y) ((int)(D_L00_001B25E0[0]*(y)+0.5f)+(D_001A7B90[0]?4:0))
/* Returns an alpha value for a list row from how far its y position is from 256: 128 at 256,
   falling by 0.75 per unit of distance. */
static __inline__ int fade(int row_y)
{
    double distance=256.0f-(float)row_y;
    if(distance<0.0) distance=0.0-distance;
    return 128-(int)(distance*0.75);
}
/* Draws the scrolling list of vendor items with a pulsing highlight, tinting each row by its colour code. */
void shop_draw_vendor_item_list(void)
{
    int y;
    int bottom, top;
    unsigned int pulse;
    unsigned int color;
    unsigned int colors[4];

    bottom=MY(382.0f);
    top=(int)(g_menu_slide_scale[0]*320.0f+0.5f);
    gfx_set_scissor_clamped(58,456,top,bottom);
    if (MW(0x6c)<0) MW(0x6c)+=4;
    else if(MW(0x6c)>0) MW(0x6c)-=4;
    color=0xf0f0b0;
    pulse=(subtract_integer_with_clamp(((MW(4)<<2)&63)-32)+64)*0x10202;
    DrawFramebufferRect(229,MY(325.0f),285,MY(381.0f),g_screen_width[0],g_screen_height[0],0x80000000|pulse);
    DrawFramebufferRect(231,MY(327.0f),283,MY(379.0f),g_screen_width[0],g_screen_height[0],0x80442d00);
    y=MW(0x6c)-47;
    { int i;
    for(i=-5;i<7;i++,y+=56) {
        int item_index, top_alpha,bottom_alpha;
        double d;
        char *text, *row;
        item_index=i+MW(0x80);
        if(item_index<0 || item_index>=MW(0x740)) continue;
        row=(char *)g_purchase_menu_model+0x140+item_index*28;
        text=GetIconFrame(0xea97,*(int *)row);
        top_alpha=fade(y+2);
        bottom_alpha=fade(y+40);
        if(top_alpha<0) top_alpha=0;
        if(bottom_alpha<0) bottom_alpha=0;
        top_alpha<<=24; bottom_alpha<<=24;
        if(*(int *)row==0) {
            char *label;
            int key;
            int off;
            int *wanted;    /* declared before j: equal priorities go to the lower pseudo */
            int j;
            int one;

            j=0;
            do {
            one=1;
        top:
                off=j*8;
                key=*(int *)((char *)g_menu_color_table+off);
                if(key) {
                    j++;
                    wanted=(int *)((char *)g_purchase_menu_model+0x158+item_index*28);
                    if(*wanted!=key) goto top;
                    color=*(unsigned int *)((char *)g_menu_color_table+(off+4));
                }
            } while(0);
            label=GetIconFrame(0xea97,one);
            colors[2]=colors[0]=top_alpha|color;
            colors[3]=colors[1]=bottom_alpha|color;
            hud_draw_sprite_gradient(label,y+2,MY(332.0f),40,(int)(g_menu_slide_scale[0]*40.0f+0.5f),colors);
            color=0xf0f0b0;
        }
        colors[3]=colors[1]=bottom_alpha|color;
        colors[2]=colors[0]=top_alpha|color;
        hud_draw_sprite_gradient(text,y+2,MY(332.0f),40,(int)(g_menu_slide_scale[0]*40.0f+0.5f),colors);
    }
    }
}
#undef MW
#undef MY
