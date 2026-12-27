#include "common.h"

typedef struct { unsigned char value; } ResidentFlag;
extern ResidentFlag g_visited_oozla;
extern ResidentFlag g_visited_maktar_nebula;
extern ResidentFlag g_visited_endako;
extern ResidentFlag g_visited_barlow;
extern ResidentFlag g_visited_notak;
extern short g_unlock_icon_state_a;
extern short g_unlock_icon_state_b;
extern short g_unlock_icon_state_c;
extern short g_unlock_icon_state_d;
extern short g_unlock_icon_state_e;

/* Updates five menu icon values from five unlock flags: each becomes 3 when unlocked and 0 when not. */
void menu_refresh_unlock_icon_states(void)
{
    g_unlock_icon_state_a = g_visited_oozla.value ? 3 : 0;
    g_unlock_icon_state_b = g_visited_maktar_nebula.value ? 3 : 0;
    g_unlock_icon_state_c = g_visited_endako.value ? 3 : 0;
    g_unlock_icon_state_d = g_visited_barlow.value ? 3 : 0;
    g_unlock_icon_state_e = g_visited_notak.value ? 3 : 0;
}
