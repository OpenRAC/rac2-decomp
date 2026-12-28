#include "common.h"
#include "game/ui.h"

/* constructor: stores the owner at +0x28C, allocates the 16-byte position at +0x288 and initialises the
   sub-objects at +0x0, +0x4C, +0x98, +0xE4, +0x1B0, +0x1F8, +0x240 and +0x298 */
void menu_set_word_360_kr(u8 *a0, s32 a1) { *(s32 *)(a0 + 0x360) = a1; }
