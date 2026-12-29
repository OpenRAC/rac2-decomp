#include "common.h"
#include "structs/ui_us2.h"


/* multiplies the index by 20 and adds it to a base; byte-identical across all 27 levels. */
s32 list_menu_get_selected_record_us2(UiListMenu *self) { return (s32)self->rows + self->selected * 20; }
