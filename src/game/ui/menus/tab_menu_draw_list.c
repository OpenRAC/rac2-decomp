#include "common.h"
#include "structs/ui.h"

void option_list_draw_rows(int);
void option_list_draw_rows(int menu);

/* Draws the rows of the tab menu's list. */
void tab_screen_draw_list(UiTabScreen *menu)
{
  option_list_draw_rows(&menu->list);
  return;
}


