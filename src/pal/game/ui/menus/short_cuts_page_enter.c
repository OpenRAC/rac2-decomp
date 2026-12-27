#include "common.h"
#include "enums/progress_flag.h"
#include "structs/ui_pal.h"
#include "globals/player_stats.h"

extern PlayerStats g_player_stats __attribute__((sda));
extern unsigned char g_language_settings[] __attribute__((sda));
extern UiState *g_ui[] __attribute__((sda));
extern int g_current_map_index __attribute__((sda));
extern unsigned char g_special_items_flag;
extern unsigned char g_game_flag_table[];
extern int g_special_items_unlock_flag __asm__("D_001AA438__gp") __attribute__((section(".sdata")));
extern unsigned char g_special_item_collected_flags __asm__("D_001ABA30__gp") __attribute__((section(".sdata")));
extern unsigned char g_special_item_collected_b[] __attribute__((sda));
extern unsigned char g_special_item_collected_c[] __attribute__((sda));
extern unsigned char g_special_item_collected_d[] __attribute__((sda));
extern unsigned char g_special_item_collected_e[] __attribute__((sda));
extern unsigned char g_special_item_collected_f[] __attribute__((sda));
extern unsigned char g_special_item_collected_g[] __attribute__((sda));
extern unsigned char g_special_item_collected_h[] __attribute__((sda));

/* short_cuts_page_enter_pal, the PAL copy of short_cuts_page_enter: the same C, with the last flag also requiring g_current_map_index > 0. */
int short_cuts_page_enter_pal(void)
{
    if (g_ui[0] != 0 && ((unsigned char *)&g_player_stats)[0xA] != 0) {
        if (g_language_settings[0x3A] != 0 && g_special_items_flag != 0)
            g_special_item_collected_flags = 1;
        if (g_language_settings[0x3C] != 0 && (g_game_flag_table[PROGRESS_BARLOW_RACES_WON] != 0 || g_game_flag_table[PROGRESS_BARLOW_RACES_RIDDEN] != 0))
            g_special_item_collected_b[0] = 1;
        if (g_language_settings[0x43] != 0 && (g_game_flag_table[PROGRESS_JOBA_RACES_WON] != 0 || g_game_flag_table[PROGRESS_JOBA_RACES_RIDDEN] != 0))
            g_special_item_collected_c[0] = 1;
        if (g_language_settings[0x43] != 0 && g_game_flag_table[PROGRESS_JOBA_CHALLENGES] != 0)
            g_special_item_collected_d[0] = 1;
        if (g_language_settings[0x52] != 0)
            g_special_item_collected_e[0] = 1;
        if (g_language_settings[0x4E] != 0)
            g_special_item_collected_f[0] = 1;
        if (g_language_settings[0x4F] != 0)
            g_special_item_collected_g[0] = 1;
        if (g_special_items_unlock_flag != 0 && g_current_map_index > 0)
            g_special_item_collected_h[0] = 1;
    }
    return 0;
}
