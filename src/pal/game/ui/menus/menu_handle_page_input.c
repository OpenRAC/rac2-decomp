#include "include_asm.h"
#include "names.h"

typedef struct {
    char reserved00[0x14];
    char *source;
    int value;
    char reserved1c[0x118];
    int fallback;
} CallbackState;
extern CallbackState g_pause_menu_state;
extern int g_menu_input_flags;
extern int g_menu_input_flags;
extern int resident_two_toggle_b_update(int);

/* Handles input on a menu page: closes or refuses on cancel, otherwise passes the buttons on. */
int menu_handle_page_input_pal(void) {
    int result = 0;
    int flags = g_menu_input_flags;
    if (flags & 0x10) {
        int value = *(int *)(g_pause_menu_state.source + 0xE0);
        if (value != 0)
            g_pause_menu_state.value = value;
        else if (g_pause_menu_state.fallback == 0) {
            value = -1;
            goto return_value;
        }
        value = 0;
return_value:
        return value;
    }
    if (flags & 0x900)
        result = 1;
    else
        resident_two_toggle_b_update(flags);
    return result;
}

extern void SetupGifPaging(long);
extern void DoGifPaging(void);
extern void resident_two_toggle_b_draw(void);
void SetupGifPaging(long);
void DoGifPaging(void);
extern void SetupGifPaging(long arg0);
extern void SetupGifPaging(long param_1);

/* Draws a menu page between the GIF paging calls. */
int menu_page_draw_pal(void)
{
    SetupGifPaging(0);
    resident_two_toggle_b_draw();
    DoGifPaging();
    return 0;
}

