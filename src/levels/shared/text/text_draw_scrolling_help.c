#include "common.h"
#include "game/render.h"
#include "vector_math.h"
#include "game/text.h"
#include "game/ui.h"
#include "structs/vendor.h"
typedef union { u8 b[0x800]; s32 i[0x200]; u8 *ptr[0x200]; } HudModel;
extern VendorState g_vendor_menu_state_l00;
extern float g_pal_aspect_scale_l00;
extern int g_is_pal_video MACRO_ADDR;
extern int g_shop_help_string_id __attribute__((sda));
extern int g_shop_help_string_ids[6] __attribute__((sda));
extern void draw_large_text_edge_faded(float, float, unsigned long long, unsigned char *, int, float);

/* Draws the scrolling help text, advancing its scroll and starting a random voice line at the end. */
void text_draw_scrolling_help(void) {
    int baseline;
    float magnification;
    int choice;
    int y;
    if (g_vendor_menu_state_l00.mode == 2) {
        baseline = 20;
        magnification = 1.0f;
        VU1_setScissor(75, 355, (int)(g_pal_aspect_scale_l00 * 19.0f + 0.5f), (int)(g_pal_aspect_scale_l00 * 36.0f + 0.5f));
    } else {
        baseline = 60;
        magnification = 1.5f;
        VU1_setScissor(80, 432, (int)(g_pal_aspect_scale_l00 * 56.0f + 0.5f), (int)(g_pal_aspect_scale_l00 * 100.0f + 0.5f));
    }
    if ((int)strlen((char *)((HudModel *)&g_vendor_menu_state_l00)->ptr[0x3C / 4]) - ((HudModel *)&g_vendor_menu_state_l00)->i[0x64 / 4] / 20 > 0)
        ((HudModel *)&g_vendor_menu_state_l00)->i[0x64 / 4] = ((HudModel *)&g_vendor_menu_state_l00)->i[0x64 / 4] + 2;
    else if (g_vendor_menu_state_l00.is_gadgetron == 0 && (unsigned int)(g_vendor_menu_state_l00.mode - 1) > 1) {
        choice = math_random_int_below(12);
        if (choice >= 6) shop_set_message_text((void *)GetLocalizedString(g_shop_help_string_id));
        else shop_set_message_text((void *)GetLocalizedString(g_shop_help_string_ids[choice]));
    }
    y = (int)((float)baseline * g_pal_aspect_scale_l00 + 0.5f);
    draw_large_text_edge_faded((float)-((HudModel *)&g_vendor_menu_state_l00)->i[0x64 / 4], (float)(g_is_pal_video ? y - 4 : y), 0xF0C070ULL, ((HudModel *)&g_vendor_menu_state_l00)->ptr[0x3C / 4], -1, magnification);
}
