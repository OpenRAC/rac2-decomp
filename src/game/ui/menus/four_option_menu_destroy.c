#include "common.h"
#include "structs/ui.h"

extern int Ffb202470_FUN_0033AB50(char *p);

/* Cleans up the button prompt bar inside this menu and gives the menu back. */
char *helpdesk_screen_construct(UiToggleScreen *object)
{
    Ffb202470_FUN_0033AB50(&object->prompts);
    return object;
}

