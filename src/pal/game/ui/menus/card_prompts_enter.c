#include "common.h"
#include "enums/text_id_pal.h"
#include "enums/save_screen.h"
#include "structs/menu.h"
#include "structs/ui_pal.h"
#include "structs/pad.h"
#include "game/text.h"
#include "game/gameplay.h"

extern UiState *g_ui;
extern int g_popup_hidden_menu_key __attribute__((sda));
extern int g_popup_shown_menu_key __attribute__((sda));
extern void popup_init_texts_hidden_pal(char *);
extern void popup_init_texts_shown_pal(char *);

/* Sets up the popup texts as hidden or shown, depending on which page asked (PAL). */
int card_prompts_enter_pal(char *key)
{
    if (g_ui != 0) {
        if (key == (char *)&g_popup_hidden_menu_key)
            popup_init_texts_hidden_pal(&g_ui->popup);
        else if (key == (char *)&g_popup_shown_menu_key)
            popup_init_texts_shown_pal(&g_ui->popup);
    }
    return 0;
}

extern int g_save_menu_flags;
extern int g_save_menu_screen;
extern char *g_ui_l00 __attribute__((sda));
extern int resident_list_menu_set_selection(int);
extern int list_menu_selected_row_address_pal(char *);
extern void menu_start_action_pal(void *);

/* Handles input for the save menu page: confirms or closes, passes buttons on, and starts the selected entry action on X (PAL). */
int title_page_update_pal(void)
{
    int result = 0;
    PadState *state = &g_pad_state;
    int flags;
    g_save_menu_flags = (g_save_menu_flags | SAVE_FLAG_SAVE_PAGE) & ~SAVE_FLAG_LOAD_PAGE;
    flags = state->pressed_unmasked;
    if (flags & 0x10) {
        return menu_go_back();
    }
    if (flags & 0x900) result = 1;
    else {
        resident_list_menu_set_selection(flags);
        if (((int)state->pressed_unmasked & 0x40) && g_ui_l00) {
            char *entry = (char *)list_menu_selected_row_address_pal(g_ui_l00 + 0x3EA78);
            struct { short unused; short id; int value; } request;
            request.id = *(unsigned short *)(entry + 8);
            request.value = *(int *)(entry + 0xC);
            if ((g_save_menu_screen == SAVE_SCREEN_ASK_FORMAT || g_save_menu_screen == SAVE_SCREEN_ASK_CREATE) && request.id == 5) {
                g_save_menu_screen = SAVE_SCREEN_NO_SAVE_FILE;
                g_save_menu_flags &= ~SAVE_FLAG_SAVE_PAGE;
            }
            menu_start_action_pal(&request);
        }
    }
    return result;
}

/* options_page_draw_pal, the PAL copy of options_page_draw: a centred text draw at y = 329 less a word
   reached through $gp (-G8), with text id 0xB60 where USA draws 0x2D4F at a scaled y. */
extern int g_ui_y_offset __attribute__((sda));
extern void SetupGifPaging(long);
extern void menu_draw_tab_screen_2_pal(void);

int options_page_draw_pal(void)
{
    int y;

    SetupGifPaging(0);
    menu_draw_tab_screen_2_pal();
    y = 329 - g_ui_y_offset;
    text_draw_right_aligned_small(0x1C7, y, 0x80F0F0F0ULL, (unsigned char *)GetLocalizedString(TEXT_EXIT), -1);
    DoGifPaging();
    return 0;
}
