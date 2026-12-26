#include "common.h"
#include "structs/menu.h"
#include "structs/ui_us2.h"
#include "structs/pad.h"

extern void SetupGifPaging(long);
extern void DoGifPaging(void);
void SetupGifPaging(long);
void DoGifPaging(void);
extern void SetupGifPaging(long arg0);
extern void SetupGifPaging(long param_1);
extern void resident_small_list_menu_draw_rows_alt(void);

/* Draws a second kind of menu page between the start and end of screen drawing. */
int title_page_draw_us2(void) {
    SetupGifPaging(0);
    resident_small_list_menu_draw_rows_alt();
    DoGifPaging();
    return 0;
}

extern UiState *g_ui[] __attribute__((sda));
extern void menu_set_value(char *, int);
extern void small_list_menu_set_rows(char *, char *);
extern char g_title_rows[];

/* Sets up the text of a menu page when the menu data is loaded. */
int title_page_enter_us2(void)
{
    if (g_ui[0] != 0) {
        menu_set_value(&g_ui[0]->small_list_menu, 1);
        small_list_menu_set_rows(&g_ui[0]->small_list_menu, g_title_rows);
    }
    return 0;
}

extern PadState g_pad_state;
extern int resident_list_menu_update_alt(int);
extern int list_menu_get_selected_record(unsigned char *);
extern void menu_start_action(int);

/* Reads the buttons on a menu page: cancel goes back, other keys close it, and confirm sends the chosen entry to the menu request handler. */
int title_options_page_update_us2(void)
{
    int result = 0;
    int *state = (int *)&g_pad_state;
    int flags = state[0x1C4 / 4];
    if (flags & PAD_TRIANGLE) {
        return menu_go_back();
    }
    if (flags & 0x900)
        result = 1;
    else {
        resident_list_menu_update_alt(flags);
        if ((state[0x1C4 / 4] & 0x40) && g_ui[0]) {
            char *entry = (char *)list_menu_get_selected_record(&g_ui[0]->list_menu);
            struct { short unused; unsigned short id; int value; } request;
            request.id = *(unsigned short *)(entry + 8);
            request.value = *(int *)(entry + 0xC);
            menu_start_action((int)&request);
        }
    }
    return result;
}

