#include "common.h"
#include "structs/music.h"
#include "structs/pad.h"
#include "structs/menu.h"
#include "structs/ui_kr.h"
#include "game/gameplay.h"
#include "game/ui.h"
#include "game/weapons.h"

extern void ui_draw_quick_select_screen_jp(void);

/*
 * Disassembled at 0x002cd220
 * Signature: int FUN_002cd220(void)
 * Behavior:
 *   - Saves RA on stack
 *   - Calls SetupGifPaging(0)
 *   - Calls ui_draw_choice_list()
 *   - Calls DoGifPaging()
 *   - Restores RA from stack
 *   - Returns 0
 */
extern void SetupGifPaging(long);

void SetupGifPaging(long);

void DoGifPaging(void);

extern void SetupGifPaging(long arg0);

/* External functions declared with exact aliases from task.externals */
extern void SetupGifPaging(long param_1);

/* Draws the quick select page of the menu. */
int quick_select_page_draw_jp(void) {
    SetupGifPaging(0);
    ui_draw_quick_select_screen_jp();
    DoGifPaging();
    return 0;
}
