#include "common.h"
#include "game/render.h"
#include "game/ui.h"
#include "game/gameplay.h"
#include "structs/vendor.h"
#include "globals/screen_width.h"

/* shop_draw_vendor_item_list: vendor list rows with a colour search. Own unit, default
 * -O2 -G0 -ffunction-sections. The search's do/while(0) group starts with the
 * real `one` argument of the label call, so `top` sits inside the loop notes
 * while `j = 0` stays outside the group (its refs then tie with `wanted`, and
 * the lower pseudo `wanted` takes $a2 as in retail). Incomplete SDA arrays keep
 * the absolute rematerialisation in this G0 unit.
 */
extern float g_pal_aspect_scale_l00[] __attribute__((sda));
extern int g_is_pal_video[] __attribute__((sda));
extern ScreenWidth g_screen_width __attribute__((sda));
extern int g_screen_height[] __attribute__((sda));
extern VendorState g_vendor_menu_state_l00;
typedef struct { int key; unsigned int color; } MenuColor;
extern MenuColor g_menu_color_table[];
#define MY(y) ((int)(D_L00_001B25E0[0]*(y)+0.5f)+(g_is_pal_video[0]?4:0))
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
    top=(int)(g_pal_aspect_scale_l00[0]*320.0f+0.5f);
    VU1_setScissor(58,456,top,bottom);
    if (g_vendor_menu_state_l00.row_scroll<0) g_vendor_menu_state_l00.row_scroll+=4;
    else if(g_vendor_menu_state_l00.row_scroll>0) g_vendor_menu_state_l00.row_scroll-=4;
    color=0xf0f0b0;
    pulse=(subtract_integer_with_clamp(((g_vendor_menu_state_l00.timer<<2)&63)-32)+64)*0x10202;
    DrawFramebufferRect(229,MY(325.0f),285,MY(381.0f),g_screen_width.width,g_screen_height[0],0x80000000|pulse);
    DrawFramebufferRect(231,MY(327.0f),283,MY(379.0f),g_screen_width.width,g_screen_height[0],0x80442d00);
    y=g_vendor_menu_state_l00.row_scroll-47;
    { int i;
    for(i=-5;i<7;i++,y+=56) {
        int item_index, top_alpha,bottom_alpha;
        double d;
        char *text;
        VendorShipRow *row;
        item_index=i+g_vendor_menu_state_l00.selected;
        if(item_index<0 || item_index>=g_vendor_menu_state_l00.row_count) continue;
        row=&g_vendor_menu_state_l00.rows.ship_parts[item_index];
        text=GetIconFrame(0xea97,row->icon_frame);
        top_alpha=fade(y+2);
        bottom_alpha=fade(y+40);
        if(top_alpha<0) top_alpha=0;
        if(bottom_alpha<0) bottom_alpha=0;
        top_alpha<<=24; bottom_alpha<<=24;
        if(row->icon_frame==0) {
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
                    wanted=&g_vendor_menu_state_l00.rows.ship_parts[item_index].text;
                    if(*wanted!=key) goto top;
                    color=*(unsigned int *)((char *)g_menu_color_table+(off+4));
                }
            } while(0);
            label=GetIconFrame(0xea97,one);
            colors[2]=colors[0]=top_alpha|color;
            colors[3]=colors[1]=bottom_alpha|color;
            hud_draw_sprite_gradient(label,y+2,MY(332.0f),40,(int)(g_pal_aspect_scale_l00[0]*40.0f+0.5f),colors);
            color=0xf0f0b0;
        }
        colors[3]=colors[1]=bottom_alpha|color;
        colors[2]=colors[0]=top_alpha|color;
        hud_draw_sprite_gradient(text,y+2,MY(332.0f),40,(int)(g_pal_aspect_scale_l00[0]*40.0f+0.5f),colors);
    }
    }
}
#undef MY
