#include "common.h"

/* hud_set_has_fixed_weapon_us2, the USA v2.00 copy of hud_set_has_fixed_weapon: the same C. */

void* list_page_construct_l00(void* param_1);

/* Initialize the owner subviews at 8 and 0x 2B 0, then return the supplied owner pointer. */
void* list_page_construct_l00(void* param_1);

/* Store the two scalar floating arguments through the supplied pointer cell; original game role is unknown. */

/* Stores a value in the first of two adjacent object fields. */
void hud_set_has_fixed_weapon_us2(char *object, int value) {
    *(int *)(object + 0x159c) = value;
}

/* The fixed resident address load_forward_resident_address forwards. */
/* Returns the constant integer 1. Matches FUN_0012F940 disassembly and decompilation. */
