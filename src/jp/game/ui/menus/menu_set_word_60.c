#include "common.h"
#include "structs/vector.h"
#include "game/math.h"
#include "globals/menu_item_table_first.h"

void menu_set_word_60_jp(u8 *a0, s32 a1) { *(s32 *)(a0 + 0x60) = a1; }
