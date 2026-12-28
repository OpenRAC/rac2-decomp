#include "common.h"
#include "structs/ui.h"

/* Draws the frame of a menu page. */
void help_log_screen_draw_kr(UiHelpLogScreen *object) {
  prompt_bar_draw_kr(&object->prompts);
}
