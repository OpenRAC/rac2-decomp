#include "names.h"
/* shop_draw_vendor_item_select_list_l00_jp, the Japanese copy of DrawVendorItemSelectList: the same C, where the bottom y 382
 * becomes 388, the two text ids become 0x30f5 and 0x2c5f, and the text sits one unit further left. */
#include "common.h"
#include "enums/text_id_jp.h"
#include "structs/weapon_row.h"
#include "game/render.h"
#include "game/ui.h"
#include "game/gameplay.h"
#include "game/text.h"
#include "structs/vendor.h"

extern VendorState g_vendor_menu_state;
extern float g_pal_aspect_scale[] MACRO_ADDR;
extern int g_is_pal_video MACRO_ADDR;
extern int g_screen_width MACRO_ADDR, g_screen_height MACRO_ADDR;
extern int text_measure_width_first_font_l00_jp(char *,int,float);
extern void draw_large_text_edge_faded_jp(float,float,unsigned long,float,char *,int);

#define screen_y(y) ((int)(g_pal_aspect_scale[0] * (y) + 0.5f) + (g_is_pal_video ? 4 : 0))

/* Draws the vendor's scrolling list of items with their icons, fading at the edges, and the owned or sold-out label. */
void shop_draw_vendor_item_select_list_l00_jp(void)
{
    int pulse;
    int i, index, y, icon, kind, special, alpha0, alpha1;
    unsigned int color, colors[4];
    double distance;
    VU1_setScissor(58,456,(int)(g_pal_aspect_scale[0]*320.0f+0.5f),screen_y(388));
    if (g_vendor_menu_state.row_scroll < 0) g_vendor_menu_state.row_scroll += 4;
    else if (g_vendor_menu_state.row_scroll > 0) g_vendor_menu_state.row_scroll -= 4;
    i = -5;
    pulse = ((subtract_integer_with_clamp(((g_vendor_menu_state.timer*4)&63)-32)+64)*0x10202)|0x80000000;
    DrawFramebufferRect(229,screen_y(325),285,screen_y(381),g_screen_width,g_screen_height,
        pulse);
    DrawFramebufferRect(231,screen_y(327),283,screen_y(379),g_screen_width,g_screen_height,0x80442d00);
    y = g_vendor_menu_state.row_scroll - 47;
    do {
        index = i + g_vendor_menu_state.selected;
        if (index >= 0 && index < g_vendor_menu_state.row_count) {
            icon = GetIconFrame(g_weapon_table[g_item_slot_to_record[g_vendor_menu_state.rows.items[index].item]].icon,0);
            if (g_vendor_menu_state.rows.items[index].is_upgrade) kind = 2;
            else {
                special = 0;
                kind = g_weapon_table[g_item_slot_to_record[g_vendor_menu_state.rows.items[index].item]].level;
                switch (g_vendor_menu_state.rows.items[index].item) {
                case 12: case 14: case 17: case 18: case 53: special = 1; break;
                }
                kind = special && kind == 1 ? 2 : kind;
            }
            color = ui_get_item_color(kind) & 0xffffff;
            distance = (double)(256.0f - (float)(y+2));
            if (distance < 0.0) distance = -distance;
            alpha0 = 128 - (int)(distance * 0.75);
            distance = (double)(256.0f - (float)(y+40));
            if (distance < 0.0) distance = -distance;
            alpha1 = 128 - (int)(distance * 0.75);
            alpha0 = alpha0 < 0 ? 0 : alpha0;
            alpha1 = alpha1 < 0 ? 0 : alpha1;
            alpha0 <<= 24;
            alpha1 <<= 24;
            colors[2] = colors[0] = alpha0 | color;
            colors[3] = colors[1] = alpha1 | color;
            hud_draw_sprite_gradient(icon,y+4,screen_y(329),40,(int)(g_pal_aspect_scale[0]*40.0f+0.5f),colors);
            if (g_vendor_menu_state.rows.items[index].is_upgrade) {
                char *text = GetLocalizedString(TEXT_MEGA);
                int tx = (text_measure_width_first_font_l00_jp(text,-1,0.75f) >> 1) - 25;
                draw_large_text_edge_faded_jp((float)(y - tx - 1),(float)screen_y(366),0x80f0f0f0UL,0.75f,text,-1);
            } else if (g_vendor_menu_state.rows.items[index].is_ammo == 1) {
                char *text = GetLocalizedString(TEXT_AMMO);
                int tx = (text_measure_width_first_font_l00_jp(text,-1,0.55f) >> 1) - 25;
                draw_large_text_edge_faded_jp((float)(y - tx - 1),(float)screen_y(366),0x80f0f0f0UL,0.55f,text,-1);
            }
        }
        i++;
        y += 56;
    } while (i < 7);
}
