#include "common.h"
#include "game/gameplay.h"
#include "structs/pad.h"

extern void SetupGifPaging(long);
extern void ui_draw_small_list_menu_l00_pal(void);

/* Runs GIF paging around module handler 7, then returns zero. */
int setup_gif_paging_handler_7_l00_pal(void)
{
  SetupGifPaging(0);
  ui_draw_small_list_menu_l00_pal();
  DoGifPaging();
  return 0;
}

extern void ui_draw_list_menu_l00_pal(void);

/* Runs GIF paging around module handler 6, then returns zero. */
int setup_gif_paging_handler_6_l00_pal(void)
{
  SetupGifPaging(0);
  ui_draw_list_menu_l00_pal();
  DoGifPaging();
  return 0;
}

extern int ui_update_map_screen_l00_pal(int a);

int input_update_return_zero_2_l00_pal(void)
{
    ui_update_map_screen_l00_pal(g_pad_state.pressed_unmasked);
    return 0;
}

/* Run the three measured setup calls with an explicit long zero, then return the defined integer zero. */
long long setup_run_three_return_zero_4_l00_pal(void)
{
    SetupGifPaging(0);
    menu_draw_module_prompts();
    DoGifPaging();
    return 0;
}

extern int g_menu_choice;

/* Clears the menu choice to -1 and returns zero. */
int menu_clear_choice_l00_pal(void) {
    g_menu_choice = -1;
    return 0;
}
