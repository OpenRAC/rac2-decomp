#include "common.h"
#include "structs/moby.h"
/* option_list_set_marks_selected_l00_pal, the PAL copy of option_list_set_marks_selected_l00: the same C. */

void* list_page_construct_l00(void* param_1);

/* Initialize the owner subviews at 8 and 0x 2B 0, then return the supplied owner pointer. */
void* list_page_construct_l00(void* param_1);

/* Store the two scalar floating arguments through the supplied pointer cell; original game role is unknown. */
/* Stores a word at offset 0xB8 of the owner. */
void option_list_set_marks_selected_l00_pal(Moby *owner, unsigned int value)
{
  *(unsigned int *)&owner->parent = value;
  return;
}

/* The fixed resident address load_forward_resident_address forwards. */
/* Returns the constant integer 1. Matches FUN_0012F940 disassembly and decompilation. */
