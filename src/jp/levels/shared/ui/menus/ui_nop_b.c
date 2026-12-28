#include "common.h"
#include "structs/ui.h"
#include "game/ui.h"
#include "game/audio.h"

extern void *prompt_bar_construct_jp(void *);
extern void prompt_bar_set_texts_enabled_jp(void *bar, int enabled);

/* Does nothing. */
void ui_nop_c_l00_jp(void)
{
}

/* Forward owner+8 and the supplied signed word to the measured two-argument setter. */
void popup_set_box_value_l00_jp(unsigned char *owner, int value)
{
    prompt_bar_set_texts_enabled_jp(owner + 8, value);
}

/* Calls a helper with a pointer to the second 16-byte field of the record and returns the record pointer. */
char *progressive_scan_screen_construct_l00_jp(UiToggleScreen *object)
{
    prompt_bar_construct_jp(&object->prompts.position);
    return object;
}

/* Calls a helper with a pointer to the second 16-byte field of the record and returns the record pointer. */
char *widescreen_screen_construct_l00_jp(UiToggleScreen *object)
{
    prompt_bar_construct_jp(&object->prompts.position);
    return object;
}

/* Calls a helper with a pointer to the second 16-byte field of the record and returns the record pointer. */
char *camera_screen_construct_l00_jp(UiToggleScreen *object)
{
    prompt_bar_construct_jp(&object->prompts.position);
    return object;
}

/* Calls a helper with a pointer to the second 16-byte field of the record and returns the record pointer. */
char *helpdesk_screen_construct_l00_jp(UiToggleScreen *object)
{
    prompt_bar_construct_jp(&object->prompts.position);
    return object;
}

/* Calls a helper with a pointer to the second 16-byte field of the record and returns the record pointer. */
char *subtitles_screen_construct_l00_jp(UiToggleScreen *object)
{
    prompt_bar_construct_jp(&object->prompts.position);
    return object;
}

/* Calls a helper with a pointer to the second 16-byte field of the record and returns the record pointer. */
char *controls_screen_construct_l00_jp(UiToggleScreen *object)
{
    prompt_bar_construct_jp(&object->prompts.position);
    return object;
}

/* Calls a helper with a pointer to the second 16-byte field of the record and returns the record pointer. */
char *vibration_screen_construct_l00_jp(UiToggleScreen *object)
{
    prompt_bar_construct_jp(&object->prompts.position);
    return object;
}
