#include "common.h"
#include "structs/menu.h"
#include "structs/ui.h"
#include "structs/pad.h"

typedef struct { char reserved00[0x1C4]; int flags; } MenuGameState;
typedef struct { short reserved00, key; int value; } MenuMessage;
extern PadState g_pad_state;
extern MenuSystem g_menu_system;
extern UiState *g_ui[] __attribute__((sda));
extern int menu_get_counter(void);
extern int menu_get_mode(void);
extern void menu_clear_counter(void);
extern void data_set_small_value_and_refresh(int, int);
extern int resident_tab_screen_update_alt(int);
extern char *tab_screen_get_selected_entry(void *);
extern void menu_start_action(int);
extern int g_popup_text_offset_x __attribute__((sda));
extern int g_popup_text_offset_y;
extern int g_popup_box_x __attribute__((sda));
extern int g_popup_box_y;
extern int g_popup_right_text_offset_x __attribute__((sda));
extern int g_popup_right_text_offset_y;
extern float g_menu_alpha_scale;
extern void SetupGifPaging(long);
extern void DoGifPaging(void);
extern void *image_table_find(int, int);
extern void gfx_draw_scaled_object(char *, int, float, float, float, float);
extern char *GetLocalizedString(int);
extern int text_draw_centered_small(long long, long long, long long, char *, long long);
extern void text_draw_right_aligned_small(long long, long long, long long, char *, long long);

/* Draws a small pop-up menu box with three layered title images and two lines of text with button hints. */
int moves_page_draw(void)
{
    SetupGifPaging(0);
    if (g_ui[0] != 0) {
        gfx_draw_scaled_object(image_table_find(g_ui[0]->images, 0x96), 0x60442D00,
                      (float)g_popup_box_x, (float)g_popup_box_y, g_menu_alpha_scale, 0.0f);
        gfx_draw_scaled_object(image_table_find(g_ui[0]->images, 0x97), 0x60241700,
                      (float)g_popup_box_x, (float)g_popup_box_y, g_menu_alpha_scale, 0.0f);
        gfx_draw_scaled_object(image_table_find(g_ui[0]->images, 0x98), 0x55F0C070,
                      (float)g_popup_box_x, (float)g_popup_box_y, g_menu_alpha_scale, 0.0f);
        text_draw_centered_small(g_popup_box_x + g_popup_text_offset_x, g_popup_box_y + g_popup_text_offset_y, 0x80F0F0F0,
                      GetLocalizedString(0x2D62), -1);
        text_draw_right_aligned_small(g_popup_box_x + g_popup_right_text_offset_x, g_popup_box_y + g_popup_right_text_offset_y, 0x80F0F0F0,
                      GetLocalizedString(0x2D4F), -1);
    }
    DoGifPaging();
    return 0;
}

/* Handles input for a pop-up menu: leaves at once if the game is in a special state, otherwise reports cancel or accept and sends the preview message. */
int options_page_update(void)
{
    MenuMessage message;
    int result = 0;
    MenuGameState *state;
    int flags;
    if (menu_get_counter() == 2 && menu_get_mode() == 9) {
        menu_clear_counter();
        data_set_small_value_and_refresh(-1, 0);
        return 1;
    }
    menu_clear_counter();
    state = (MenuGameState *)&g_pad_state;
    flags = state->flags;
    if (flags & PAD_TRIANGLE) {
        return menu_go_back();
    }
    if (flags & 0x900)
        result = 1;
    else {
        resident_tab_screen_update_alt(flags);
        if ((state->flags & 0x40) && g_ui[0] != 0) {
            char *data = tab_screen_get_selected_entry(&g_ui[0]->tab_screen);
            message.key = *(unsigned short *)(data + 8);
            message.value = *(int *)(data + 0xC);
            menu_start_action((int)&message);
        }
    }
    return result;
}
