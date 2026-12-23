#include "names.h"
/* Menu list page: draws a title, then one text row per entry of the scratchpad list. The selected
 * row is highlighted and scrolled into view; a check box beside each row shows its mask bit.
 * `limit` is one local for both the text's x and the top bound: being set twice sends it to
 * global-alloc, which is what gives the local scroll value $v0 and leaves it $v1. */
#include "common.h"

typedef struct { u16 top, bottom, left, right, x, y, width, height, line, flags, extra0, extra1; } TextBox;
typedef struct {
    char pad0[0x18];
    int x, y, width, height;      /* 0x18 */
    char pad1[0x30 - 0x28];
    int selected[29];             /* 0x30 */
    int scroll;                   /* 0xA4 */
} CheckListMenu;
extern int g_pause_menu_busy_flag __attribute__((sda));
extern int g_menu_flag_b __attribute__((sda));
extern int g_map_overlay_state[];
extern void SetupGifPaging(int);
extern int menu_list_active_entries(int *, int *, int *, int);
extern void VU1_addGSregister(unsigned int, unsigned long);
extern char *GetLocalizedString(int);
extern void text_draw_small(int, int, long, signed char *, int);
extern void *memset(void *, int, unsigned int);
extern void gfx_draw_rounded_box(int, int, int, int, int, int);
extern void gfx_disable_screen_flag(void);
extern void gfx_enable_screen_flag(void);
extern void DoGifPaging(void);
extern void text_draw_window_medium(TextBox *, int, signed char *, int);
extern void DrawMenuCheckBox(int, int, int);

/* Draws a titled list of the active entries, each with a check box showing its bit in the mask;
   the selected row is highlighted and scrolled into view. Returns 2. */
int DrawMenuCheckList(CheckListMenu *menu)
{
    TextBox text_box, initial_box;
    int checked_mask;
    int x, y, count, i, selected, color, rows, iconY;
    int iconX, iconTop, limit;
    int *text_ids;
    int *map_state;

    checked_mask = 0;
    y = 4;
    x = 4;
    SetupGifPaging(0);
    text_ids = (int *)0x70000000;
    count = menu_list_active_entries(text_ids, &checked_mask, 0, 0);
    VU1_addGSregister(0x42, 0x44);
    VU1_addGSregister(0x47, 0x10B);
    if (!g_pause_menu_busy_flag) {
        x = menu->x;
        y = menu->y;
    }
    text_draw_small(x, y, 0x80FFA888, (signed char *)GetLocalizedString(0x2DC5), -1);
    y += 20;
    memset(&initial_box, 0, 24);
    initial_box.bottom = menu->height;
    initial_box.right = menu->width;
    initial_box.line = 16;
    initial_box.top = y;
    initial_box.left = x;
    text_box = initial_box;
    if (g_menu_flag_b)
        gfx_draw_rounded_box(y, menu->height, x, menu->width, 64, 0x202020);
    for (i = 0; i < count; i++) {
        iconX = x + 4;
        iconY = y + 10;
        map_state = g_map_overlay_state;
        selected = menu->selected[map_state[0x230 / 4]] == i;
        color = selected ? 0x8020FFFF : 0x80FFA888;
        if (selected)
            gfx_disable_screen_flag();
        limit = x + 16;
        text_box.x = limit;
        text_box.y = y - menu->scroll;
        text_draw_window_medium(&text_box, color, (signed char *)GetLocalizedString(text_ids[i]), -1);
        if (selected) {
            if ((s16)text_box.y < (limit = (s16)text_box.top + 4))
                menu->scroll -= 4;
            if ((s16)text_box.bottom - (s16)text_box.height - 4 < (s16)text_box.y)
                menu->scroll += 4;
            gfx_enable_screen_flag();
        }
        rows = (s16)text_box.height / (s16)text_box.line;
        if (rows == 2)
            iconY += 6;
        iconTop = iconY - menu->scroll;
        if ((s16)text_box.top + 4 <= iconTop && iconTop <= (s16)text_box.bottom - 4)
            DrawMenuCheckBox(iconX + 5, iconTop, (checked_mask >> i) & 1);
        y += rows * 16;
    }
    DoGifPaging();
    return 2;
}
