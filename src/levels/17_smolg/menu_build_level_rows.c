#include "names.h"
/* Build the menu rows in level order and select the current owner entry.
 * The +4 row field holds the level menu-data descriptor.
 * The list-pointer word is reloaded on every search step, as in retail.
 */
#include "include_asm.h"
#include "names.h"

typedef struct { unsigned short id, kind; void *payload; unsigned short value, pad; } InitEntry12;
extern int g_menu_entry_ids[];
typedef struct { unsigned short id, pad, value; char rest[6]; } SourceEntry12;
extern SourceEntry12 g_level_menu_source_table[];
extern char g_menu_l17_row_payload[];
extern InitEntry12 g_level_l17_menu_rows[];
/* Reloaded at each search step in retail. */
extern int * volatile g_level_row_list __attribute__((sda));
extern struct { char pad[0x230]; int selected; } g_level_l17_menu_state;

/* Fills the menu with one row for each id in the menu entry list (up to 28), ends the rows with
   a zero id and puts the cursor on the currently selected entry. Returns 0. */
int menu_l17_build_level_rows(char *menu) {
    int i, entry;
    int *row_list;
    for (i = 0; i < 28 && g_menu_entry_ids[i]; i++) {
        g_level_l17_menu_rows[i].kind = 3;
        g_level_l17_menu_rows[i].payload = g_menu_l17_row_payload;
        g_level_l17_menu_rows[i].id = g_level_menu_source_table[g_menu_entry_ids[i]].id;
        g_level_l17_menu_rows[i].value = g_level_menu_source_table[g_menu_entry_ids[i]].value;
    }
    row_list = g_level_row_list;
    g_level_l17_menu_rows[i].id = 0;
    *(int *)(menu + 0x40) = 0;
    *(unsigned int *)(menu + 0x30) |= 0x8000;
    for (i = 0, entry = row_list[0]; entry; entry = g_level_row_list[++i]) {
        if (g_level_l17_menu_state.selected == entry) {
            *(int *)(menu + 0x40) = i;
            break;
        }
    }
    return 0;
}
