#include "common.h"
#include "structs/vector.h"
#include "structs/ui_kr.h"
#include "game/math.h"
#include "globals/menu_item_table_first.h"

extern int menu_get_word_60_jp(unsigned char *);

s32 menu_get_word_60_jp(u8 *a0) { return ((UiOptionList *)a0)->selected; }
