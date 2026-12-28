#include "common.h"
#include "structs/ui.h"
#include "game/text.h"
#include "game/ui.h"
#include "game/gameplay.h"
#include "game/particles.h"

extern void *prompt_bar_construct_kr(void *);

/* Cleans up the one-switch option menu. */
char *subtitles_screen_construct_kr(UiToggleScreen *object)
{
    prompt_bar_construct_kr(&object->prompts);
    return object;
}

/* Cleans up a one-switch option menu. */
char *controls_screen_construct_kr(UiToggleScreen *object)
{
    prompt_bar_construct_kr(&object->prompts);
    return object;
}

/* Cleans up the two-switch option menu. */
char *vibration_screen_construct_kr(UiToggleScreen *object)
{
    prompt_bar_construct_kr(&object->prompts);
    return object;
}

/* Cleans up a one-switch option menu. */
char *single_toggle_d_construct_kr(UiToggleScreen *object)
{
    prompt_bar_construct_kr(&object->prompts);
    return object;
}

/* Cleans up a one-switch option menu. */
char *single_toggle_e_construct_kr(UiToggleScreen *object)
{
    prompt_bar_construct_kr(&object->prompts);
    return object;
}
