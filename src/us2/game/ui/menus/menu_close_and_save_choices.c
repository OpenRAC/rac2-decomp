#include "include_asm.h"
#include "names.h"
#include "structs/menu.h"

typedef struct {
    char reserved_000[0x1248];
    int value_1248;
    char reserved_124C[0x107C];
    int value_22C8;
} GameState;
extern GameState g_hero;
typedef struct { char pad[0x22C8]; int choices[4]; } SavedChoices;
typedef struct { char pad[0x10]; unsigned int flags; } Flags;
typedef struct {
    char pad[0x14];
    int a[8];
    int b[16];
    int c[8];
} GroupTable;
extern char g_collision_hit[];
extern int g_menu_choice_table[] __attribute__((sda));
extern GroupTable *g_hud_group_size_table;
extern int g_vram_frame_base __attribute__((sda));
extern void gfx_wait_for_dma_status_bits(int);
extern void gfx_reset_packet_buffer(void);
extern void Hud_SendResidentBank(int, int, int);
extern void hud_unlink_bank_group(int);
extern void level_forward_value_b_us2(int);
extern void level_forward_value(int);
extern void SubmitBufferedDmaChain(void);

/* Closes the menu after a short wait and saves any changed choices. */
void menu_close_and_save_choices_us2(void)
{
    int i, j;

    if (g_menu_system.update_count < 10)
        return;
    gfx_wait_for_dma_status_bits(1);
    gfx_reset_packet_buffer();
    if (g_menu_system.current) {
        for (i = 0; i < MENU_PANELS; i++) {
            MenuScreen *screen = g_menu_system.current->screens[i];
            if (screen && screen->leave)
                screen->leave(screen, 0);
        }
        g_menu_system.current = 0;
    }
    for (j = 0; j < 4; j++) {
        int old = g_menu_choice_table[j];
        int selected = g_menu_system.equipped[j];
        if (old != selected)
            ((SavedChoices *)&g_hero)->choices[j] = selected ? selected : 0x77;
    }
    g_vram_frame_base = g_menu_system.saved_texture_start;
    Hud_SendResidentBank(0, g_hud_group_size_table->c[0], 0);
    hud_unlink_bank_group(2);
    if (g_hud_group_size_table->c[3])
        hud_unlink_bank_group(3);
    if (g_hud_group_size_table->c[4])
        hud_unlink_bank_group(4);
    level_forward_value_b_us2(360);
    level_forward_value(180);
    g_menu_system.state = MENU_IS_CLOSING;
    g_menu_system.page_frames = 0;
    g_menu_system.timer = 2;
    ((Flags *)g_collision_hit)->flags &= 0x7FFFFFFF;
    SubmitBufferedDmaChain();
    gfx_wait_for_dma_status_bits(1);
}
