/* Adapted from RAC1 draw_prompt_box, src/game/pause.c at 8bbc6b38
 * (GPL-3.0), retaining its Lombyte-derived menu/font source provenance.
 * RAC2 adds inset bounds, the corner-color cache and the backdrop draw. */
#include "common.h"
#include "enums/text_id.h"
#include "structs/menu.h"
#include "structs/gs_packet.h"
#include "game/render.h"
#include "game/text.h"
#include "game/gameplay.h"
#include "globals/d001abb80_gp.h"

typedef struct { short s[12]; } PromptTextBox;
typedef struct { int words[4]; } PromptCornerColors;
typedef struct {
    char reserved00[0x18];
    int left, top, width, height;
} PromptMenuPrefix;
extern unsigned char g_prompt_box_text[];
extern int g_prompt_box_initialized SDATA(D_001B1E10) __attribute__((sda));
extern int g_menu_panel_fill_color SDATA(D_001AA43C) __attribute__((sda));
extern PromptCornerColors g_prompt_corner_colors[] SDATA(D_001B1E00) __attribute__((sda));
/* Measured 16-byte record view of externally owned bounds storage. Its
 * complete allocation is unknown, so both views remain incompletely bounded.
 * Retail reads left through GP and the other three fields absolutely. */
extern D001abb80Gp g_prompt_bounds_table[] MACRO_ADDR;
extern D001abb80Gp g_prompt_bounds_table_gp[] SDATA(D_001ABB80) __attribute__((sda));
extern void SetupGifPaging(int);

/* Draws the prompt box over the menu area: the text with a shadow, a border, and a bright copy on top. */
int save_question_draw(PromptMenuPrefix *menu)
{
    unsigned char *text;
    int kind;
    VU1_addGSregister(GS_REG_ALPHA, GS_BLEND_MIX);
    VU1_addGSregister(GS_REG_TEST, GS_TEST_ALPHA(4) | GS_DEPTH_OFF);
    SetupGifPaging(0);
    text = g_prompt_box_text;
    kind = g_menu_system.question;
    switch (kind) {
    case 0:
    case 1:
    case 2:
        text = (unsigned char *)GetLocalizedString(TEXT_OVERWRITE_SAVE_QUESTION);
        break;
    case 3:
        text = (unsigned char *)GetLocalizedString(TEXT_SAVING);
        break;
    }
    {
        PromptTextBox box = {{menu->top, menu->top + menu->height + 1,
                              menu->left, menu->left + menu->width + 1,
                              (menu->left + menu->width) >> 1, menu->top + 5,
                              menu->width - 5, menu->height - 5, 16, 5}};
        if (!g_prompt_box_initialized) {
            g_prompt_box_initialized = 1;
            g_prompt_corner_colors[0] = (PromptCornerColors){{g_menu_panel_fill_color, g_menu_panel_fill_color, g_menu_panel_fill_color, g_menu_panel_fill_color}};
        }
        text_draw_window_medium((unsigned short *)&box, 0x80000000UL, text, -1);
        box.s[5] = (menu->height - box.s[7]) >> 1;
        box.s[9] ^= 4;
        text_draw_window_medium((unsigned short *)&box, 0x80000000UL, text, -1);
        {
            int top = g_prompt_bounds_table[0].top;
            int bottom = g_prompt_bounds_table[0].bottom;
            int right = g_prompt_bounds_table[0].right;
            gfx_draw_screen_rectangle(g_prompt_bounds_table_gp[0].left, top, right, bottom, 0, g_prompt_corner_colors);
        }
        box.s[0]--;
        box.s[1]--;
        box.s[2]--;
        box.s[3]--;
        box.s[4]--;
        box.s[5]--;
        text_draw_window_medium((unsigned short *)&box, 0x80F0F0F0UL, text, -1);
    }
    DoGifPaging();
    return 2;
}
