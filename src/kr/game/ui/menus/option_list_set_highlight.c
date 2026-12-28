#include "common.h"
#include "structs/ui_kr.h"

/* Store the two scalar floating arguments through the supplied pointer cell; original game role is unknown. */
/* Sets the option list's highlight flag (the word at +0xC8), which draws a box around the selected row. */
void option_list_set_highlight_kr(UiOptionList *param_1, unsigned int param_2)
{
  param_1->marks_selected = param_2;
  return;
}
