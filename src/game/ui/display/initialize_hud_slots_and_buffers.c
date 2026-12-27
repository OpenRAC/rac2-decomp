#include "common.h"
#include "structs/hud.h"
#include "game/ui.h"
#include "game/math.h"
#include "game/weapons.h"

extern HudElement g_hud_elements[13];
extern int g_hud_state;
extern int g_hud_keep_all_visible;
extern char *g_moby_context_first;
extern char *g_moby_context_third;
extern int g_moby_context_fourth;
extern char g_hud_source_file_name[];
extern char *g_moby_context_second __attribute__((sda));
extern void hud_reset_bolt_counter_display(void);

/* Clears the thirteen HUD slots and lazily allocates their drawing buffers. */
void InitializeHudSlotsAndBuffers(void)
{
    int *cursor = (int *)g_hud_elements;
    int *slotWords;
    int i = 0;

    g_hud_state = 0;
    g_hud_keep_all_visible = 0;
    do {
        slotWords = cursor + 9;
        slotWords[16] = -1;
        slotWords[-1] = 0x10000;
        hud_set_slot_contents(i, 0xffff, 0, 0, 0, 0, 1);
        i++;
        slotWords[22] = 0;
        slotWords[18] = -6;
        slotWords[-8] = 0;
        slotWords[0] = 0;
        cursor = slotWords + 27;
    } while (i < 13);
    if (g_moby_context_first == 0) {
        char *sourceFile = g_hud_source_file_name;
        g_moby_context_first = hud_alloc_mem(0x2800, 0, sourceFile, 0x2AB);
        g_moby_context_fourth = (int)hud_alloc_mem(0x1400, 0, sourceFile, 0x2AC);
    }
    g_moby_context_third = g_moby_context_first + 0x2800;
    g_moby_context_second = g_moby_context_first;
    FastMemZero16(g_moby_context_first, 0x2800);
    *((unsigned char *)g_moby_context_first + 0x20) = 0xFF;
    weapon_menu_init_slots();
    hud_reset_bolt_counter_display();
}
