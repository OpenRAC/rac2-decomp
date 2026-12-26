#include "common.h"
#include "structs/menu.h"
#include "structs/ui.h"
#include "structs/hero.h"



extern void SetupGifPaging(long);

extern void DoGifPaging(void);

extern void resident_item_screen_draw(void);

extern void SetupGifPaging(long arg0);

extern void SetupGifPaging(long param_1);

extern int F750245c6_D_001A7340 __attribute__((sda));

extern void F750245c6_FUN_0028FC48(int a, int b, int c, int d, char *e, int f);

extern UiState *g_ui[] __attribute__((sda));

extern void tab_screen_set_enabled(void *, int);

extern void tab_screen_set_tables(char *, char *, char *, char *);

extern void tab_screen_switch_tab(char *, int);

extern char g_help_rows[];

extern char g_options_rows[];

extern char g_special_rows[];

extern int g_item_list_cursor __attribute__((sda));

extern UiState *g_ui[] __attribute__((sda));

extern void *tab_screen_get_selected_value(void *);

extern UiState *g_ui[] __attribute__((sda));

extern int g_menu_scroll_timer;

extern MenuSystem g_menu_system;

extern int g_menu_input_flags;

extern int g_menu_toggle_option __attribute__((sda));



extern int snd_play_from_global_bank(int, unsigned int, void *);

extern void vec_scale_to_length(void *, void *, float);

extern int g_menu_input_flags;

extern int resident_help_log_screen_update(int);

extern void resident_help_log_screen_draw(void);

extern int resident_controls_screen_update(int);

/*
 * Disassembled at 0x002cd220
 * Signature: int FUN_002cd220(void)
 * Behavior:
 *   - Saves RA on stack
 *   - Calls func_0027C540(0)
 *   - Calls func_0029C138()
 *   - Calls func_0027C660()
 *   - Restores RA from stack
 *   - Returns 0
 */

void SetupGifPaging(long);

void DoGifPaging(void);

/*
 * Function: func_002D2EE0
 *
 * Disassembly summary:
 * - Saves return address on stack
 * - Calls func_0027C540(0) (with zero argument)
 * - Calls func_0029C7A0()
 * - Calls func_0027C660()
 * - Restores return address
 * - Returns 0
 *
 * Notes:
 * - The function follows standard MIPS ABI prologue/epilogue.
 * - Delay slots are filled with NOP or argument setup as seen in disassembly.
 * - No local variables used.
 * - All external function addresses come from the assigned externals list.
 */

/* External functions declared with exact aliases from task.externals */

/* Draws a menu screen through the shared screen-drawing helper and reports that nothing was chosen. */
long long items_page_draw(void)
{
    SetupGifPaging(0LL);
    resident_item_screen_draw();
    DoGifPaging();
    return 0LL;
}

/* Sets up the menu list widget and hands the object its text-list pointer. */
int help_page_text_update(void *object) { UiState *root=g_ui[0]; if (root != 0) { tab_screen_set_enabled(&root->tab_screen,1); *(void **)((char *)object+0x34)=tab_screen_get_selected_value(&g_ui[0]->tab_screen); } return 0; }

/* func_002CDA20 is defined in 002CDA20.c. */

/* Builds the three-entry Extras menu list and selects its first entry. */
int help_page_enter(void)
{
    if (g_ui[0] != 0) {
        tab_screen_set_enabled(&g_ui[0]->tab_screen, 1);
        tab_screen_set_tables(&g_ui[0]->tab_screen, g_help_rows, g_options_rows, g_special_rows);
        tab_screen_switch_tab(&g_ui[0]->tab_screen, 0);
    }
    return 0;
}

/* func_002CDB30 is built from 002CDB30-g8.c. */

/* func_002CDD88 is built from 002CDD88-g8.c. */

/* Marks the menu cursor as reset. */
int monsterpedia_page_enter(void) {
    g_item_list_cursor = 1;
    return 0;
}

/* Menu callback that does nothing. */
int monsterpedia_page_leave(void) {
    return 0;
}

/* func_002CE5D0 is built from 002CE5D0-g8.c. */

/* func_002CEBD0 is built from 002CEBD0-g8.c. */

/* Draws a thin box frame around the highlighted menu text, sized to the text width. */
void menu_draw_text_highlight_frame(int textWidth, char *color)
{
    int centerX, halfWidth, right, left;
    halfWidth = textWidth / 2 + 5;
    centerX = F750245c6_D_001A7340 / 2;
    left = centerX - halfWidth;
    right = centerX + halfWidth;
    F750245c6_FUN_0028FC48(left - 2, 312, right + 4, 314, color, 0);
    F750245c6_FUN_0028FC48(left - 2, 333, right + 4, 335, color, 0);
    F750245c6_FUN_0028FC48(left - 2, 313, left, 334, color, 0);
    F750245c6_FUN_0028FC48(right + 2, 313, right + 4, 334, color, 0);
}

/* Gives the object its text-list pointer when the menu list exists. */
int special_page_text_update(char *object) {
    if (g_ui[0] != 0)
        *(void **)(object + 0x34) = tab_screen_get_selected_value(&g_ui[0]->tab_screen);
    return 0;
}

/* func_002CF2B8 is defined in 002CF2B8.c. */

