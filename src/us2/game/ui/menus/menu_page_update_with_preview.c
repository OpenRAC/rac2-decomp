#include "common.h"
#include "structs/menu.h"
#include "structs/ui_us2.h"
#include "structs/pad.h"

extern PadState g_pad_state;
extern UiState *g_ui __attribute__((sda));
extern int resident_list_page_update(int);
extern int list_page_get_selected_record(int);
extern void menu_start_action(int);

/* Handles button input for a menu page and, if the preview button is pressed, sends the selected entry as a menu message. (USA v2.00) */
int old_options_page_update_us2(void)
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
        resident_list_page_update(flags);
        if ((state[0x1C4 / 4] & 0x40) && g_ui) {
            char *entry = (char *)list_page_get_selected_record(&g_ui->list_page);
            struct { short unused; unsigned short id; int value; } request;
            request.id = *(unsigned short *)(entry + 8);
            request.value = *(int *)(entry + 0xC);
            menu_start_action((int)&request);
        }
    }
    return result;
}

extern void SetupGifPaging(long);
extern void DoGifPaging(void);
void SetupGifPaging(long);
void DoGifPaging(void);
extern void SetupGifPaging(long arg0);
extern void SetupGifPaging(long param_1);
extern void resident_list_page_draw(void);

/* Candidate function: FUN_002d3390 */
/* Draws one menu page by calling its page-specific draw routine between the common start and end of menu drawing. (USA v2.00) */
unsigned long long old_options_page_draw_us2(void)
{
    SetupGifPaging(0);
    resident_list_page_draw();
    DoGifPaging();
    return 0;
}

extern void resident_item_list_screen_draw(void);

/* Draws one menu page by calling its page-specific draw routine between the common start and end of menu drawing. (USA v2.00) */
int item_help_page_draw_us2(void) {
    SetupGifPaging(0);
    resident_item_list_screen_draw();
    DoGifPaging();
    return 0;
}

