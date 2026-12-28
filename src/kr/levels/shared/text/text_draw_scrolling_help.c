#include "common.h"
#include "game/render.h"
#include "vector_math.h"
#include "game/text.h"
#include "game/ui.h"
#include "structs/vendor.h"
extern VendorState g_vendor_menu_state_l00;
extern float g_pal_aspect_scale_l00;
extern int g_is_pal_video MACRO_ADDR;
extern int g_shop_help_string_id __attribute__((sda));
extern int g_shop_help_string_ids[6] __attribute__((sda));
extern void draw_large_text_edge_faded_kr(float, float, unsigned long long, unsigned char *, int, float);

/* Draws the scrolling help text, advancing its scroll and starting a random voice line at the end. */
void text_draw_scrolling_help_kr(void) {
    int baseline;
    float magnification;
    int choice;
    int y;
    if (g_vendor_menu_state_l00.mode == 2) {
        baseline = 16;
        magnification = 1.0f;
        VU1_setScissor(75, 355, (int)(g_pal_aspect_scale_l00 * 17.0f + 0.5f), (int)(g_pal_aspect_scale_l00 * 36.0f + 0.5f));
    } else {
        baseline = 60;
        magnification = 1.25f;
        VU1_setScissor(80, 432, (int)(g_pal_aspect_scale_l00 * 56.0f + 0.5f), (int)(g_pal_aspect_scale_l00 * 100.0f + 0.5f));
    }
    if ((int)strlen((char *)g_vendor_menu_state_l00.text) - g_vendor_menu_state_l00.text_scroll / 20 > 0)
        g_vendor_menu_state_l00.text_scroll = g_vendor_menu_state_l00.text_scroll + 2;
    else if (g_vendor_menu_state_l00.is_gadgetron == 0 && (unsigned int)(g_vendor_menu_state_l00.mode - 1) > 1) {
        choice = math_random_int_below(12);
        if (choice >= 6) shop_set_message_text((void *)GetLocalizedString(g_shop_help_string_id));
        else shop_set_message_text((void *)GetLocalizedString(g_shop_help_string_ids[choice]));
    }
    y = (int)((float)baseline * g_pal_aspect_scale_l00 + 0.5f);
    draw_large_text_edge_faded_kr((float)-g_vendor_menu_state_l00.text_scroll, (float)(g_is_pal_video ? y - 4 : y), 0xF0C070ULL, g_vendor_menu_state_l00.text, -1, magnification);
}
