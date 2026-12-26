#include "include_asm.h"

#include "common.h"
#include "structs/ui_us2.h"

/* Draws a right-aligned button hint text at a screen position that also moves in display mode 1.
   (v2.00 copy of func_002D53F0.) */
extern float g_hud_scale[] __attribute__((sda));
extern int g_hud_mode[] __attribute__((sda));
extern void SetupGifPaging(long);
extern void tab_screen_draw_2_call_us2(void);
extern char *GetLocalizedString(s32);
extern void text_draw_right_aligned_small(int, int, u64, u8 *, int);
extern void DoGifPaging(void);

static __inline__ int scaled_screen_coord(float value, float offset)
{
    float scaled = value * g_hud_scale[0] + 0.5f;
    if (g_hud_mode[0] == 1)
        return (int)(scaled + offset);
    return (int)scaled;
}

int options_page_draw_us2(void)
{
    int y;

    SetupGifPaging(0);
    tab_screen_draw_2_call_us2();
    y = scaled_screen_coord(329.0f, -36.0f);
    text_draw_right_aligned_small(0x1C7, y, 0x80F0F0F0ULL, (u8 *)GetLocalizedString(0x2BE5), -1);
    DoGifPaging();
    return 0;
}

extern UiState *g_ui[] __attribute__((sda));
extern UiState *g_ui[] __attribute__((sda));
extern UiState *g_ui[] __attribute__((sda));
extern void menu_clear_counter(void);
extern void tab_screen_set_tables_us2(char *, char *, char *, char *);
extern void tab_screen_switch_tab_us2(char *, int);
extern char g_help_rows[], g_options_rows[], g_special_rows[];

/* Sets up the tab tables of the open menu and switches it to the second tab. (USA v2.00) */
int options_page_enter_us2(void)
{
    menu_clear_counter();
    if (g_ui[0] != 0) {
        tab_screen_set_tables_us2(&g_ui[0]->tab_screen, g_help_rows, g_options_rows, g_special_rows);
        tab_screen_switch_tab_us2(&g_ui[0]->tab_screen, 1);
    }
    return 0;
}


extern int g_menu_input_flags;
extern int g_menu_input_flags;
extern int popup_panel_update_position_us2(int);

/* func_002D2918 is built from 002D2918-g8.c. */

/* Runs the common menu button handling with the current pressed buttons. (USA v2.00) */
int load_prompts_update_us2(void) {
    popup_panel_update_position_us2(g_menu_input_flags);
    return 0;
}


/* func_002D2918 is built from 002D2918-g8.c. */

/* Runs the common menu button handling with the current pressed buttons. (USA v2.00) */
int save_prompts_update_us2(void) {
    popup_panel_update_position_us2(g_menu_input_flags);
    return 0;
}


#include "common.h"
extern void SetupGifPaging(long);
extern void prompt_menu_panel_draw_us2(void);
extern void DoGifPaging(void);

/* Draws a menu page between the start and end of screen drawing. (USA v2.00) */
int card_prompts_draw_us2(void)
{
  SetupGifPaging(0);
  prompt_menu_panel_draw_us2();
  DoGifPaging();
  return 0;
}


