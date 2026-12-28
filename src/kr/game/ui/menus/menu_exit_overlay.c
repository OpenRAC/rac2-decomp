#include "common.h"
#include "structs/hero.h"
#include "game/gameplay.h"
#include "game/save.h"

void menu_exit_overlay_kr(void)
{
    pad_clear_port_state();
    g_hero.move_lock_timer = 10;
    game_mode_end(0, 0);
}
