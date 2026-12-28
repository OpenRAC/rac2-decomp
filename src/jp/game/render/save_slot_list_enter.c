#include "common.h"
#include "enums/save_screen.h"
#include "structs/map_overlay.h"
#include "globals/request_queue.h"
#include "structs/memcard.h"
#include "structs/menu.h"
#include "structs/ui_kr.h"
#include "structs/pad.h"
#include "game/ui.h"
#include "game/gameplay.h"
#include "game/text.h"
#include "game/render.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/particles.h"
#include "globals/page_preview.h"
#include "globals/save_slot_rows.h"
#include "structs/page_menu.h"

extern int menu_stream_chunk_claim_free_jp(int mode);
extern void popup_set_flag_on_jp(struct UiPopup *popup);
extern int g_menu_panel_active;
extern UiState *g_ui __attribute__((sda));

/* Prepares a menu page when it opens and clears its two image slots. */
int save_slot_list_enter_jp(MenuSlotList *list)
{
    menu_stream_chunk_table_init(1);
    list->buffer[0] = menu_stream_chunk_claim_free_jp(0);
    list->buffer[1] = 0;
    menu_clear_block_fields();
    menu_clear_counter();
    if (g_menu_panel_active != 0 && g_ui != 0)
        popup_set_flag_on_jp(&g_ui->popup);
    return 0;
}
