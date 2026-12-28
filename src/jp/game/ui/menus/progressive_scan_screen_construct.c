#include "common.h"
#include "structs/ui_kr.h"
#include "game/gameplay.h"
#include "game/particles.h"
#include "structs/menu_vtable.h"

/* Cleans up the button prompt bar inside this menu and gives the menu back. */
char *progressive_scan_screen_construct_jp(UiToggleScreen *object)
{
    prompt_bar_construct_jp(&object->prompts);
    return object;
}
