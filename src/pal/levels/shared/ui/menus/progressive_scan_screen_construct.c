#include "common.h"
#include "enums/text_id_pal.h"
#include "structs/ui_pal.h"
#include "game/ui.h"
#include "game/text.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/camera.h"
#include "structs/ui.h"

/* Calls a helper with a pointer to the second 16-byte field of the record and returns the record pointer. */
char *progressive_scan_screen_construct_l00_pal(UiToggleScreen *object)
{
    prompt_bar_construct(&object->prompts.position);
    return object;
}

/* Tears down the prompt bar at +8 and returns the page object. */
char *widescreen_screen_construct_l00_pal(UiToggleScreen *object)
{
    prompt_bar_construct(&object->prompts.position);
    return object;
}

/* Tears down the prompt bar at +8 and returns the page object. */
char *camera_screen_construct_l00_pal(UiToggleScreen *object)
{
    prompt_bar_construct(&object->prompts.position);
    return object;
}

/* Tears down the prompt bar at +8 and returns the page object. */
char *helpdesk_screen_construct_l00_pal(UiToggleScreen *object)
{
    prompt_bar_construct(&object->prompts.position);
    return object;
}

extern volatile unsigned char g_toggle_option_a __attribute__((sda));
extern unsigned char g_subtitles_option __attribute__((sda));

/* Input handler for a two-option toggle page: moves the selection with the d-pad and flips the selected option flag on X. */
int helpdesk_screen_update_l00_pal(UiToggleScreen *page, int buttons)
{
    UiPromptBar *prompt_bar = &page->prompts;
    float *pos;
    int row;

    prompt_bar_update(prompt_bar);
    pos = page->position;
    prompt_bar_set_position(prompt_bar, pos[0], pos[1]);
    if (buttons & 0x1000) {
        snd_play_from_global_bank(3, 0, 0);
        row = page->selected;
        page->selected = (row + 1) % 2;
    } else if (buttons & 0x4000) {
        snd_play_from_global_bank(3, 0, 0);
        row = page->selected;
        page->selected = (row + 1) % 2;
    } else if (buttons & 0x40) {
        snd_play_from_global_bank(4, 0, 0);
        switch (page->selected) {
        case 0:
            g_toggle_option_a = g_toggle_option_a == 0;
            break;
        case 1:
            g_subtitles_option = g_subtitles_option == 0;
            break;
        }
    }
    return (buttons >> 6) & 1;
}

/* Tears down the prompt bar at +8 and returns the page object. */
char *subtitles_screen_construct_l00_pal(UiToggleScreen *object)
{
    prompt_bar_construct(&object->prompts.position);
    return object;
}

/* Tears down the prompt bar at +8 and returns the page object. */
char *controls_screen_construct_l00_pal(UiToggleScreen *object)
{
    prompt_bar_construct(&object->prompts.position);
    return object;
}

/* Tears down the prompt bar at +8 and returns the page object. */
char *vibration_screen_construct_l00_pal(UiToggleScreen *object)
{
    prompt_bar_construct(&object->prompts.position);
    return object;
}

extern void prompt_bar_set_texts_pal(void *, int, int, int);
extern void prompt_bar_update_pal(void *);
extern void prompt_bar_set_position_l00(void *, float, float);
extern unsigned char g_vibration_option __attribute__((sda));

/* vibration_screen_update_l00_pal, the PAL copy of vibration_screen_update_l00: the same C, with the child's three
   text_a ids set up first and the two object fields 0x30 further on. */
int vibration_screen_update_l00_pal(UiToggleScreen *object, int buttons)
{
    float *pos;
    char *child = &object->prompts.position;
    int text_a, text_b;

    text_a = GetLocalizedString(TEXT_CONTROLS);
    text_b = GetLocalizedString(TEXT_TOGGLE);
    prompt_bar_set_texts_pal(child, text_a, text_b, GetLocalizedString(TEXT_EXIT));
    prompt_bar_update_pal(child);
    pos = *(float **)((u8 *)object + 0x2DC);
    prompt_bar_set_position_l00(child, pos[0], pos[1]);

    if ((buttons & 0x40) && *(int *)((u8 *)object + 0x2D8) == 0) {
        int discarded = snd_play_from_global_bank(4, 0, 0);
        (void)discarded;
        g_vibration_option = (g_vibration_option < 1);
    }

    return (buttons >> 6) & 1;
}

/* Tears down the prompt bar at +8 and returns the page object. */
char *single_toggle_d_construct_l00_pal(UiToggleScreen *object)
{
    prompt_bar_construct(&object->prompts.position);
    return object;
}

/* single_toggle_d_update_l00_pal, the PAL copy of single_toggle_d_update_l00: the same C, with the child's three
   text_a ids set up first and the two object fields 0x30 further on. */
int single_toggle_d_update_l00_pal(UiToggleScreen *object, int buttons)
{
    float *pos;
    char *child = &object->prompts.position;
    int text_a, text_b;

    text_a = GetLocalizedString(TEXT_CONTROLS);
    text_b = GetLocalizedString(TEXT_TOGGLE);
    prompt_bar_set_texts_pal(child, text_a, text_b, GetLocalizedString(TEXT_EXIT));
    prompt_bar_update_pal(child);
    pos = *(float **)((u8 *)object + 0x2DC);
    prompt_bar_set_position_l00(child, pos[0], pos[1]);

    if ((buttons & 0x40) && *(int *)((u8 *)object + 0x2D8) == 0) {
        int discarded = snd_play_from_global_bank(4, 0, 0);
        (void)discarded;
        g_vibration_option = (g_vibration_option < 1);
    }

    return (buttons >> 6) & 1;
}

/* Tears down the prompt bar at +8 and returns the page object. */
char *single_toggle_e_construct_l00_pal(UiToggleScreen *object)
{
    prompt_bar_construct(&object->prompts.position);
    return object;
}

/* single_toggle_e_update_l00_pal, the PAL copy of single_toggle_e_update_l00: as single_toggle_d_update_l00_pal. */
int single_toggle_e_update_l00_pal(UiToggleScreen *object, int buttons)
{
    float *pos;
    char *child = &object->prompts.position;
    int text_a, text_b;

    text_a = GetLocalizedString(TEXT_CONTROLS);
    text_b = GetLocalizedString(TEXT_TOGGLE);
    prompt_bar_set_texts_pal(child, text_a, text_b, GetLocalizedString(TEXT_EXIT));
    prompt_bar_update_pal(child);
    pos = *(float **)((u8 *)object + 0x2DC);
    prompt_bar_set_position_l00(child, pos[0], pos[1]);

    if ((buttons & 0x40) && *(int *)((u8 *)object + 0x2D8) == 0) {
        int discarded = snd_play_from_global_bank(4, 0, 0);
        (void)discarded;
        g_vibration_option = (g_vibration_option < 1);
    }

    return (buttons >> 6) & 1;
}

extern void *prompt_bar_construct_pal(void *);
extern unsigned long long option_list_construct(void *);

/* Tears down the prompt bar and the text_b sub-object of the page and returns the page object. */
void *list_page_construct_l00_pal(UiListPage *object) {
    prompt_bar_construct_pal(&object->prompts.position);
    option_list_construct((u8 *)object + 0x2E0);
    return object;
}

/* Tears down the prompt bar and the text_b sub-object of the page and returns the page object. */
void *help_log_screen_construct_l00_pal(char *menu) {
    prompt_bar_construct_pal(menu + 0x8);
    label_construct_l00(menu + 0x2E0);
    return menu;
}

void help_log_screen_draw_l00_pal(char *p)
{
    prompt_bar_draw(p + 8);
}
