#include "common.h"
#include "structs/ui.h"
#include "game/gameplay.h"

/* Cleans up the button prompt bar inside this menu and gives the menu back. */
char *helpdesk_screen_construct_kr(UiToggleScreen *object)
{
    prompt_bar_construct_kr(&object->prompts);
    return object;
}
