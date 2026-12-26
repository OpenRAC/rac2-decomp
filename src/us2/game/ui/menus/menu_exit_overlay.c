#include "common.h"
#include "structs/hero.h"
#include "game/gameplay.h"
#include "game/save.h"

/* menu_exit_overlay_us2: v2.00's own exit helper of the menu overlay: refresh, set *(short *)g_hero.move_lock_timer to 10, pop the state. */

void menu_exit_overlay_us2(void)
{
    pad_clear_port_state();
    g_hero.move_lock_timer = 10;
    request_end_slot(0, 0);
}
