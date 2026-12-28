#include "common.h"
#include "structs/ui.h"
#include "game/text.h"
#include "game/ui.h"
#include "game/gameplay.h"

extern void *prompt_bar_construct_jp(void *);

/* Cleans up the button prompt bar inside the screen-adjust menu and gives the menu back. */
char *widescreen_screen_construct_jp(UiToggleScreen *object)
{
    prompt_bar_construct_jp(&object->prompts);
    return object;
}

/* Cleans up the button prompt bar inside the on/off option menu and gives the menu back. */
char *camera_screen_construct_jp(UiToggleScreen *object)
{
    prompt_bar_construct_jp(&object->prompts);
    return object;
}
