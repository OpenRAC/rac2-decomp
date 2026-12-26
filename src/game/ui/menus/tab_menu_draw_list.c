#include "common.h"
#include "structs/ui.h"

void option_list_draw_rows(int);

void option_list_draw_rows(int param_1);

/* Draws the scrolling list part of the tabbed menu. */
void tab_screen_draw_list(UiTabScreen *object)
{
  option_list_draw_rows(&object->list);
  return;
}
