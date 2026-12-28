#include "common.h"
#include "structs/ui_kr.h"
#include "game/ui.h"

/* constructor: stores the owner at +0x28C, allocates the 16-byte position at +0x288 and initialises the
   sub-objects at +0x0, +0x4C, +0x98, +0xE4, +0x1B0, +0x1F8, +0x240 and +0x298 */
s32 menu_get_word_360_kr(UiItemListScreen *a0) { return a0->extra_value; }
