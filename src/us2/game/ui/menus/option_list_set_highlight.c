#include "common.h"
#include "structs/ui_us2.h"

/* option_list_set_highlight_us2, the USA v2.00 copy of option_list_set_marks_selected_l00: the same C. */

void* list_page_construct_l00(void* param_1);

/* Initialize the owner subviews at 8 and 0x 2B 0, then return the supplied owner pointer. */
void* list_page_construct_l00(void* param_1);

/* Store the two scalar floating arguments through the supplied pointer cell; original game role is unknown. */
/* Sets the option list's highlight flag (the word at +0xC8), which draws a box around the selected row. */
void option_list_set_highlight_us2(UiOptionList *param_1, unsigned int param_2)
{
  param_1->marks_selected = param_2;
  return;
}

/* The fixed resident address load_forward_resident_address forwards. */
/* Returns the constant integer 1. Matches FUN_0012F940 disassembly and decompilation. */
