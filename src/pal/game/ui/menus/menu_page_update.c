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
extern int resident_two_toggle_a_update(int);

/* Handles input on the first menu page: closes or refuses on cancel, otherwise passes the buttons on. */
int menu_page_update_pal(void) {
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
        resident_two_toggle_a_update(flags);
    return result;
}

extern void SetupGifPaging(long);
extern void DoGifPaging(void);
void SetupGifPaging(long);
void DoGifPaging(void);
extern void SetupGifPaging(long arg0);
extern void resident_two_toggle_a_draw(void);
extern void SetupGifPaging(long param_1);

/* Draws the third menu page between the GIF paging calls. */
unsigned long long menu_page_draw_3_pal(void)
{
    SetupGifPaging(0);
    resident_two_toggle_a_draw();
    DoGifPaging();
    return 0;
}

extern int resident_single_toggle_a_update(int);

/* Handles input on the second menu page: closes or refuses on cancel, otherwise passes the buttons on. */
int menu_page_update_2_pal(void) {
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
        resident_single_toggle_a_update(flags);
    return result;
}

extern void resident_single_toggle_a_draw(void);

/* Draws the fourth menu page between the GIF paging calls. */
int menu_page_draw_4_pal(void) {
    SetupGifPaging(0);
    resident_single_toggle_a_draw();
    DoGifPaging();
    return 0;
}

extern int resident_single_toggle_c_update(int);

/* Handles input on the third menu page: closes or refuses on cancel, otherwise passes the buttons on. */
int menu_page_update_3_pal(void) {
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
        resident_single_toggle_c_update(flags);
    return result;
}

extern void resident_single_toggle_c_draw(void);

/* Draws the fifth menu page between the GIF paging calls. */
int menu_page_draw_5_pal(void) {
    SetupGifPaging(0);
    resident_single_toggle_c_draw();
    DoGifPaging();
    return 0;
}

extern int resident_audio_menu_update(int);

/* Handles input on the fourth menu page: closes or refuses on cancel, otherwise passes the buttons on. */
int menu_page_update_4_pal(void) {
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
        resident_audio_menu_update(flags);
    return result;
}

extern void resident_audio_menu_draw(void);

/* Draws the sixth menu page between the GIF paging calls. */
int menu_page_draw_6_pal(void) {
    SetupGifPaging(0);
    resident_audio_menu_draw();
    DoGifPaging();
    return 0;
}

