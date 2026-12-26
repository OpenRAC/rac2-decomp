#include "common.h"
#include "structs/ui_pal.h"


/* multiplies the index by 20 and adds it to a base; byte-identical across all 27 levels. */
char *list_menu_get_selected_record_pal(UiListMenu *a0) { return (s32)a0->rows + a0->selected * 20; }