/* func_002CF340 is built from 002CF340-g8.c. */

/* func_002CF5B0 is built from 002CF5B0-g32.c. */

/* func_002CF7F0 is built from 002CF7F0-g8.c. */

/* Menu callback that does nothing. */
int cheats_page_enter(void) {
    return 0;
}


/* func_002CFDA8 is built from 002CFDA8-g8.c. */

/* Menu callback that does nothing. */
int skill_points_page_enter(void) {
    return 0;
}


/* func_002D0568 is built from 002D0568-rc2.c. */




/* func_002D0B98 is built from 002D0B98-g8.c. */


/* func_002D0FA0 is built from 002CD8C0-g8.c for small-data accesses. */

/* func_002D1228 is built from 002D1228-g8.c. */

extern int g_player_stats[] __attribute__((sda));
extern unsigned char g_language_settings[] __attribute__((sda));
extern unsigned char g_special_items_flag;
extern unsigned char g_game_flag_table[];
extern int D_001AA438 __asm__("D_001AA438__gp") __attribute__((section(".sdata")));
extern unsigned char D_001ABA30 __asm__("D_001ABA30__gp") __attribute__((section(".sdata")));
extern unsigned char g_special_item_collected_b[] __attribute__((sda));
extern unsigned char g_special_item_collected_c[] __attribute__((sda));
extern unsigned char g_special_item_collected_d[] __attribute__((sda));
extern unsigned char g_special_item_collected_e[] __attribute__((sda));
extern unsigned char g_special_item_collected_f[] __attribute__((sda));
extern unsigned char g_special_item_collected_g[] __attribute__((sda));
extern unsigned char g_special_item_collected_h[] __attribute__((sda));

/* Remembers which special items the player has just collected by setting their flags. */
int short_cuts_page_enter(void)
{
    if (g_ui[0] != 0 && ((unsigned char *)g_player_stats)[0xA] != 0) {
        if (g_language_settings[0x3A] != 0 && g_special_items_flag != 0)
            g_special_item_collected_flags = 1;
        if (g_language_settings[0x3C] != 0 && (g_game_flag_table[0x4D] != 0 || g_game_flag_table[0x52] != 0))
            g_special_item_collected_b[0] = 1;
        if (g_language_settings[0x43] != 0 && (g_game_flag_table[0x57] != 0 || g_game_flag_table[0x5C] != 0))
            g_special_item_collected_c[0] = 1;
        if (g_language_settings[0x43] != 0 && g_game_flag_table[0x3D] != 0)
            g_special_item_collected_d[0] = 1;
        if (g_language_settings[0x52] != 0)
            g_special_item_collected_e[0] = 1;
        if (g_language_settings[0x4E] != 0)
            g_special_item_collected_f[0] = 1;
        if (g_language_settings[0x4F] != 0)
            g_special_item_collected_g[0] = 1;
        if (g_special_items_unlock_flag != 0)
            g_special_item_collected_h[0] = 1;
    }
    return 0;
}

/* func_002D16C8 is built from 002D16C8-g32.c. */

/* func_002D1970 is built from 002D1970-g8.c. */

/* func_002D1CB0 is built from 002CD8C0-g8.c for small-data accesses. */



/* Menu callback that does nothing. */
int clanks_day_page_enter(void) {
    return 0;
}



/* Sets the menu scroll timer back to its start value. */
int paintings_page_enter(void) {
    if (g_ui[0] != 0) g_menu_scroll_timer = -300;
    return 0;
}




/* Menu callback that does nothing. */
int endorsements_page_enter(void) {
    return 0;
}

/* Handles menu input for the page: closes on cancel, and on confirm toggles between two display states. */
int first_person_page_update(void)
{
    int result = 0;
    int flags = g_menu_input_flags;
    if (flags & 0x10) {
        return menu_go_back();
    }
    if (flags & 0x900)
        result = 1;
    else if (flags & 0x40) {
        snd_play_from_global_bank(4, 0, 0);
        switch (g_menu_toggle_option) {
        default:
            g_menu_toggle_option = 0;
            g_hero.item_mode = 0;
            g_hero.unk_14F8 = 0;
            break;
        case 0:
            g_menu_toggle_option = 1;
            vec_scale_to_length(((float *)((char *)&g_hero + 0x14E0)), ((char *)&g_hero + 0x14E0) - 0x14E0, 1.0f);
            break;
        }
    }
    return result;
}

/* func_002D2918 is built from 002D2918-g8.c. */

/* Passes the current pad buttons to the menu update helper. */
int help_log_page_update(void) {
    resident_help_log_screen_update(g_menu_input_flags);
    return 0;
}

/* Draws a menu screen through the shared screen-drawing helper and reports that nothing was chosen. */
int help_log_page_draw(void) {
    SetupGifPaging(0);
    resident_help_log_screen_draw();
    DoGifPaging();
    return 0;
}

/* Handles menu input: closes on cancel, otherwise passes the buttons on to the page handler. */
int controls_page_update(void) {
    int result = 0;
    int flags = g_menu_input_flags;
    if (flags & 0x10) {
        return menu_go_back();
    }
    if (flags & 0x900)
        result = 1;
    else
        resident_controls_screen_update(flags);
    return result;
}
