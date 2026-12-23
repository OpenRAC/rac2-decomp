#include "include_asm.h"
#include "names.h"

typedef struct {
    char reserved_000[0x1248];
    int value_1248;
    char reserved_124C[0x107C];
    int value_22C8;
} GameState;
extern GameState g_hero_state;
typedef struct {
    int mode, pad4, value;
    int padC[2];
    char *source;
    char *destination;
    int state;
} MenuState_2CBAE0;
extern MenuState_2CBAE0 g_pause_menu_state;
typedef struct {
    int state;
    int field4;
    char pad08[0xC];
    char *object;
    char pad18[0xC];
    int mode;
    int value;
    char pad2C[0x14];
    int choices[4];
    char pad50[0xD0];
    int frames;
} MenuState;
typedef struct { char pad[0x22C8]; int choices[4]; } SavedChoices;
typedef struct { char pad[0x10]; unsigned int flags; } Flags;
typedef struct { char pad[0xEC]; char *children[14]; } CallbackGroup;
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
extern void level_forward_value_b_pal(int);
extern void level_forward_value(int);
extern void SubmitBufferedDmaChain(void);

/* Closes the pause menu after its fade: runs the widget close callbacks, saves changed weapon choices to the hero state and returns the menu to its idle mode (PAL). */
void menu_close_and_save_choices_pal(void)
{
    int i, j;

    if (((MenuState *)&g_pause_menu_state)->frames < 10)
        return;
    gfx_wait_for_dma_status_bits(1);
    gfx_reset_packet_buffer();
    if (((MenuState *)&g_pause_menu_state)->object) {
        for (i = 0; i < 14; i++) {
            char *obj = ((CallbackGroup *)((MenuState *)&g_pause_menu_state)->object)->children[i];
            if (obj && *(void (**)(char *, int))(obj + 12))
                (*(void (**)(char *, int))(obj + 12))(obj, 0);
        }
        ((MenuState *)&g_pause_menu_state)->object = 0;
    }
    for (j = 0; j < 4; j++) {
        int old = g_menu_choice_table[j];
        int selected = ((MenuState *)&g_pause_menu_state)->choices[j];
        if (old != selected)
            ((SavedChoices *)&g_hero_state)->choices[j] = selected ? selected : 0x77;
    }
    g_vram_frame_base = ((MenuState *)&g_pause_menu_state)->value;
    Hud_SendResidentBank(0, g_hud_group_size_table->c[0], 0);
    hud_unlink_bank_group(2);
    if (g_hud_group_size_table->c[3])
        hud_unlink_bank_group(3);
    if (g_hud_group_size_table->c[4])
        hud_unlink_bank_group(4);
    level_forward_value_b_pal(300);
    level_forward_value(150);
    ((MenuState *)&g_pause_menu_state)->state = 5;
    ((MenuState *)&g_pause_menu_state)->field4 = 0;
    ((MenuState *)&g_pause_menu_state)->mode = 2;
    ((Flags *)g_collision_hit)->flags &= 0x7FFFFFFF;
    SubmitBufferedDmaChain();
    gfx_wait_for_dma_status_bits(1);
}
