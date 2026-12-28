#include "common.h"
#include "enums/progress_flag.h"
#include "structs/pad.h"
#include "structs/menu.h"
#include "structs/ui_kr.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "globals/player_stats.h"

extern int g_menu_toggle_option __attribute__((sda));

extern int g_special_items_unlock_flag __asm__("D_001AA438__gp") __attribute__((section(".sdata")));
extern unsigned char g_special_item_collected_flags __asm__("D_001ABA30__gp") __attribute__((section(".sdata")));

/* Handles menu input for the page: closes on cancel, and on confirm toggles between two display states. */
int first_person_page_update_kr(void)
{
    int result = 0;
    int flags = g_pad_state.pressed_unmasked;
    if (flags & 0x10) {
        return menu_go_back();
    }
    if (flags & 0x900)
        result = 1;
    else if (flags & (PAD_CROSS | PAD_CIRCLE)) {
        snd_play_from_global_bank(4, 0, 0);
        switch (g_menu_toggle_option) {
        default:
            g_menu_toggle_option = 0;
            g_hero.item_mode = 0;
            g_hero.item_mode_blend = 0;
            break;
        case 0:
            g_menu_toggle_option = 1;
            vec_scale_to_length(((float *)g_hero.view_dir), &g_hero, 1.0f);
            break;
        }
    }
    return result;
}
