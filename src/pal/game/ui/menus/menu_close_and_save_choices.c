#include "common.h"
#include "structs/draw.h"
#include "structs/hero.h"
#include "structs/menu.h"
#include "game/render.h"
#include "game/save.h"
#include "structs/hud.h"
#include "structs/collision.h"
#include "game/gameplay.h"
#include "game/ui.h"

extern MenuSystem g_menu_system;
typedef struct { char pad[0xEC]; char *children[14]; } CallbackGroup;
extern CollisionHit g_collision_hit;
extern int g_menu_choice_table[] __attribute__((sda));
extern HudFileHeader *g_hud_group_size_table;
extern Moby *g_vram_frame_base __attribute__((sda));
extern void level_forward_value_b_pal(int);

/* Closes the pause menu after its fade: runs the widget close callbacks, saves changed weapon choices to the hero state and returns the menu to its idle mode (PAL). */
void menu_close_and_save_choices_pal(void)
{
    int i, j;

    if (g_menu_system.update_count < 10)
        return;
    VU1_syncChain(CHAIN_END);
    VU1_initChain();
    if (g_menu_system.current) {
        for (i = 0; i < MENU_PANELS; i++) {
            char *screen = ((CallbackGroup *)g_menu_system.current)->children[i];
            if (screen && *(void (**)(char *, int))(screen + 12))
                (*(void (**)(char *, int))(screen + 12))(screen, 0);
        }
        g_menu_system.current = 0;
    }
    for (j = 0; j < 4; j++) {
        int old = g_menu_choice_table[j];
        int selected = g_menu_system.equipped[j];
        if (old != selected)
            g_hero.pending_item[j] = selected ? selected : 0x77;
    }
    g_vram_frame_base = g_menu_system.saved_texture_start;
    Hud_SendResidentBank(0, g_hud_group_size_table->bank_address[0], 0);
    hud_unlink_bank_group(2);
    if (g_hud_group_size_table->bank_address[3])
        hud_unlink_bank_group(3);
    if (g_hud_group_size_table->bank_address[4])
        hud_unlink_bank_group(4);
    level_forward_value_b_pal(300);
    level_forward_value(150);
    g_menu_system.state = MENU_IS_CLOSING;
    g_menu_system.page_frames = 0;
    g_menu_system.timer = 2;
    g_collision_hit.flags &= 0x7FFFFFFF;
    VU1_sendChain();
    VU1_syncChain(CHAIN_END);
}
