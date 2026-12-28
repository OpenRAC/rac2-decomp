#include "common.h"
#include "enums/save_screen.h"
#include "enums/message_mode.h"
#include "structs/map_overlay.h"
#include "enums/game_mode.h"
#include "structs/menu.h"
#include "structs/ui.h"
#include "structs/pad.h"
#include "game/gameplay.h"
#include "game/render.h"
#include "game/save.h"
#include "game/audio.h"

extern int menu_process_request_jp(int, int, int *);

/* Sends a menu request and ignores the result. */
int menu_send_request_jp(int first, void *second) {
    int result[4];
    result[0] = 0;
    return menu_process_request_jp(first, second, result);
}

/* Runs the request for the currently highlighted row of a menu. */
int menu_process_selected_row_request_jp(MenuList *object, int arg, int *result)
{
    typedef struct { int first, value, third; } Row;
    Row *rows = object->items;
    int index = object->selected;
    return menu_process_request_jp(arg, rows[index].value, result);
}

typedef struct {
    /* 0x00 */ u8 pad_00[0x2];
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s32 unk_04;
} MenuProcessEntryRequestObject;

/* Runs the request stored in one menu entry. */
int menu_process_entry_request_jp(MenuProcessEntryRequestObject *object, int *result) {
    return menu_process_request_jp(object->unk_02, object->unk_04, result);
}
