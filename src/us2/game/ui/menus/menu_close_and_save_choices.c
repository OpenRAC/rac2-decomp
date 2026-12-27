/* Two particles, and parts of the pause menu: its actions, the input of its pages and its closing. */
#include "common.h"
#include "structs/draw.h"
#include "structs/menu.h"
#include "structs/hero.h"
#include "structs/particle.h"
#include "structs/particles/slowing_fade_2.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/ui.h"
#include "game/save.h"
#include "structs/pad.h"
#include "structs/collision.h"
#include "globals/hud_group_size_entry.h"

/* ---- Particles ---- */


#define EQUIP_NOTHING 0x77

extern CollisionHit g_collision_hit;
extern int g_menu_choice_table[] __attribute__((sda)); /* what the hero had before the menu */
extern HudGroupSizeEntry *g_hud_group_size_table;
extern Moby *g_vram_frame_base __attribute__((sda));
extern void Hud_SendResidentBank(int bank, int base, int immediate);
extern void hud_unlink_bank_group(int bank);

/* Closes the menu after a short wait and saves any changed choices. */
void menu_close_and_save_choices_us2(void)
{
    int i, j;

    if (g_menu_system.update_count < 10) {
        return;
    }
    VU1_syncChain(CHAIN_END);
    VU1_initChain();
    if (g_menu_system.current) {
        for (i = 0; i < MENU_PANELS; i++) {
            MenuScreen *screen = g_menu_system.current->screens[i];

            if (screen && screen->leave) {
                screen->leave(screen, 0);
            }
        }
        g_menu_system.current = 0;
    }
    for (j = 0; j < 4; j++) {
        int before = g_menu_choice_table[j];
        int selected = g_menu_system.equipped[j];

        if (before != selected) {
            g_hero.pending_item[j] = selected ? selected : EQUIP_NOTHING;
        }
    }
    g_vram_frame_base = g_menu_system.saved_texture_start;
    /* The menu had used the memory of the HUD's pictures (assumed). */
    Hud_SendResidentBank(0, g_hud_group_size_table->bank_bases[0], 0);
    hud_unlink_bank_group(2);
    if (g_hud_group_size_table->bank_bases[3]) {
        hud_unlink_bank_group(3);
    }
    if (g_hud_group_size_table->bank_bases[4]) {
        hud_unlink_bank_group(4);
    }
    level_forward_value_b_us2(360);
    level_forward_value(180);
    g_menu_system.state = MENU_IS_CLOSING;
    g_menu_system.page_frames = 0;
    g_menu_system.timer = 2;
    ((CollisionHit *)&g_collision_hit)->flags &= 0x7FFFFFFF;
    VU1_sendChain();
    VU1_syncChain(CHAIN_END);
}
