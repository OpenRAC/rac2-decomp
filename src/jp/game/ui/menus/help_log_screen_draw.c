#include "common.h"
#include "structs/ui_kr.h"

/* Draws the frame of a menu page. */
void help_log_screen_draw_jp(UiHelpLogScreen *object) {
  prompt_bar_draw_jp(&object->prompts);
}
